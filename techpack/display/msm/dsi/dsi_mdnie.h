/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * mDNIe (mobile Digital Natural Image engine) of Samsung display driver ICs:
 * gamut mapping, white point and accessibility color processing done by the
 * panel itself.
 */

#ifndef _DSI_MDNIE_H_
#define _DSI_MDNIE_H_

#include <linux/types.h>

struct dsi_display;
struct dsi_panel;
struct dsi_mdnie;

/* The values are the sysfs ABI of the Samsung driver */
enum dsi_mdnie_app {
	MDNIE_APP_UI,
	MDNIE_APP_VIDEO,
	MDNIE_APP_VIDEO_WARM,
	MDNIE_APP_VIDEO_COLD,
	MDNIE_APP_CAMERA,
	MDNIE_APP_NAVI,
	MDNIE_APP_GALLERY,
	MDNIE_APP_VT,
	MDNIE_APP_BROWSER,
	MDNIE_APP_EBOOK,
	MDNIE_APP_EMAIL,
	MDNIE_APP_GAME_LOW,
	MDNIE_APP_GAME_MID,
	MDNIE_APP_GAME_HIGH,
	MDNIE_APP_VIDEO_ENHANCER,
	MDNIE_APP_VIDEO_ENHANCER_THIRD,
	MDNIE_APP_TDMB,
	MDNIE_APP_MAX,
};

enum dsi_mdnie_mode {
	MDNIE_MODE_DYNAMIC,
	MDNIE_MODE_STANDARD,
	MDNIE_MODE_NATURAL,
	MDNIE_MODE_MOVIE,
	MDNIE_MODE_AUTO,
	MDNIE_MODE_READING,
	MDNIE_MODE_MAX,
};

enum dsi_mdnie_outdoor {
	MDNIE_OUTDOOR_OFF,
	MDNIE_OUTDOOR_ON,
	MDNIE_OUTDOOR_MAX,
};

enum dsi_mdnie_accessibility {
	MDNIE_ACCESSIBILITY_OFF,
	MDNIE_NEGATIVE,
	MDNIE_COLOR_BLIND,
	MDNIE_CURTAIN,
	MDNIE_GRAYSCALE,
	MDNIE_GRAYSCALE_NEGATIVE,
	MDNIE_COLOR_BLIND_HBM,
	MDNIE_ACCESSIBILITY_MAX,
};

enum dsi_mdnie_color {
	MDNIE_RED,
	MDNIE_GREEN,
	MDNIE_BLUE,
	MDNIE_NUM_COLORS,
};

/* Register writes of one setting, the first one holds the white point */
#define DSI_MDNIE_NUM_CMDS	3

struct dsi_mdnie_tune {
	const u8 *cmd[DSI_MDNIE_NUM_CMDS];
	size_t len[DSI_MDNIE_NUM_CMDS];
};

#define DSI_MDNIE_TUNE(a, b, c) {				\
	.cmd = { a, b, c },					\
	.len = { sizeof(a), sizeof(b), sizeof(c) },		\
}

/**
 * struct dsi_mdnie_data - mDNIe settings of a panel
 * @tune:		Settings by scenario, mode and outdoor mode, NULL
 *			where the panel has none
 * @bypass:		mDNIe off
 * @negative:		Inverted colors
 * @color_blind:	Color blindness correction
 * @curtain:		Black screen
 * @grayscale:		Grayscale
 * @grayscale_negative:	Inverted grayscale
 * @hbm_ce:		Color enhancement for high brightness mode
 * @key_on:		Unlocks the mDNIe registers
 * @key_off:		Locks them again
 * @key_len:		Length of @key_on and @key_off
 * @white:		Offsets of the white point in the first command
 * @color_blind_offset:	Offset of the color blindness coefficients in the
 *			first command
 */
struct dsi_mdnie_data {
	const struct dsi_mdnie_tune *const (*tune)[MDNIE_MODE_MAX]
						   [MDNIE_OUTDOOR_MAX];
	const struct dsi_mdnie_tune *bypass;
	const struct dsi_mdnie_tune *negative;
	const struct dsi_mdnie_tune *color_blind;
	const struct dsi_mdnie_tune *curtain;
	const struct dsi_mdnie_tune *grayscale;
	const struct dsi_mdnie_tune *grayscale_negative;
	const struct dsi_mdnie_tune *hbm_ce;

	const u8 *key_on;
	const u8 *key_off;
	size_t key_len;

	unsigned int white[MDNIE_NUM_COLORS];
	unsigned int color_blind_offset;
};

struct dsi_mdnie *dsi_mdnie_create(struct dsi_panel *panel,
				   const struct dsi_mdnie_data *data);
void dsi_mdnie_destroy(struct dsi_mdnie *mdnie);

/* Adds and removes the sysfs interface */
int dsi_mdnie_register(struct dsi_mdnie *mdnie, struct dsi_display *display);
void dsi_mdnie_unregister(struct dsi_mdnie *mdnie);

/*
 * Called by the panel driver with the panel lock held. The state changes
 * take effect with the next dsi_mdnie_sync().
 *
 * dsi_mdnie_set_white() takes the white point of panel @sel, as
 * MDNIE_NUM_COLORS bytes for each mode.
 */
void dsi_mdnie_set_white(struct dsi_mdnie *mdnie, int sel, const u8 *white);
void dsi_mdnie_reset(struct dsi_mdnie *mdnie);
void dsi_mdnie_set_lpm(struct dsi_mdnie *mdnie, bool lpm);
void dsi_mdnie_set_hbm(struct dsi_mdnie *mdnie, bool hbm);
int dsi_mdnie_sync(struct dsi_mdnie *mdnie);

#endif /* _DSI_MDNIE_H_ */
