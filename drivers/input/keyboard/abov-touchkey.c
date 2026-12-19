// SPDX-License-Identifier: GPL-2.0-only
/*
 * ABOV MC96FT16xx capacitive touch key controller
 *
 * The W2019 has it under the outer panel. It shares the outer side with
 * that panel, so it is powered only while the lid is closed and the display
 * is fully on: not off, nor in the low power mode of the always on display.
 */

#include <drm/drm_panel.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/i2c.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/leds.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/regulator/consumer.h>
#include <linux/slab.h>
#include <linux/workqueue.h>

#define ABOV_BTNSTATUS		0x00
#define ABOV_FW_VER		0x01
#define ABOV_KEY_VALUE		0x10

#define ABOV_CMD_LED_ON		0x10
#define ABOV_CMD_LED_OFF	0x20

/* Each key takes two bits in ABOV_KEY_VALUE: 1 = released, 2 = pressed */
#define ABOV_KEY_BITS		2
#define ABOV_KEY_MASK		0x3
#define ABOV_KEY_PRESSED	0x2

#define ABOV_POWER_ON_DELAY_MS	150
#define ABOV_AVDD_UV		3300000
#define ABOV_LED_UV		3300000

static const unsigned short abov_keycodes[] = {
	KEY_APPSELECT, KEY_BACK, KEY_HOMEPAGE,
};

struct abov_tk {
	struct i2c_client *client;
	struct input_dev *input;
	struct led_classdev led;
	struct regulator_bulk_data supplies[2];
	struct regulator *led_supply;

	/* Protects everything below */
	struct mutex lock;
	bool powered;
	bool led_on;

	struct input_handler lid_handler;
	struct notifier_block panel_nb;
	struct drm_panel *panel;
	struct work_struct power_work;
	bool lid_closed;
	bool display_on;
};

/* The controller wants a stop condition between the address and the data */
static int abov_tk_read(struct abov_tk *tk, u8 reg, u8 *val)
{
	int ret;

	ret = i2c_master_send(tk->client, &reg, 1);
	if (ret < 0)
		return ret;

	ret = i2c_master_recv(tk->client, val, 1);
	return ret < 0 ? ret : 0;
}

static int abov_tk_write(struct abov_tk *tk, u8 reg, u8 val)
{
	return i2c_smbus_write_byte_data(tk->client, reg, val);
}

static int abov_tk_set_led(struct abov_tk *tk)
{
	return abov_tk_write(tk, ABOV_BTNSTATUS,
			     tk->led_on ? ABOV_CMD_LED_ON : ABOV_CMD_LED_OFF);
}

static void abov_tk_release_keys(struct abov_tk *tk)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(abov_keycodes); i++)
		input_report_key(tk->input, abov_keycodes[i], 0);
	input_sync(tk->input);
}

static int abov_tk_power_on(struct abov_tk *tk)
{
	int ret;

	ret = regulator_bulk_enable(ARRAY_SIZE(tk->supplies), tk->supplies);
	if (ret)
		return ret;

	/* Enabled after the IC supplies, or the keys flash once */
	ret = regulator_enable(tk->led_supply);
	if (ret) {
		regulator_bulk_disable(ARRAY_SIZE(tk->supplies), tk->supplies);
		return ret;
	}

	msleep(ABOV_POWER_ON_DELAY_MS);
	return 0;
}

static void abov_tk_power_off(struct abov_tk *tk)
{
	regulator_disable(tk->led_supply);
	regulator_bulk_disable(ARRAY_SIZE(tk->supplies), tk->supplies);
}

static void abov_tk_set_power(struct abov_tk *tk, bool on)
{
	struct device *dev = &tk->client->dev;
	int ret;

	mutex_lock(&tk->lock);

	if (on == tk->powered)
		goto out;

	if (on) {
		ret = abov_tk_power_on(tk);
		if (ret) {
			dev_err(dev, "failed to power on: %d\n", ret);
			goto out;
		}

		ret = abov_tk_set_led(tk);
		if (ret)
			dev_err(dev, "failed to restore the LED: %d\n", ret);

		tk->powered = true;
		enable_irq(tk->client->irq);
	} else {
		/* The IRQ line drops with the supplies */
		disable_irq(tk->client->irq);
		tk->powered = false;
		abov_tk_release_keys(tk);
		abov_tk_power_off(tk);
	}

out:
	mutex_unlock(&tk->lock);
}

