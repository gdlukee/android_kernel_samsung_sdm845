/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _DSI_DISPLAY_FLIP_H_
#define _DSI_DISPLAY_FLIP_H_

struct dsi_display;

int dsi_display_flip_init(struct dsi_display *display);
void dsi_display_flip_deinit(struct dsi_display *display);

#endif /* _DSI_DISPLAY_FLIP_H_ */
