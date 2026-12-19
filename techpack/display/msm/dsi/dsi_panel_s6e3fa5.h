/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _DSI_PANEL_S6E3FA5_H_
#define _DSI_PANEL_S6E3FA5_H_

#include <linux/types.h>

struct dsi_panel;

int dsi_panel_s6e3fa5_bl_register(struct dsi_panel *panel);
void dsi_panel_s6e3fa5_bl_unregister(struct dsi_panel *panel);
int dsi_panel_s6e3fa5_enable(struct dsi_panel *panel);
int dsi_panel_s6e3fa5_set_backlight(struct dsi_panel *panel, u32 bl_lvl);
int dsi_panel_s6e3fa5_set_lpm(struct dsi_panel *panel, bool enable);

#endif /* _DSI_PANEL_S6E3FA5_H_ */
