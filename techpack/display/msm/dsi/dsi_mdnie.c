// SPDX-License-Identifier: GPL-2.0-only
/*
 * mDNIe control of Samsung display driver ICs, with the sysfs interface of
 * the Samsung driver in /sys/class/mdnie/mdnie:
 *
 * mode		Screen mode (enum dsi_mdnie_mode), mode_max the number of modes
 * scenario	Content type (enum dsi_mdnie_app)
 * outdoor	Outdoor (sunlight) visibility enhancement, 0 or 1
 * bypass	mDNIe off, 0 or 1
 * accessibility Accessibility mode (enum dsi_mdnie_accessibility), followed
 *		by 9 (12 for the HBM variant) 16-bit hexadecimal color blindness
 *		coefficients
 * negative	Inverted colors, 0 or 1
 * sensorRGB	White point gains, "R G B" from 0 to 255
 *
 * Based on the Samsung mDNIe lite driver:
 * Copyright (C) 2012, Samsung Electronics. All rights reserved.
 */

#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <video/mipi_display.h>

#include "dsi_clk.h"
#include "dsi_display.h"
#include "dsi_mdnie.h"
#include "dsi_panel.h"

/* Longest register write of a setting */
#define MDNIE_MAX_CMD_LEN		64

/* Color blindness coefficients: 9 16-bit values, 12 for the HBM variant */
#define MDNIE_COLOR_BLIND_LEN		18
#define MDNIE_COLOR_BLIND_HBM_LEN	24

/* White point gain that keeps the white point of the setting */
#define MDNIE_GAIN_MAX			255

struct dsi_mdnie {
	struct dsi_panel *panel;
	const struct dsi_mdnie_data *data;
	struct dsi_display *display;
	struct device *dev;

	/* Settings from sysfs */
	int app;
	int mode;
	int outdoor;
	int bypass;
	int accessibility;
	u8 color_blind[MDNIE_COLOR_BLIND_HBM_LEN];
	/* 0 keeps the coefficients of the setting */
	size_t color_blind_len;
	unsigned int gain[MDNIE_NUM_COLORS];

	/* Panel state */
	bool lpm;
	bool hbm;
	/* White point of each panel by mode, from its color coordinates */
	u8 white[2][MDNIE_MODE_MAX][MDNIE_NUM_COLORS];
	bool white_valid[2];

	/* The panel does not have the current setting */
	bool dirty;
};

static struct class *dsi_mdnie_class;

/* In low power mode only the accessibility modes needed to read stay */
static bool dsi_mdnie_lpm_bypass(const struct dsi_mdnie *mdnie)
{
	switch (mdnie->accessibility) {
	case MDNIE_COLOR_BLIND:
	case MDNIE_COLOR_BLIND_HBM:
	case MDNIE_CURTAIN:
	case MDNIE_GRAYSCALE:
		return false;
	default:
		return true;
	}
}

/* Accessibility first, then high brightness and the screen mode */
static const struct dsi_mdnie_tune *dsi_mdnie_select(
		const struct dsi_mdnie *mdnie)
{
	const struct dsi_mdnie_data *data = mdnie->data;
	const struct dsi_mdnie_tune *tune;

	if (mdnie->bypass || (mdnie->lpm && dsi_mdnie_lpm_bypass(mdnie)))
		return data->bypass;

	switch (mdnie->accessibility) {
	case MDNIE_NEGATIVE:
		return data->negative;
	case MDNIE_COLOR_BLIND:
	case MDNIE_COLOR_BLIND_HBM:
		return data->color_blind;
	case MDNIE_CURTAIN:
		return data->curtain;
	case MDNIE_GRAYSCALE:
		return data->grayscale;
	case MDNIE_GRAYSCALE_NEGATIVE:
		return data->grayscale_negative;
	default:
		break;
	}

	if (mdnie->hbm && mdnie->mode == MDNIE_MODE_AUTO && data->hbm_ce)
		return data->hbm_ce;

	tune = data->tune[mdnie->app][mdnie->mode][mdnie->outdoor];
	/* Scenarios without an outdoor setting of their own */
	if (!tune && mdnie->outdoor)
		tune = data->hbm_ce;
	if (!tune)
		tune = data->tune[mdnie->app][mdnie->mode][MDNIE_OUTDOOR_OFF];
	if (!tune)
		tune = data->tune[MDNIE_APP_UI][mdnie->mode][MDNIE_OUTDOOR_OFF];

	return tune;
}