static irqreturn_t abov_tk_irq(int irq, void *data)
{
	struct abov_tk *tk = data;
	u8 val;
	int i, ret;

	ret = abov_tk_read(tk, ABOV_KEY_VALUE, &val);
	if (ret) {
		dev_err_ratelimited(&tk->client->dev,
				    "failed to read the keys: %d\n", ret);
		return IRQ_HANDLED;
	}

	for (i = 0; i < ARRAY_SIZE(abov_keycodes); i++) {
		u8 state = (val >> (i * ABOV_KEY_BITS)) & ABOV_KEY_MASK;

		if (state)
			input_report_key(tk->input, abov_keycodes[i],
					 state == ABOV_KEY_PRESSED);
	}
	input_sync(tk->input);

	return IRQ_HANDLED;
}

static int abov_tk_led_set(struct led_classdev *led,
			   enum led_brightness brightness)
{
	struct abov_tk *tk = container_of(led, struct abov_tk, led);
	int ret = 0;

	mutex_lock(&tk->lock);
	tk->led_on = brightness != LED_OFF;
	/* Applied on the next power on otherwise */
	if (tk->powered)
		ret = abov_tk_set_led(tk);
	mutex_unlock(&tk->lock);

	return ret;
}

static void abov_tk_power_work(struct work_struct *work)
{
	struct abov_tk *tk = container_of(work, struct abov_tk, power_work);

	abov_tk_set_power(tk, READ_ONCE(tk->lid_closed) &&
			  READ_ONCE(tk->display_on));
}

static void abov_tk_lid_event(struct input_handle *handle, unsigned int type,
			      unsigned int code, int value)
{
	struct abov_tk *tk = handle->private;

	if (type != EV_SW || code != SW_LID)
		return;

	WRITE_ONCE(tk->lid_closed, !!value);
	queue_work(system_freezable_wq, &tk->power_work);
}

static int abov_tk_lid_connect(struct input_handler *handler,
			       struct input_dev *dev,
			       const struct input_device_id *id)
{
	struct abov_tk *tk = handler->private;
	struct input_handle *handle;
	int ret;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = "abov_tk_lid";
	handle->private = tk;

	ret = input_register_handle(handle);
	if (ret)
		goto err_free;

	ret = input_open_device(handle);
	if (ret)
		goto err_unregister;

	WRITE_ONCE(tk->lid_closed, test_bit(SW_LID, dev->sw));
	queue_work(system_freezable_wq, &tk->power_work);

	return 0;

err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return ret;
}

static void abov_tk_lid_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static const struct input_device_id abov_tk_lid_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT |
			 INPUT_DEVICE_ID_MATCH_SWBIT,
		.evbit = { BIT_MASK(EV_SW) },
		.swbit = { [BIT_WORD(SW_LID)] = BIT_MASK(SW_LID) },
	},
	{ },
};

static void abov_tk_lid_unregister(void *data)
{
	struct abov_tk *tk = data;

	input_unregister_handler(&tk->lid_handler);
	cancel_work_sync(&tk->power_work);
}

static int abov_tk_lid_register(struct abov_tk *tk)
{
	int ret;

	tk->lid_handler.event = abov_tk_lid_event;
	tk->lid_handler.connect = abov_tk_lid_connect;
	tk->lid_handler.disconnect = abov_tk_lid_disconnect;
	tk->lid_handler.name = "abov_tk_lid";
	tk->lid_handler.id_table = abov_tk_lid_ids;
	tk->lid_handler.private = tk;

	ret = input_register_handler(&tk->lid_handler);
	if (ret)
		return ret;

	return devm_add_action_or_reset(&tk->client->dev,
					abov_tk_lid_unregister, tk);
}

static int abov_tk_panel_notify(struct notifier_block *nb,
				unsigned long event, void *data)
{
	struct abov_tk *tk = container_of(nb, struct abov_tk, panel_nb);
	struct drm_panel_notifier *evdata = data;
	int blank;

	/* Before the display changes, so the keys go dark with it */
	if (event != DRM_PANEL_EARLY_EVENT_BLANK || !evdata || !evdata->data)
		return NOTIFY_DONE;

	blank = *(int *)evdata->data;
	if (blank == DRM_PANEL_BLANK_FPS_CHANGE)
		return NOTIFY_DONE;

	WRITE_ONCE(tk->display_on, blank == DRM_PANEL_BLANK_UNBLANK);
	queue_work(system_freezable_wq, &tk->power_work);

	return NOTIFY_OK;
}

static void abov_tk_panel_unregister(void *data)
{
	struct abov_tk *tk = data;

	drm_panel_notifier_unregister(tk->panel, &tk->panel_nb);
}

