/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Samsung S6E3FA5 (AMS420QW01) mDNIe settings.
 *
 * Imported from the Samsung display driver:
 * Copyright (C) 2017, Samsung Electronics. All rights reserved.
 */

#ifndef _DSI_PANEL_S6E3FA5_MDNIE_H_
#define _DSI_PANEL_S6E3FA5_MDNIE_H_

#include "dsi_mdnie.h"

/* Offsets in the first register (DFh) of a setting */
#define S6E3FA5_MDNIE_COLOR_BLIND	32
#define S6E3FA5_MDNIE_WHITE_RED		0x32
#define S6E3FA5_MDNIE_WHITE_GREEN	0x34
#define S6E3FA5_MDNIE_WHITE_BLUE	0x36

static const u8 DSI_BYPASS_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BYPASS_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BYPASS_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x00, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_NEGATIVE_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0x00, //ascr_skin_Wr
	0x00, //ascr_skin_Wg
	0x00, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0x00, //ascr_Wr
	0xff, //ascr_Kr
	0x00, //ascr_Wg
	0xff, //ascr_Kg
	0x00, //ascr_Wb
	0xff, //ascr_Kb
};

static const u8 DSI_NEGATIVE_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_NEGATIVE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GRAYSCALE_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0x4c, //ascr_skin_Rr
	0x4c, //ascr_skin_Rg
	0x4c, //ascr_skin_Rb
	0xe2, //ascr_skin_Yr
	0xe2, //ascr_skin_Yg
	0xe2, //ascr_skin_Yb
	0x69, //ascr_skin_Mr
	0x69, //ascr_skin_Mg
	0x69, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0xb3, //ascr_Cr
	0x4c, //ascr_Rr
	0xb3, //ascr_Cg
	0x4c, //ascr_Rg
	0xb3, //ascr_Cb
	0x4c, //ascr_Rb
	0x69, //ascr_Mr
	0x96, //ascr_Gr
	0x69, //ascr_Mg
	0x96, //ascr_Gg
	0x69, //ascr_Mb
	0x96, //ascr_Gb
	0xe2, //ascr_Yr
	0x1d, //ascr_Br
	0xe2, //ascr_Yg
	0x1d, //ascr_Bg
	0xe2, //ascr_Yb
	0x1d, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GRAYSCALE_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GRAYSCALE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GRAYSCALE_NEGATIVE_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0x4c, //ascr_skin_Rr
	0x4c, //ascr_skin_Rg
	0x4c, //ascr_skin_Rb
	0xe2, //ascr_skin_Yr
	0xe2, //ascr_skin_Yg
	0xe2, //ascr_skin_Yb
	0x69, //ascr_skin_Mr
	0x69, //ascr_skin_Mg
	0x69, //ascr_skin_Mb
	0x00, //ascr_skin_Wr
	0x00, //ascr_skin_Wg
	0x00, //ascr_skin_Wb
	0xb3, //ascr_Cr
	0x4c, //ascr_Rr
	0xb3, //ascr_Cg
	0x4c, //ascr_Rg
	0xb3, //ascr_Cb
	0x4c, //ascr_Rb
	0x69, //ascr_Mr
	0x96, //ascr_Gr
	0x69, //ascr_Mg
	0x96, //ascr_Gg
	0x69, //ascr_Mb
	0x96, //ascr_Gb
	0xe2, //ascr_Yr
	0x1d, //ascr_Br
	0xe2, //ascr_Yg
	0x1d, //ascr_Bg
	0xe2, //ascr_Yb
	0x1d, //ascr_Bb
	0x00, //ascr_Wr
	0xff, //ascr_Kr
	0x00, //ascr_Wg
	0xff, //ascr_Kg
	0x00, //ascr_Wb
	0xff, //ascr_Kb
};