/*
 * The mode whose panel white point a setting gets: the Samsung driver writes
 * the white point of each mode into the settings of that mode, except for
 * the eBook scenario and the reading mode. A setting used in several modes
 * keeps the white point written last.
 */
static int dsi_mdnie_white_mode(const struct dsi_mdnie_data *data,
				const struct dsi_mdnie_tune *tune)
{
	int app, mode;

	for (app = MDNIE_APP_MAX - 1; app >= 0; app--) {
		if (app == MDNIE_APP_EBOOK)
			continue;
		for (mode = MDNIE_MODE_READING - 1; mode >= 0; mode--)
			if (data->tune[app][mode][MDNIE_OUTDOOR_OFF] == tune)
				return mode;
	}

	return -1;
}

static void dsi_mdnie_set_white_point(const struct dsi_mdnie *mdnie,
				      const struct dsi_mdnie_tune *tune,
				      u8 *cmd)
{
	const struct dsi_mdnie_data *data = mdnie->data;
	int sel = mdnie->panel->sel ? 1 : 0;
	int mode = dsi_mdnie_white_mode(data, tune);
	int c;

	for (c = 0; c < MDNIE_NUM_COLORS; c++) {
		u8 *white;

		if (WARN_ON(data->white[c] >= tune->len[0]))
			return;
		white = &cmd[data->white[c]];
		if (mode >= 0 && mdnie->white_valid[sel])
			*white = mdnie->white[sel][mode][c];
		*white = DIV_ROUND_CLOSEST(*white * mdnie->gain[c],
					   MDNIE_GAIN_MAX);
	}
}

static int dsi_mdnie_send(struct dsi_mdnie *mdnie,
			  const struct dsi_mdnie_tune *tune, const u8 *first)
{
	const struct dsi_mdnie_data *data = mdnie->data;
	struct dsi_panel *panel = mdnie->panel;
	const struct mipi_dsi_host_ops *ops = panel->host->ops;
	const u8 *bufs[DSI_MDNIE_NUM_CMDS + 2];
	size_t lens[DSI_MDNIE_NUM_CMDS + 2];
	ssize_t rc;
	int i, n = 0;

	bufs[n] = data->key_on;
	lens[n++] = data->key_len;
	for (i = 0; i < DSI_MDNIE_NUM_CMDS; i++) {
		bufs[n] = i ? tune->cmd[i] : first;
		lens[n++] = tune->len[i];
	}
	bufs[n] = data->key_off;
	lens[n++] = data->key_len;

	for (i = 0; i < n; i++) {
		struct mipi_dsi_msg msg = {
			.channel = panel->mipi_device.channel,
			.type = MIPI_DSI_DCS_LONG_WRITE,
			.tx_buf = bufs[i],
			.tx_len = lens[i],
			/* Send all writes in one transfer */
			.flags = i == n - 1 ? MIPI_DSI_MSG_LASTCOMMAND : 0,
		};

		rc = ops->transfer(panel->host, &msg);
		if (rc < 0)
			return rc;
	}

	return 0;
}

