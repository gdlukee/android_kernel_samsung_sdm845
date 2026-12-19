// SPDX-License-Identifier: GPL-2.0-only
/*
 * Two panels behind one DSI interface, as on clamshell phones with an inner
 * and an outer display: a GPIO routes the interface to one of them and
 * follows the lid switch.
 *
 * With the display on, the CRTC is turned off, the other panel selected and
 * the CRTC turned on again: the newly selected panel goes through the regular
 * power on sequence. Then the previous state is committed again, so that the
 * panel gets the last frame. The planes only return in that second commit: the
 * display engine stalls when the first frame after power on already has some.
 */

#include <linux/gpio.h>
#include <linux/input.h>
#include <linux/of_gpio.h>
#include <linux/slab.h>
#include <linux/workqueue.h>
#include <drm/drm_atomic.h>
#include <drm/drm_atomic_helper.h>
#include <drm/drm_modeset_lock.h>

#include "msm_drv.h"
#include "dsi_display.h"
#include "dsi_display_flip.h"
#include "dsi_panel.h"
#include "sde_connector.h"

/* Retry while the DRM device or the splash handoff isn't ready */
#define FLIP_SPLASH_RETRY_MS	500

struct dsi_display_flip {
	struct dsi_display *display;
	struct input_handler handler;
	struct delayed_work work;
	int sel_gpio;
	bool lid_closed;
	/* Panel selected now: false for the inner one */
	bool outer;
};

static void flip_select(struct dsi_display_flip *flip, bool outer)
{
	gpio_set_value(flip->sel_gpio, outer);
	flip->outer = outer;
	flip->display->panel->sel = outer;

	DSI_INFO("[%s] %s panel selected\n", flip->display->name,
		 outer ? "outer" : "inner");
}

/* Turn the CRTC on or off, without any planes */
static int flip_set_active(struct drm_device *ddev, struct drm_crtc *crtc,
			   struct drm_modeset_acquire_ctx *ctx, bool active)
{
	struct drm_plane_state *plane_state;
	struct drm_crtc_state *crtc_state;
	struct drm_atomic_state *state;
	struct drm_plane *plane;
	int ret;

	state = drm_atomic_state_alloc(ddev);
	if (!state)
		return -ENOMEM;
	state->acquire_ctx = ctx;

	crtc_state = drm_atomic_get_crtc_state(state, crtc);
	if (IS_ERR(crtc_state)) {
		ret = PTR_ERR(crtc_state);
		goto out;
	}
	crtc_state->active = active;

	drm_for_each_plane_mask(plane, ddev, crtc->state->plane_mask) {
		plane_state = drm_atomic_get_plane_state(state, plane);
		if (IS_ERR(plane_state)) {
			ret = PTR_ERR(plane_state);
			goto out;
		}

		ret = drm_atomic_set_crtc_for_plane(plane_state, NULL);
		if (ret)
			goto out;
		drm_atomic_set_fb_for_plane(plane_state, NULL);
	}

	ret = drm_atomic_commit(state);
out:
	drm_atomic_state_put(state);

	return ret;
}

static int flip_commit(struct dsi_display_flip *flip, bool outer)
{
	struct drm_device *ddev = flip->display->drm_dev;
	struct drm_connector *conn = flip->display->drm_conn;
	struct drm_atomic_state *restore = NULL;
	struct drm_modeset_acquire_ctx ctx;
	struct drm_crtc *crtc;
	bool off = false;
	int lp_mode;
	int ret;

	drm_modeset_acquire_init(&ctx, 0);
retry:
	ret = drm_modeset_lock_all_ctx(ddev, &ctx);
	if (ret)
		goto out;

	/* The panel lit by the bootloader is in use until the handoff */
	if (flip->display->is_cont_splash_enabled) {
		ret = -EBUSY;
		goto out;
	}

	if (!conn->state || !conn->state->crtc ||
	    !conn->state->crtc->state->active) {
		/* Display off: the next power on brings up the right panel */
		flip_select(flip, outer);
		goto out;
	}

	restore = drm_atomic_helper_duplicate_state(ddev, &ctx);
	if (IS_ERR(restore)) {
		ret = PTR_ERR(restore);
		restore = NULL;
		goto out;
	}

	crtc = conn->state->crtc;
	ret = flip_set_active(ddev, crtc, &ctx, false);
	if (ret)
		goto out;
	off = true;

	flip_select(flip, outer);

	ret = flip_set_active(ddev, crtc, &ctx, true);
	if (ret)
		DSI_ERR("[%s] failed to turn the panel on, rc=%d\n",
			flip->display->name, ret);

	/* All locks are held, but restore the display no matter what */
	do {
		ret = drm_atomic_helper_commit_duplicated_state(restore, &ctx);
		if (ret == -EDEADLK)
			drm_modeset_backoff(&ctx);
	} while (ret == -EDEADLK);
	off = false;

	/*
	 * The LP property is unchanged by the restore, so the connector does
	 * not send it again: put the new panel in the doze mode here
	 */
	lp_mode = to_sde_connector(conn)->lp_mode;
	if (!ret && (lp_mode == SDE_MODE_DPMS_LP1 ||
		     lp_mode == SDE_MODE_DPMS_LP2)) {
		ret = dsi_display_set_power(conn, lp_mode, flip->display);
		if (ret)
			DSI_ERR("[%s] failed to restore the doze mode, rc=%d\n",
				flip->display->name, ret);
	}

out:
	if (restore)
		drm_atomic_state_put(restore);
	restore = NULL;

	if (ret == -EDEADLK && !off) {
		drm_modeset_backoff(&ctx);
		goto retry;
	}

	drm_modeset_drop_locks(&ctx);
	drm_modeset_acquire_fini(&ctx);

	return ret;
}