static int abov_tk_panel_register(struct abov_tk *tk)
{
	int ret;

	tk->panel_nb.notifier_call = abov_tk_panel_notify;
	ret = drm_panel_notifier_register(tk->panel, &tk->panel_nb);
	if (ret)
		return ret;

	return devm_add_action_or_reset(&tk->client->dev,
					abov_tk_panel_unregister, tk);
}

/* Runs after the IRQ, input device and lid handler are gone */
static void abov_tk_remove_power(void *data)
{
	struct abov_tk *tk = data;

	if (tk->powered)
		abov_tk_power_off(tk);
}

static int abov_tk_probe(struct i2c_client *client,
			 const struct i2c_device_id *id)
{
	struct device *dev = &client->dev;
	struct device_node *np;
	struct abov_tk *tk;
	u8 fw_ver;
	int i, ret;

	tk = devm_kzalloc(dev, sizeof(*tk), GFP_KERNEL);
	if (!tk)
		return -ENOMEM;

	np = of_parse_phandle(dev->of_node, "panel", 0);
	if (!np) {
		dev_err(dev, "no panel\n");
		return -EINVAL;
	}
	tk->panel = of_drm_find_panel(np);
	of_node_put(np);
	if (IS_ERR(tk->panel))
		return PTR_ERR(tk->panel);

	tk->client = client;
	mutex_init(&tk->lock);
	INIT_WORK(&tk->power_work, abov_tk_power_work);
	/* Lit at boot */
	tk->display_on = true;
	i2c_set_clientdata(client, tk);

	tk->supplies[0].supply = "vddo";
	tk->supplies[1].supply = "avdd";
	ret = devm_regulator_bulk_get(dev, ARRAY_SIZE(tk->supplies),
				      tk->supplies);
	if (ret)
		return ret;

	tk->led_supply = devm_regulator_get(dev, "led");
	if (IS_ERR(tk->led_supply))
		return PTR_ERR(tk->led_supply);

	ret = regulator_set_voltage(tk->supplies[1].consumer, ABOV_AVDD_UV,
				    ABOV_AVDD_UV);
	if (ret)
		return ret;

	ret = regulator_set_voltage(tk->led_supply, ABOV_LED_UV, ABOV_LED_UV);
	if (ret)
		return ret;

	ret = abov_tk_power_on(tk);
	if (ret)
		return ret;
	tk->powered = true;

	ret = devm_add_action_or_reset(dev, abov_tk_remove_power, tk);
	if (ret)
		return ret;

	ret = abov_tk_read(tk, ABOV_FW_VER, &fw_ver);
	if (ret) {
		dev_err(dev, "no response from the controller: %d\n", ret);
		return ret;
	}
	dev_info(dev, "firmware version 0x%02x\n", fw_ver);

	ret = abov_tk_set_led(tk);
	if (ret)
		return ret;

	tk->input = devm_input_allocate_device(dev);
	if (!tk->input)
		return -ENOMEM;

	tk->input->name = "sec_touchkey";
	tk->input->id.bustype = BUS_I2C;
	for (i = 0; i < ARRAY_SIZE(abov_keycodes); i++)
		input_set_capability(tk->input, EV_KEY, abov_keycodes[i]);

	ret = input_register_device(tk->input);
	if (ret)
		return ret;

	ret = devm_request_threaded_irq(dev, client->irq, NULL, abov_tk_irq,
					IRQF_ONESHOT, "abov-touchkey", tk);
	if (ret)
		return ret;

	tk->led.name = "button-backlight";
	tk->led.max_brightness = 1;
	tk->led.brightness_set_blocking = abov_tk_led_set;
	ret = devm_led_classdev_register(dev, &tk->led);
	if (ret)
		return ret;

	ret = abov_tk_lid_register(tk);
	if (ret)
		return ret;

	return abov_tk_panel_register(tk);
}

static const struct of_device_id abov_tk_of_match[] = {
	{ .compatible = "abov,mc96ft16xx" },
	{ }
};
MODULE_DEVICE_TABLE(of, abov_tk_of_match);

static const struct i2c_device_id abov_tk_id[] = {
	{ "mc96ft16xx", 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, abov_tk_id);

static struct i2c_driver abov_tk_driver = {
	.driver = {
		.name = "abov-touchkey",
		.of_match_table = abov_tk_of_match,
	},
	.probe = abov_tk_probe,
	.id_table = abov_tk_id,
};
module_i2c_driver(abov_tk_driver);

MODULE_DESCRIPTION("ABOV MC96FT16xx touch key driver");
MODULE_LICENSE("GPL v2");