int dsi_mdnie_sync(struct dsi_mdnie *mdnie)
{
	const struct dsi_mdnie_data *data = mdnie->data;
	const struct dsi_mdnie_tune *tune;
	u8 first[MDNIE_MAX_CMD_LEN];
	int rc;

	if (!mdnie->dirty)
		return 0;

	tune = dsi_mdnie_select(mdnie);
	if (!tune || WARN_ON(tune->len[0] > sizeof(first)))
		return -EINVAL;

	memcpy(first, tune->cmd[0], tune->len[0]);
	if (tune == data->color_blind && mdnie->color_blind_len) {
		if (!WARN_ON(data->color_blind_offset +
			     mdnie->color_blind_len > tune->len[0]))
			memcpy(&first[data->color_blind_offset],
			       mdnie->color_blind, mdnie->color_blind_len);
	} else if (tune != data->bypass &&
		   mdnie->accessibility == MDNIE_ACCESSIBILITY_OFF) {
		dsi_mdnie_set_white_point(mdnie, tune, first);
	}

	rc = dsi_mdnie_send(mdnie, tune, first);
	if (rc) {
		DSI_ERR("[%s] failed to send mDNIe setting, rc=%d\n",
			mdnie->panel->name, rc);
		return rc;
	}

	mdnie->dirty = false;
	DSI_DEBUG("[%s] mDNIe: app %d mode %d outdoor %d bypass %d accessibility %d lpm %d hbm %d\n",
		  mdnie->panel->name, mdnie->app, mdnie->mode, mdnie->outdoor,
		  mdnie->bypass, mdnie->accessibility, mdnie->lpm, mdnie->hbm);

	return 0;
}

void dsi_mdnie_set_white(struct dsi_mdnie *mdnie, int sel, const u8 *white)
{
	sel = sel ? 1 : 0;
	if (mdnie->white_valid[sel] &&
	    !memcmp(mdnie->white[sel], white, sizeof(mdnie->white[sel])))
		return;

	memcpy(mdnie->white[sel], white, sizeof(mdnie->white[sel]));
	mdnie->white_valid[sel] = true;
	mdnie->dirty = true;
}

/* The panel was reset and lost the setting */
void dsi_mdnie_reset(struct dsi_mdnie *mdnie)
{
	mdnie->lpm = false;
	mdnie->dirty = true;
}

void dsi_mdnie_set_lpm(struct dsi_mdnie *mdnie, bool lpm)
{
	if (mdnie->lpm == lpm)
		return;

	mdnie->lpm = lpm;
	mdnie->dirty = true;
}

void dsi_mdnie_set_hbm(struct dsi_mdnie *mdnie, bool hbm)
{
	if (mdnie->hbm == hbm)
		return;

	mdnie->hbm = hbm;
	mdnie->dirty = true;
}

/* Sends a setting changed through sysfs, with the panel lock held */
static void dsi_mdnie_apply(struct dsi_mdnie *mdnie)
{
	struct dsi_display *display = mdnie->display;
	int rc;

	mdnie->dirty = true;

	/* Otherwise it is sent when the panel is turned on */
	if (!dsi_panel_initialized(mdnie->panel))
		return;

	rc = dsi_display_clk_ctrl(display->dsi_clk_handle, DSI_CORE_CLK,
				  DSI_CLK_ON);
	if (rc) {
		DSI_ERR("[%s] failed to enable DSI core clocks, rc=%d\n",
			display->name, rc);
		return;
	}

	dsi_mdnie_sync(mdnie);

	dsi_display_clk_ctrl(display->dsi_clk_handle, DSI_CORE_CLK,
			     DSI_CLK_OFF);
}

static ssize_t dsi_mdnie_store_int(struct dsi_mdnie *mdnie, const char *buf,
				   size_t count, int *setting, int max)
{
	int val, rc;

	rc = kstrtoint(buf, 10, &val);
	if (rc)
		return rc;
	if (val < 0 || val >= max)
		return -EINVAL;

	mutex_lock(&mdnie->panel->panel_lock);
	if (*setting != val) {
		*setting = val;
		dsi_mdnie_apply(mdnie);
	}
	mutex_unlock(&mdnie->panel->panel_lock);

	return count;
}

#define DSI_MDNIE_INT_ATTR(_name, _setting, _max)			\
static ssize_t _name##_show(struct device *dev,				\
			    struct device_attribute *attr, char *buf)	\
{									\
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);			\
									\
	return scnprintf(buf, PAGE_SIZE, "%d\n",			\
			 READ_ONCE(mdnie->_setting));			\
}									\
									\