static void flip_work(struct work_struct *work)
{
	struct dsi_display_flip *flip = container_of(to_delayed_work(work),
					struct dsi_display_flip, work);
	bool outer = READ_ONCE(flip->lid_closed);
	int ret;

	if (outer == flip->outer)
		return;

	if (!flip->display->drm_dev || !flip->display->drm_conn)
		ret = -EBUSY;
	else
		ret = flip_commit(flip, outer);
	if (ret == -EBUSY)
		queue_delayed_work(system_freezable_wq, &flip->work,
				   msecs_to_jiffies(FLIP_SPLASH_RETRY_MS));
	else if (ret)
		DSI_ERR("[%s] failed to switch panels, rc=%d\n",
			flip->display->name, ret);
}

static void flip_event(struct input_handle *handle, unsigned int type,
		       unsigned int code, int value)
{
	struct dsi_display_flip *flip = handle->private;

	if (type != EV_SW || code != SW_LID)
		return;

	WRITE_ONCE(flip->lid_closed, !!value);
	queue_delayed_work(system_freezable_wq, &flip->work, 0);
}

static int flip_connect(struct input_handler *handler, struct input_dev *dev,
			const struct input_device_id *id)
{
	struct dsi_display_flip *flip = handler->private;
	struct input_handle *handle;
	int ret;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = "dsi_display_flip";
	handle->private = flip;

	ret = input_register_handle(handle);
	if (ret)
		goto err_free;

	ret = input_open_device(handle);
	if (ret)
		goto err_unregister;

	WRITE_ONCE(flip->lid_closed, test_bit(SW_LID, dev->sw));
	queue_delayed_work(system_freezable_wq, &flip->work, 0);

	return 0;

err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return ret;
}

static void flip_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static const struct input_device_id flip_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT |
			 INPUT_DEVICE_ID_MATCH_SWBIT,
		.evbit = { BIT_MASK(EV_SW) },
		.swbit = { [BIT_WORD(SW_LID)] = BIT_MASK(SW_LID) },
	},
	{ },
};

int dsi_display_flip_init(struct dsi_display *display)
{
	struct device_node *np = display->pdev->dev.of_node;
	struct dsi_display_flip *flip;
	int gpio, ret;

	gpio = of_get_named_gpio(np, "qcom,panel-sel-gpio", 0);
	if (!gpio_is_valid(gpio))
		return 0;

	flip = devm_kzalloc(&display->pdev->dev, sizeof(*flip), GFP_KERNEL);
	if (!flip)
		return -ENOMEM;

	flip->display = display;
	flip->sel_gpio = gpio;
	INIT_DELAYED_WORK(&flip->work, flip_work);

	/* Keep the panel the bootloader brought up */
	ret = devm_gpio_request(&display->pdev->dev, gpio, "panel_sel");
	if (ret)
		return ret;
	flip->outer = gpio_get_value(gpio);
	gpio_direction_output(gpio, flip->outer);
	flip->lid_closed = flip->outer;
	display->panel->sel = flip->outer;

	flip->handler.event = flip_event;
	flip->handler.connect = flip_connect;
	flip->handler.disconnect = flip_disconnect;
	flip->handler.name = "dsi_display_flip";
	flip->handler.id_table = flip_ids;
	flip->handler.private = flip;

	ret = input_register_handler(&flip->handler);
	if (ret)
		return ret;

	display->flip = flip;
	DSI_INFO("[%s] dual panel, %s selected\n", display->name,
		 flip->outer ? "outer" : "inner");

	return 0;
}

void dsi_display_flip_deinit(struct dsi_display *display)
{
	struct dsi_display_flip *flip = display->flip;

	if (!flip)
		return;

	input_unregister_handler(&flip->handler);
	cancel_delayed_work_sync(&flip->work);
	display->flip = NULL;
}