static const u8 DSI_GRAYSCALE_NEGATIVE_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GRAYSCALE_NEGATIVE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_COLOR_BLIND_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_COLOR_BLIND_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_COLOR_BLIND_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_HBM_CE_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_HBM_CE_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x20,
	0x00, //curve_0
	0x21, //curve_1
	0x38, //curve_2
	0x4c, //curve_3
	0x5d, //curve_4
	0x6e, //curve_5
	0x7d, //curve_6
	0x8c, //curve_7
	0x9a, //curve_8
	0xa8, //curve_9
	0xb5, //curve_10
	0xc2, //curve_11
	0xcf, //curve_12
	0xdc, //curve_13
	0xe8, //curve_14
	0xf5, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_HBM_CE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_SCREEN_CURTAIN_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0x00, //ascr_Rr
	0x00, //ascr_Cg
	0x00, //ascr_Rg
	0x00, //ascr_Cb
	0x00, //ascr_Rb
	0x00, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0x00, //ascr_Gg
	0x00, //ascr_Mb
	0x00, //ascr_Gb
	0x00, //ascr_Yr
	0x00, //ascr_Br
	0x00, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0x00, //ascr_Bb
	0x00, //ascr_Wr
	0x00, //ascr_Kr
	0x00, //ascr_Wg
	0x00, //ascr_Kg
	0x00, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_SCREEN_CURTAIN_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_SCREEN_CURTAIN_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_ENHANCER_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xff, //ascr_skin_Rr
	0x48, //ascr_skin_Rg
	0x58, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_ENHANCER_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x00, //de_maxplus 11
	0x40,
	0x00, //de_maxminus 11
	0x40,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x0a, //curve_1
	0x17, //curve_2
	0x26, //curve_3
	0x36, //curve_4
	0x49, //curve_5
	0x5c, //curve_6
	0x6f, //curve_7
	0x82, //curve_8
	0x95, //curve_9
	0xa8, //curve_10
	0xbb, //curve_11
	0xcb, //curve_12
	0xdb, //curve_13
	0xeb, //curve_14
	0xf8, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_ENHANCER_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_ENHANCER_THIRD_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xff, //ascr_skin_Rr
	0x48, //ascr_skin_Rg
	0x58, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_ENHANCER_THIRD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x00, //de_maxplus 11
	0x40,
	0x00, //de_maxminus 11
	0x40,
	0x01, //cs_gain 10
	0x20,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x82, //curve_8
	0x95, //curve_9
	0xa8, //curve_10
	0xbb, //curve_11
	0xcb, //curve_12
	0xdb, //curve_13
	0xeb, //curve_14
	0xf8, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_ENHANCER_THIRD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_UI_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_UI_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_UI_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_UI_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_UI_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_UI_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_UI_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_UI_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_UI_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_UI_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_UI_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_UI_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_UI_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x2c, //ascr_skin_Rg
	0x40, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xf0, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xd8, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xd9, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_UI_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_UI_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_OUTDOOR_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_OUTDOOR_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_OUTDOOR_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VIDEO_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x00, //de_maxplus 11
	0x40,
	0x00, //de_maxminus 11
	0x40,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VIDEO_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xff, //ascr_skin_Rr
	0x50, //ascr_skin_Rg
	0x60, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf4, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x00, //de_maxplus 11
	0x40,
	0x00, //de_maxminus 11
	0x40,
	0x01, //cs_gain 10
	0x20,
	0x00, //curve_0
	0x0a, //curve_1
	0x17, //curve_2
	0x26, //curve_3
	0x36, //curve_4
	0x49, //curve_5
	0x5c, //curve_6
	0x6f, //curve_7
	0x82, //curve_8
	0x95, //curve_9
	0xa8, //curve_10
	0xbb, //curve_11
	0xcb, //curve_12
	0xdb, //curve_13
	0xeb, //curve_14
	0xf8, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VIDEO_WARM_OUTDOOR_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_WARM_OUTDOOR_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_WARM_OUTDOOR_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VIDEO_WARM_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_WARM_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_WARM_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VIDEO_COLD_OUTDOOR_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_COLD_OUTDOOR_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_COLD_OUTDOOR_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VIDEO_COLD_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VIDEO_COLD_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VIDEO_COLD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_CAMERA_OUTDOOR_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_OUTDOOR_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_OUTDOOR_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_CAMERA_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_CAMERA_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_CAMERA_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_CAMERA_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_CAMERA_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x20, //ascr_skin_Rg
	0x3e, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xf9, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xf0, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xf6, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xf9, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_CAMERA_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_CAMERA_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GALLERY_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GALLERY_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GALLERY_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GALLERY_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GALLERY_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GALLERY_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GALLERY_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GALLERY_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GALLERY_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GALLERY_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GALLERY_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GALLERY_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_GALLERY_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x20, //ascr_skin_Rg
	0x3e, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xf9, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xf0, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xf6, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xf9, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GALLERY_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GALLERY_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VT_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VT_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VT_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VT_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VT_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VT_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VT_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VT_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VT_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_VT_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VT_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VT_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_VT_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_VT_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_VT_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_BROWSER_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BROWSER_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BROWSER_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_BROWSER_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BROWSER_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BROWSER_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_BROWSER_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BROWSER_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BROWSER_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_BROWSER_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BROWSER_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BROWSER_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_BROWSER_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x20, //ascr_skin_Rg
	0x3e, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xf9, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_BROWSER_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_BROWSER_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_EBOOK_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EBOOK_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EBOOK_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_EBOOK_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EBOOK_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EBOOK_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_EBOOK_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EBOOK_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EBOOK_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_EBOOK_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EBOOK_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EBOOK_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_EBOOK_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf9, //ascr_skin_Wg
	0xe9, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf6, //ascr_Wg
	0x00, //ascr_Kg
	0xe6, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EBOOK_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EBOOK_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_EMAIL_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf9, //ascr_skin_Wg
	0xe9, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xfb, //ascr_Wg
	0x00, //ascr_Kg
	0xee, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_EMAIL_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_EMAIL_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_GAME_LOW_MDNIE_1[] = {
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GAME_LOW_MDNIE_2[] = {
	0xDE,
	0x01, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x00, //de_maxplus 11
	0x00,
	0x00, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x04, //curve_1
	0x0a, //curve_2
	0x0f, //curve_3
	0x1d, //curve_4
	0x2b, //curve_5
	0x3a, //curve_6
	0x49, //curve_7
	0x58, //curve_8
	0x67, //curve_9
	0x76, //curve_10
	0x85, //curve_11
	0x94, //curve_12
	0xa3, //curve_13
	0xb2, //curve_14
	0xc1, //curve_15
	0x00, //curve_16
	0xd0,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GAME_LOW_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo aolce 00 00 00
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
};

static const u8 DSI_GAME_MID_MDNIE_1[] = {
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GAME_MID_MDNIE_2[] = {
	0xDE,
	0x01, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x00, //de_maxplus 11
	0x00,
	0x00, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x04, //curve_1
	0x0a, //curve_2
	0x0f, //curve_3
	0x1d, //curve_4
	0x2b, //curve_5
	0x3a, //curve_6
	0x49, //curve_7
	0x58, //curve_8
	0x67, //curve_9
	0x76, //curve_10
	0x85, //curve_11
	0x94, //curve_12
	0xa3, //curve_13
	0xb2, //curve_14
	0xc1, //curve_15
	0x00, //curve_16
	0xd0,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GAME_MID_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo aolce 00 00 00
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
};

static const u8 DSI_GAME_HIGH_MDNIE_1[] = {
	0xDF,
	0x00, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_GAME_HIGH_MDNIE_2[] = {
	0xDE,
	0x01, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x00, //de_maxplus 11
	0x00,
	0x00, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x06, //curve_1
	0x14, //curve_2
	0x1d, //curve_3
	0x26, //curve_4
	0x32, //curve_5
	0x42, //curve_6
	0x52, //curve_7
	0x62, //curve_8
	0x72, //curve_9
	0x82, //curve_10
	0x92, //curve_11
	0xa2, //curve_12
	0xb2, //curve_13
	0xc2, //curve_14
	0xd2, //curve_15
	0x00, //curve_16
	0xe2,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_GAME_HIGH_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo aolce 00 00 00
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
};

static const u8 DSI_TDMB_STANDARD_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xfd, //ascr_skin_Rr
	0x24, //ascr_skin_Rg
	0x2e, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x41, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x40, //ascr_skin_Mg
	0xea, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xfd, //ascr_Rr
	0xf1, //ascr_Cg
	0x24, //ascr_Rg
	0xec, //ascr_Cb
	0x2e, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x40, //ascr_Mg
	0xe8, //ascr_Gg
	0xea, //ascr_Mb
	0x31, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x41, //ascr_Yb
	0xe6, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_TDMB_STANDARD_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_TDMB_STANDARD_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_TDMB_NATURAL_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xdc, //ascr_skin_Rr
	0x18, //ascr_skin_Rg
	0x27, //ascr_skin_Rb
	0xf8, //ascr_skin_Yr
	0xef, //ascr_skin_Yg
	0x53, //ascr_skin_Yb
	0xe1, //ascr_skin_Mr
	0x41, //ascr_skin_Mg
	0xe3, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x90, //ascr_Cr
	0xdc, //ascr_Rr
	0xf4, //ascr_Cg
	0x18, //ascr_Rg
	0xec, //ascr_Cb
	0x27, //ascr_Rb
	0xe1, //ascr_Mr
	0x87, //ascr_Gr
	0x41, //ascr_Mg
	0xed, //ascr_Gg
	0xe3, //ascr_Mb
	0x4c, //ascr_Gb
	0xf8, //ascr_Yr
	0x2a, //ascr_Br
	0xef, //ascr_Yg
	0x31, //ascr_Bg
	0x53, //ascr_Yb
	0xe2, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_TDMB_NATURAL_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_TDMB_NATURAL_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_TDMB_DYNAMIC_MDNIE_1[] = {
	//start
	0xDF,
	0x02, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x37, //ascr_dist_up
	0x29, //ascr_dist_down
	0x47, //ascr_dist_left
	0x19, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x25,
	0x3d,
	0x00, //ascr_div_down
	0x31,
	0xf4,
	0x00, //ascr_div_right
	0x51,
	0xec,
	0x00, //ascr_div_left
	0x1c,
	0xd8,
	0xe8, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xf7, //ascr_skin_Yr
	0xee, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xf2, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xec, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xf7, //ascr_skin_Wg
	0xef, //ascr_skin_Wb
	0x5c, //ascr_Cr
	0xe8, //ascr_Rr
	0xf8, //ascr_Cg
	0x00, //ascr_Rg
	0xee, //ascr_Cb
	0x00, //ascr_Rb
	0xf2, //ascr_Mr
	0x52, //ascr_Gr
	0x00, //ascr_Mg
	0xef, //ascr_Gg
	0xec, //ascr_Mb
	0x00, //ascr_Gb
	0xf7, //ascr_Yr
	0x2c, //ascr_Br
	0xee, //ascr_Yg
	0x33, //ascr_Bg
	0x00, //ascr_Yb
	0xeb, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xf7, //ascr_Wg
	0x00, //ascr_Kg
	0xef, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_TDMB_DYNAMIC_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_TDMB_DYNAMIC_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const u8 DSI_TDMB_MOVIE_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x67, //ascr_skin_cb
	0xa9, //ascr_skin_cr
	0x0c, //ascr_dist_up
	0x0c, //ascr_dist_down
	0x0c, //ascr_dist_left
	0x0c, //ascr_dist_right
	0x00, //ascr_div_up 20
	0xaa,
	0xab,
	0x00, //ascr_div_down
	0xaa,
	0xab,
	0x00, //ascr_div_right
	0xaa,
	0xab,
	0x00, //ascr_div_left
	0xaa,
	0xab,
	0xff, //ascr_skin_Rr
	0x00, //ascr_skin_Rg
	0x00, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xff, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xff, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xff, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xff, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_TDMB_MOVIE_MDNIE_2[] = {
	0xDE,
	0x00, //de cs gamma 000
	0x00, //de_gain 10
	0x00,
	0x07, //de_maxplus 11
	0xff,
	0x07, //de_maxminus 11
	0xff,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_TDMB_MOVIE_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0c, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x00, //trans_on trans_slope 0 0000
	0x00, //trans_interval
	//end
};

static const u8 DSI_TDMB_AUTO_MDNIE_1[] = {
	//start
	0xDF,
	0x01, //linear_on ascr_skin_on 00
	0x6a, //ascr_skin_cb
	0x9a, //ascr_skin_cr
	0x25, //ascr_dist_up
	0x1a, //ascr_dist_down
	0x2a, //ascr_dist_left
	0x16, //ascr_dist_right
	0x00, //ascr_div_up 20
	0x37,
	0x5a,
	0x00, //ascr_div_down
	0x4e,
	0xc5,
	0x00, //ascr_div_right
	0x5d,
	0x17,
	0x00, //ascr_div_left
	0x30,
	0xc3,
	0xff, //ascr_skin_Rr
	0x20, //ascr_skin_Rg
	0x3e, //ascr_skin_Rb
	0xff, //ascr_skin_Yr
	0xf9, //ascr_skin_Yg
	0x00, //ascr_skin_Yb
	0xff, //ascr_skin_Mr
	0x00, //ascr_skin_Mg
	0xff, //ascr_skin_Mb
	0xff, //ascr_skin_Wr
	0xff, //ascr_skin_Wg
	0xff, //ascr_skin_Wb
	0x00, //ascr_Cr
	0xf0, //ascr_Rr
	0xff, //ascr_Cg
	0x00, //ascr_Rg
	0xf6, //ascr_Cb
	0x00, //ascr_Rb
	0xff, //ascr_Mr
	0x00, //ascr_Gr
	0x00, //ascr_Mg
	0xff, //ascr_Gg
	0xff, //ascr_Mb
	0x00, //ascr_Gb
	0xff, //ascr_Yr
	0x00, //ascr_Br
	0xf9, //ascr_Yg
	0x00, //ascr_Bg
	0x00, //ascr_Yb
	0xff, //ascr_Bb
	0xff, //ascr_Wr
	0x00, //ascr_Kr
	0xff, //ascr_Wg
	0x00, //ascr_Kg
	0xff, //ascr_Wb
	0x00, //ascr_Kb
};

static const u8 DSI_TDMB_AUTO_MDNIE_2[] = {
	0xDE,
	0x07, //de cs gamma 000
	0x00, //de_gain 10
	0x10,
	0x02, //de_maxplus 11
	0x00,
	0x02, //de_maxminus 11
	0x00,
	0x01, //cs_gain 10
	0x00,
	0x00, //curve_0
	0x10, //curve_1
	0x20, //curve_2
	0x30, //curve_3
	0x40, //curve_4
	0x50, //curve_5
	0x60, //curve_6
	0x70, //curve_7
	0x80, //curve_8
	0x90, //curve_9
	0xa0, //curve_10
	0xb0, //curve_11
	0xc0, //curve_12
	0xd0, //curve_13
	0xe0, //curve_14
	0xf0, //curve_15
	0x01, //curve_16
	0x00,
	0x00, //curve_offset
	0x00,
	0x00, //curve_low_x
	0x00, //curve_low_y
};

static const u8 DSI_TDMB_AUTO_MDNIE_3[] = {
	0xDD,
	0x01, //mdnie_en
	0x00, //mask 000
	0x0f, //ascr algo 0000
	0x00, //roi_en
	0x00, //roi_sx
	0x00, //roi_sx
	0x00, //roi_sy
	0x00, //roi_sy
	0x00, //roi_ex
	0x00, //roi_ex
	0x00, //roi_ey
	0x00, //roi_ey
	0x14, //trans_on trans_slope 0 0000
	0x01, //trans_interval
	//end
};

static const struct dsi_mdnie_tune DSI_BYPASS_MDNIE =
	DSI_MDNIE_TUNE(DSI_BYPASS_MDNIE_1, DSI_BYPASS_MDNIE_2, DSI_BYPASS_MDNIE_3);

static const struct dsi_mdnie_tune DSI_NEGATIVE_MDNIE =
	DSI_MDNIE_TUNE(DSI_NEGATIVE_MDNIE_1, DSI_NEGATIVE_MDNIE_2, DSI_NEGATIVE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GRAYSCALE_MDNIE =
	DSI_MDNIE_TUNE(DSI_GRAYSCALE_MDNIE_1, DSI_GRAYSCALE_MDNIE_2, DSI_GRAYSCALE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GRAYSCALE_NEGATIVE_MDNIE =
	DSI_MDNIE_TUNE(DSI_GRAYSCALE_NEGATIVE_MDNIE_1, DSI_GRAYSCALE_NEGATIVE_MDNIE_2, DSI_GRAYSCALE_NEGATIVE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_COLOR_BLIND_MDNIE =
	DSI_MDNIE_TUNE(DSI_COLOR_BLIND_MDNIE_1, DSI_COLOR_BLIND_MDNIE_2, DSI_COLOR_BLIND_MDNIE_3);

static const struct dsi_mdnie_tune DSI_HBM_CE_MDNIE =
	DSI_MDNIE_TUNE(DSI_HBM_CE_MDNIE_1, DSI_HBM_CE_MDNIE_2, DSI_HBM_CE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_SCREEN_CURTAIN_MDNIE =
	DSI_MDNIE_TUNE(DSI_SCREEN_CURTAIN_MDNIE_1, DSI_SCREEN_CURTAIN_MDNIE_2, DSI_SCREEN_CURTAIN_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_ENHANCER_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_ENHANCER_MDNIE_1, DSI_VIDEO_ENHANCER_MDNIE_2, DSI_VIDEO_ENHANCER_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_ENHANCER_THIRD_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_ENHANCER_THIRD_MDNIE_1, DSI_VIDEO_ENHANCER_THIRD_MDNIE_2, DSI_VIDEO_ENHANCER_THIRD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_UI_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_UI_DYNAMIC_MDNIE_1, DSI_UI_DYNAMIC_MDNIE_2, DSI_UI_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_UI_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_UI_STANDARD_MDNIE_1, DSI_UI_STANDARD_MDNIE_2, DSI_UI_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_UI_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_UI_NATURAL_MDNIE_1, DSI_UI_NATURAL_MDNIE_2, DSI_UI_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_UI_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_UI_MOVIE_MDNIE_1, DSI_UI_MOVIE_MDNIE_2, DSI_UI_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_UI_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_UI_AUTO_MDNIE_1, DSI_UI_AUTO_MDNIE_2, DSI_UI_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_OUTDOOR_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_OUTDOOR_MDNIE_1, DSI_VIDEO_OUTDOOR_MDNIE_2, DSI_VIDEO_OUTDOOR_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_DYNAMIC_MDNIE_1, DSI_VIDEO_DYNAMIC_MDNIE_2, DSI_VIDEO_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_STANDARD_MDNIE_1, DSI_VIDEO_STANDARD_MDNIE_2, DSI_VIDEO_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_NATURAL_MDNIE_1, DSI_VIDEO_NATURAL_MDNIE_2, DSI_VIDEO_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_MOVIE_MDNIE_1, DSI_VIDEO_MOVIE_MDNIE_2, DSI_VIDEO_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_AUTO_MDNIE_1, DSI_VIDEO_AUTO_MDNIE_2, DSI_VIDEO_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_WARM_OUTDOOR_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_WARM_OUTDOOR_MDNIE_1, DSI_VIDEO_WARM_OUTDOOR_MDNIE_2, DSI_VIDEO_WARM_OUTDOOR_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_WARM_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_WARM_MDNIE_1, DSI_VIDEO_WARM_MDNIE_2, DSI_VIDEO_WARM_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_COLD_OUTDOOR_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_COLD_OUTDOOR_MDNIE_1, DSI_VIDEO_COLD_OUTDOOR_MDNIE_2, DSI_VIDEO_COLD_OUTDOOR_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VIDEO_COLD_MDNIE =
	DSI_MDNIE_TUNE(DSI_VIDEO_COLD_MDNIE_1, DSI_VIDEO_COLD_MDNIE_2, DSI_VIDEO_COLD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_OUTDOOR_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_OUTDOOR_MDNIE_1, DSI_CAMERA_OUTDOOR_MDNIE_2, DSI_CAMERA_OUTDOOR_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_DYNAMIC_MDNIE_1, DSI_CAMERA_DYNAMIC_MDNIE_2, DSI_CAMERA_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_STANDARD_MDNIE_1, DSI_CAMERA_STANDARD_MDNIE_2, DSI_CAMERA_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_NATURAL_MDNIE_1, DSI_CAMERA_NATURAL_MDNIE_2, DSI_CAMERA_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_MOVIE_MDNIE_1, DSI_CAMERA_MOVIE_MDNIE_2, DSI_CAMERA_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_CAMERA_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_CAMERA_AUTO_MDNIE_1, DSI_CAMERA_AUTO_MDNIE_2, DSI_CAMERA_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GALLERY_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_GALLERY_DYNAMIC_MDNIE_1, DSI_GALLERY_DYNAMIC_MDNIE_2, DSI_GALLERY_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GALLERY_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_GALLERY_STANDARD_MDNIE_1, DSI_GALLERY_STANDARD_MDNIE_2, DSI_GALLERY_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GALLERY_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_GALLERY_NATURAL_MDNIE_1, DSI_GALLERY_NATURAL_MDNIE_2, DSI_GALLERY_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GALLERY_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_GALLERY_MOVIE_MDNIE_1, DSI_GALLERY_MOVIE_MDNIE_2, DSI_GALLERY_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GALLERY_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_GALLERY_AUTO_MDNIE_1, DSI_GALLERY_AUTO_MDNIE_2, DSI_GALLERY_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VT_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_VT_DYNAMIC_MDNIE_1, DSI_VT_DYNAMIC_MDNIE_2, DSI_VT_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VT_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_VT_STANDARD_MDNIE_1, DSI_VT_STANDARD_MDNIE_2, DSI_VT_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VT_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_VT_NATURAL_MDNIE_1, DSI_VT_NATURAL_MDNIE_2, DSI_VT_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VT_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_VT_MOVIE_MDNIE_1, DSI_VT_MOVIE_MDNIE_2, DSI_VT_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_VT_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_VT_AUTO_MDNIE_1, DSI_VT_AUTO_MDNIE_2, DSI_VT_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_BROWSER_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_BROWSER_DYNAMIC_MDNIE_1, DSI_BROWSER_DYNAMIC_MDNIE_2, DSI_BROWSER_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_BROWSER_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_BROWSER_STANDARD_MDNIE_1, DSI_BROWSER_STANDARD_MDNIE_2, DSI_BROWSER_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_BROWSER_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_BROWSER_NATURAL_MDNIE_1, DSI_BROWSER_NATURAL_MDNIE_2, DSI_BROWSER_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_BROWSER_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_BROWSER_MOVIE_MDNIE_1, DSI_BROWSER_MOVIE_MDNIE_2, DSI_BROWSER_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_BROWSER_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_BROWSER_AUTO_MDNIE_1, DSI_BROWSER_AUTO_MDNIE_2, DSI_BROWSER_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EBOOK_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_EBOOK_DYNAMIC_MDNIE_1, DSI_EBOOK_DYNAMIC_MDNIE_2, DSI_EBOOK_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EBOOK_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_EBOOK_STANDARD_MDNIE_1, DSI_EBOOK_STANDARD_MDNIE_2, DSI_EBOOK_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EBOOK_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_EBOOK_NATURAL_MDNIE_1, DSI_EBOOK_NATURAL_MDNIE_2, DSI_EBOOK_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EBOOK_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_EBOOK_MOVIE_MDNIE_1, DSI_EBOOK_MOVIE_MDNIE_2, DSI_EBOOK_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EBOOK_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_EBOOK_AUTO_MDNIE_1, DSI_EBOOK_AUTO_MDNIE_2, DSI_EBOOK_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_EMAIL_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_EMAIL_AUTO_MDNIE_1, DSI_EMAIL_AUTO_MDNIE_2, DSI_EMAIL_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GAME_LOW_MDNIE =
	DSI_MDNIE_TUNE(DSI_GAME_LOW_MDNIE_1, DSI_GAME_LOW_MDNIE_2, DSI_GAME_LOW_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GAME_MID_MDNIE =
	DSI_MDNIE_TUNE(DSI_GAME_MID_MDNIE_1, DSI_GAME_MID_MDNIE_2, DSI_GAME_MID_MDNIE_3);

static const struct dsi_mdnie_tune DSI_GAME_HIGH_MDNIE =
	DSI_MDNIE_TUNE(DSI_GAME_HIGH_MDNIE_1, DSI_GAME_HIGH_MDNIE_2, DSI_GAME_HIGH_MDNIE_3);

static const struct dsi_mdnie_tune DSI_TDMB_DYNAMIC_MDNIE =
	DSI_MDNIE_TUNE(DSI_TDMB_DYNAMIC_MDNIE_1, DSI_TDMB_DYNAMIC_MDNIE_2, DSI_TDMB_DYNAMIC_MDNIE_3);

static const struct dsi_mdnie_tune DSI_TDMB_STANDARD_MDNIE =
	DSI_MDNIE_TUNE(DSI_TDMB_STANDARD_MDNIE_1, DSI_TDMB_STANDARD_MDNIE_2, DSI_TDMB_STANDARD_MDNIE_3);

static const struct dsi_mdnie_tune DSI_TDMB_NATURAL_MDNIE =
	DSI_MDNIE_TUNE(DSI_TDMB_NATURAL_MDNIE_1, DSI_TDMB_NATURAL_MDNIE_2, DSI_TDMB_NATURAL_MDNIE_3);

static const struct dsi_mdnie_tune DSI_TDMB_MOVIE_MDNIE =
	DSI_MDNIE_TUNE(DSI_TDMB_MOVIE_MDNIE_1, DSI_TDMB_MOVIE_MDNIE_2, DSI_TDMB_MOVIE_MDNIE_3);

static const struct dsi_mdnie_tune DSI_TDMB_AUTO_MDNIE =
	DSI_MDNIE_TUNE(DSI_TDMB_AUTO_MDNIE_1, DSI_TDMB_AUTO_MDNIE_2, DSI_TDMB_AUTO_MDNIE_3);

static const struct dsi_mdnie_tune *const
s6e3fa5_mdnie_tune[MDNIE_APP_MAX][MDNIE_MODE_MAX][MDNIE_OUTDOOR_MAX] = {
	[MDNIE_APP_UI] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_UI_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_UI_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_UI_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_UI_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_UI_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_VIDEO] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VIDEO_DYNAMIC_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VIDEO_STANDARD_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VIDEO_NATURAL_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VIDEO_MOVIE_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VIDEO_AUTO_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE, &DSI_VIDEO_OUTDOOR_MDNIE },
	},
	[MDNIE_APP_VIDEO_WARM] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VIDEO_WARM_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VIDEO_WARM_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VIDEO_WARM_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VIDEO_WARM_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VIDEO_WARM_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE, &DSI_VIDEO_WARM_OUTDOOR_MDNIE },
	},
	[MDNIE_APP_VIDEO_COLD] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VIDEO_COLD_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VIDEO_COLD_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VIDEO_COLD_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VIDEO_COLD_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VIDEO_COLD_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE, &DSI_VIDEO_COLD_OUTDOOR_MDNIE },
	},
	[MDNIE_APP_CAMERA] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_CAMERA_DYNAMIC_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_CAMERA_STANDARD_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_CAMERA_NATURAL_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_CAMERA_MOVIE_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_CAMERA_AUTO_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE, &DSI_CAMERA_OUTDOOR_MDNIE },
	},
	[MDNIE_APP_GALLERY] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_GALLERY_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_GALLERY_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_GALLERY_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_GALLERY_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_GALLERY_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_VT] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VT_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VT_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VT_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VT_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VT_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_BROWSER] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_BROWSER_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_BROWSER_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_BROWSER_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_BROWSER_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_BROWSER_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_EBOOK] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_EBOOK_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_EBOOK_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_EBOOK_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_EBOOK_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_EBOOK_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_EMAIL] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_EMAIL_AUTO_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_EMAIL_AUTO_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_EMAIL_AUTO_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_EMAIL_AUTO_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_EMAIL_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
	[MDNIE_APP_GAME_LOW] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_GAME_LOW_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_GAME_LOW_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_GAME_LOW_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_GAME_LOW_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_GAME_LOW_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_GAME_LOW_MDNIE },
	},
	[MDNIE_APP_GAME_MID] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_GAME_MID_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_GAME_MID_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_GAME_MID_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_GAME_MID_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_GAME_MID_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_GAME_MID_MDNIE },
	},
	[MDNIE_APP_GAME_HIGH] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_GAME_HIGH_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_GAME_HIGH_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_GAME_HIGH_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_GAME_HIGH_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_GAME_HIGH_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_GAME_HIGH_MDNIE },
	},
	[MDNIE_APP_VIDEO_ENHANCER] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VIDEO_ENHANCER_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VIDEO_ENHANCER_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VIDEO_ENHANCER_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VIDEO_ENHANCER_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VIDEO_ENHANCER_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_VIDEO_ENHANCER_MDNIE },
	},
	[MDNIE_APP_VIDEO_ENHANCER_THIRD] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_VIDEO_ENHANCER_THIRD_MDNIE },
	},
	[MDNIE_APP_TDMB] = {
		[MDNIE_MODE_DYNAMIC] = { &DSI_TDMB_DYNAMIC_MDNIE },
		[MDNIE_MODE_STANDARD] = { &DSI_TDMB_STANDARD_MDNIE },
		[MDNIE_MODE_NATURAL] = { &DSI_TDMB_NATURAL_MDNIE },
		[MDNIE_MODE_MOVIE] = { &DSI_TDMB_MOVIE_MDNIE },
		[MDNIE_MODE_AUTO] = { &DSI_TDMB_AUTO_MDNIE },
		[MDNIE_MODE_READING] = { &DSI_EBOOK_AUTO_MDNIE },
	},
};

#endif /* _DSI_PANEL_S6E3FA5_MDNIE_H_ */