static ssize_t _name##_store(struct device *dev,			\
			     struct device_attribute *attr,		\
			     const char *buf, size_t count)		\
{									\
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);			\
									\
	return dsi_mdnie_store_int(mdnie, buf, count,			\
				   &mdnie->_setting, _max);		\
}									\
static DEVICE_ATTR_RW(_name)

DSI_MDNIE_INT_ATTR(mode, mode, MDNIE_MODE_MAX);
DSI_MDNIE_INT_ATTR(scenario, app, MDNIE_APP_MAX);
DSI_MDNIE_INT_ATTR(outdoor, outdoor, MDNIE_OUTDOOR_MAX);
DSI_MDNIE_INT_ATTR(bypass, bypass, 2);

static ssize_t mode_max_show(struct device *dev,
			     struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%d\n", MDNIE_MODE_MAX);
}
static DEVICE_ATTR_RO(mode_max);

static ssize_t accessibility_show(struct device *dev,
				  struct device_attribute *attr, char *buf)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n",
			 READ_ONCE(mdnie->accessibility));
}

static ssize_t accessibility_store(struct device *dev,
				   struct device_attribute *attr,
				   const char *buf, size_t count)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);
	unsigned int coef[MDNIE_COLOR_BLIND_HBM_LEN / 2];
	int val, n, i, len = 0;

	n = sscanf(buf, "%d %x %x %x %x %x %x %x %x %x %x %x %x", &val,
		   &coef[0], &coef[1], &coef[2], &coef[3], &coef[4], &coef[5],
		   &coef[6], &coef[7], &coef[8], &coef[9], &coef[10],
		   &coef[11]);
	if (n < 1 || val < 0 || val >= MDNIE_ACCESSIBILITY_MAX)
		return -EINVAL;

	if (n > 1) {
		if (val == MDNIE_COLOR_BLIND)
			len = MDNIE_COLOR_BLIND_LEN;
		else if (val == MDNIE_COLOR_BLIND_HBM)
			len = MDNIE_COLOR_BLIND_HBM_LEN;
		if (n - 1 < len / 2)
			return -EINVAL;
	}

	mutex_lock(&mdnie->panel->panel_lock);
	mdnie->accessibility = val;
	/* Little endian in the registers */
	for (i = 0; i < len / 2; i++) {
		mdnie->color_blind[i * 2] = coef[i] & 0xff;
		mdnie->color_blind[i * 2 + 1] = (coef[i] >> 8) & 0xff;
	}
	mdnie->color_blind_len = len;
	dsi_mdnie_apply(mdnie);
	mutex_unlock(&mdnie->panel->panel_lock);

	return count;
}
static DEVICE_ATTR_RW(accessibility);

static ssize_t negative_show(struct device *dev,
			     struct device_attribute *attr, char *buf)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n",
			 READ_ONCE(mdnie->accessibility) == MDNIE_NEGATIVE);
}

static ssize_t negative_store(struct device *dev,
			      struct device_attribute *attr,
			      const char *buf, size_t count)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);
	bool negative;
	int rc;

	rc = kstrtobool(buf, &negative);
	if (rc)
		return rc;

	mutex_lock(&mdnie->panel->panel_lock);
	if (negative && mdnie->accessibility != MDNIE_NEGATIVE) {
		mdnie->accessibility = MDNIE_NEGATIVE;
		dsi_mdnie_apply(mdnie);
	} else if (!negative && mdnie->accessibility == MDNIE_NEGATIVE) {
		mdnie->accessibility = MDNIE_ACCESSIBILITY_OFF;
		dsi_mdnie_apply(mdnie);
	}
	mutex_unlock(&mdnie->panel->panel_lock);

	return count;
}
static DEVICE_ATTR_RW(negative);

static ssize_t sensorRGB_show(struct device *dev,
			      struct device_attribute *attr, char *buf)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);
	unsigned int gain[MDNIE_NUM_COLORS];

	mutex_lock(&mdnie->panel->panel_lock);
	memcpy(gain, mdnie->gain, sizeof(gain));
	mutex_unlock(&mdnie->panel->panel_lock);

	return scnprintf(buf, PAGE_SIZE, "%u %u %u\n", gain[MDNIE_RED],
			 gain[MDNIE_GREEN], gain[MDNIE_BLUE]);
}

static ssize_t sensorRGB_store(struct device *dev,
			       struct device_attribute *attr,
			       const char *buf, size_t count)
{
	struct dsi_mdnie *mdnie = dev_get_drvdata(dev);
	unsigned int gain[MDNIE_NUM_COLORS];
	int c;

	if (sscanf(buf, "%u %u %u", &gain[MDNIE_RED], &gain[MDNIE_GREEN],
		   &gain[MDNIE_BLUE]) != MDNIE_NUM_COLORS)
		return -EINVAL;
	for (c = 0; c < MDNIE_NUM_COLORS; c++)
		if (gain[c] > MDNIE_GAIN_MAX)
			return -EINVAL;

	mutex_lock(&mdnie->panel->panel_lock);
	if (memcmp(mdnie->gain, gain, sizeof(gain))) {
		memcpy(mdnie->gain, gain, sizeof(gain));
		dsi_mdnie_apply(mdnie);
	}
	mutex_unlock(&mdnie->panel->panel_lock);

	return count;
}
static DEVICE_ATTR_RW(sensorRGB);

static struct attribute *dsi_mdnie_attrs[] = {
	&dev_attr_mode.attr,
	&dev_attr_mode_max.attr,
	&dev_attr_scenario.attr,
	&dev_attr_outdoor.attr,
	&dev_attr_bypass.attr,
	&dev_attr_accessibility.attr,
	&dev_attr_negative.attr,
	&dev_attr_sensorRGB.attr,
	NULL,
};
ATTRIBUTE_GROUPS(dsi_mdnie);

int dsi_mdnie_register(struct dsi_mdnie *mdnie, struct dsi_display *display)
{
	struct device *dev;

	if (dsi_mdnie_class)
		return -EBUSY;

	dsi_mdnie_class = class_create(THIS_MODULE, "mdnie");
	if (IS_ERR(dsi_mdnie_class)) {
		int rc = PTR_ERR(dsi_mdnie_class);

		dsi_mdnie_class = NULL;
		return rc;
	}

	mdnie->display = display;
	dev = device_create_with_groups(dsi_mdnie_class, NULL, 0, mdnie,
					dsi_mdnie_groups, "mdnie");
	if (IS_ERR(dev)) {
		class_destroy(dsi_mdnie_class);
		dsi_mdnie_class = NULL;
		return PTR_ERR(dev);
	}
	mdnie->dev = dev;

	return 0;
}

void dsi_mdnie_unregister(struct dsi_mdnie *mdnie)
{
	if (!mdnie->dev)
		return;

	device_unregister(mdnie->dev);
	mdnie->dev = NULL;
	class_destroy(dsi_mdnie_class);
	dsi_mdnie_class = NULL;
}

struct dsi_mdnie *dsi_mdnie_create(struct dsi_panel *panel,
				   const struct dsi_mdnie_data *data)
{
	struct dsi_mdnie *mdnie;
	int c;

	mdnie = kzalloc(sizeof(*mdnie), GFP_KERNEL);
	if (!mdnie)
		return ERR_PTR(-ENOMEM);

	mdnie->panel = panel;
	mdnie->data = data;
	mdnie->mode = MDNIE_MODE_AUTO;
	for (c = 0; c < MDNIE_NUM_COLORS; c++)
		mdnie->gain[c] = MDNIE_GAIN_MAX;
	mdnie->dirty = true;

	return mdnie;
}

void dsi_mdnie_destroy(struct dsi_mdnie *mdnie)
{
	kfree(mdnie);
}
