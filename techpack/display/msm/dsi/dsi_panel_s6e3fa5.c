// SPDX-License-Identifier: GPL-2.0-only
/*
 * Samsung S6E3FA5 (AMS420QW01) brightness control.
 *
 * Brightness is set through the AMOLED driving parameters: AID (emission
 * duty), ELVSS, VINT and a gamma table generated for each luminance step
 * from the panel's factory calibration ("smart dimming").
 *
 * Based on the Samsung smart dimming driver:
 * Copyright (C) 2017, Samsung Electronics. All rights reserved.
 */

#include <linux/kernel.h>
#include <linux/math64.h>
#include <linux/slab.h>
#include <video/mipi_display.h>

#include "dsi_mdnie.h"
#include "dsi_panel.h"
#include "dsi_panel_s6e3fa5.h"
#include "dsi_panel_s6e3fa5_mdnie.h"

#define MCS_GLOBAL_PARAM	0xb0
#define MCS_AID			0xb1
#define MCS_HBM_MTP		0xb3
#define MCS_ACL_OPR		0xb4
#define MCS_ELVSS		0xb5
#define MCS_MTP			0xc8
#define MCS_LPM_CTRL		0xbb
#define MCS_GAMMA		0xca
#define MCS_LEVEL1_KEY		0xf0
#define MCS_VINT		0xf4
#define MCS_UPDATE		0xf7
#define MCS_LEVEL2_KEY		0xfc
#define MCS_LTPS_EQ		0xfd

#define S6E3FA5_NUM_STEPS	74
#define S6E3FA5_NUM_HBM_STEPS	8
#define S6E3FA5_GAMMA_LEN	35
#define S6E3FA5_HBM_MTP_LEN	33

/* Levels 0-255 are the normal range, 269-365 high brightness mode */
#define S6E3FA5_MAX_LEVEL	255
#define S6E3FA5_HBM_MIN_LEVEL	269
#define S6E3FA5_HBM_MAX_LEVEL	365

/* Panel temperature for ELVSS compensation, in degrees Celsius */
#define S6E3FA5_TSET		20

/* The controller reads back at most 10 bytes in one packet */
#define S6E3FA5_READ_CHUNK	10

/* Smart dimming works in fixed point with 22 fractional bits */
#define SD_SHIFT		22
#define SD_VREG1		28101837	/* 6.7 V */
#define SD_CENTER		0x80
#define SD_CENTER_V255		0x100

/* Gamma tap points */
enum {
	TP_VT,
	TP_V1,
	TP_V7,
	TP_V11,
	TP_V23,
	TP_V35,
	TP_V51,
	TP_V87,
	TP_V151,
	TP_V203,
	TP_V255,
	NUM_TP,
};

/* Factory calibration of one panel */
struct s6e3fa5_cal {
	bool valid;
	u8 elvss_otp[2];
	u8 gamma[S6E3FA5_NUM_STEPS][S6E3FA5_GAMMA_LEN];
	u8 hbm_gamma[S6E3FA5_NUM_HBM_STEPS][S6E3FA5_GAMMA_LEN];
	/* mDNIe white point tune, 0 if the color coordinates are unknown */
	int white_tune;
};

struct s6e3fa5_bl {
	u32 level;
	/* Dozing: in the low power (HLPM) mode, or blanked on the inner panel */
	bool lpm;
	bool blanked;
	/* Indexed by dsi_panel.sel on devices with two panels */
	struct s6e3fa5_cal cal[2];
};

/* Smart dimming state derived from the panel calibration */
struct s6e3fa5_sd {
	int mtp[NUM_TP][3];
	int vout[NUM_TP][3];
	int gray[256][3];
};

struct s6e3fa5_cmd {
	const u8 *data;
	size_t len;
};

#define S6E3FA5_CMD(buf) { buf, sizeof(buf) }

static const struct s6e3fa5_step {
	u16 cd;
	u16 base_cd;		/* smart dimming reference luminance */
	u8 max_level;
	u8 elvss[2];		/* B5h 2nd and 3rd parameters */
	u8 vint;		/* F4h 2nd parameter */
} s6e3fa5_steps[S6E3FA5_NUM_STEPS] = {
	{   2, 112,   0, { 0xcc, 0x0f }, 0x10 },
	{   3, 112,   6, { 0xcc, 0x0f }, 0x10 },
	{   4, 112,  12, { 0xcc, 0x0f }, 0x10 },
	{   5, 112,  18, { 0xcc, 0x0f }, 0x10 },
	{   6, 112,  23, { 0xcc, 0x10 }, 0x11 },
	{   7, 112,  28, { 0xcc, 0x11 }, 0x12 },
	{   8, 112,  31, { 0xcc, 0x12 }, 0x13 },
	{   9, 112,  34, { 0xcc, 0x13 }, 0x14 },
	{  10, 112,  37, { 0xcc, 0x14 }, 0x15 },
	{  11, 112,  40, { 0xcc, 0x15 }, 0x16 },
	{  12, 112,  43, { 0xcc, 0x15 }, 0x17 },
	{  13, 112,  46, { 0xcc, 0x15 }, 0x18 },
	{  14, 112,  48, { 0xcc, 0x15 }, 0x19 },
	{  15, 112,  50, { 0xcc, 0x15 }, 0x1a },
	{  16, 112,  52, { 0xcc, 0x15 }, 0x1b },
	{  17, 112,  54, { 0xcc, 0x15 }, 0x1c },
	{  19, 112,  56, { 0xcc, 0x15 }, 0x1d },
	{  20, 112,  57, { 0xcc, 0x15 }, 0x1e },
	{  21, 112,  59, { 0xcc, 0x15 }, 0x1e },
	{  22, 112,  61, { 0xcc, 0x15 }, 0x1e },
	{  24, 112,  63, { 0xcc, 0x15 }, 0x1e },
	{  25, 112,  65, { 0xcc, 0x15 }, 0x1e },
	{  27, 112,  67, { 0xcc, 0x15 }, 0x1e },
	{  29, 112,  69, { 0xcc, 0x15 }, 0x1e },
	{  30, 112,  70, { 0xcc, 0x15 }, 0x1e },
	{  32, 112,  72, { 0xcc, 0x15 }, 0x1e },
	{  34, 112,  74, { 0xcc, 0x15 }, 0x1e },
	{  37, 112,  76, { 0xcc, 0x15 }, 0x1e },
	{  39, 112,  78, { 0xcc, 0x15 }, 0x1e },
	{  41, 112,  80, { 0xdc, 0x15 }, 0x1e },
	{  44, 112,  82, { 0xdc, 0x15 }, 0x1e },
	{  47, 112,  84, { 0xdc, 0x15 }, 0x1e },
	{  50, 112,  86, { 0xdc, 0x15 }, 0x1e },
	{  53, 112,  88, { 0xdc, 0x15 }, 0x1e },
	{  56, 112,  90, { 0xdc, 0x15 }, 0x1e },
	{  60, 112,  92, { 0xdc, 0x15 }, 0x1e },
	{  64, 112,  94, { 0xdc, 0x15 }, 0x1e },
	{  68, 118,  96, { 0xdc, 0x15 }, 0x1e },
	{  72, 123,  98, { 0xdc, 0x15 }, 0x1e },
	{  77, 131, 100, { 0xdc, 0x15 }, 0x1e },
	{  82, 140, 102, { 0xdc, 0x15 }, 0x1e },
	{  87, 149, 104, { 0xdc, 0x15 }, 0x1e },
	{  93, 157, 106, { 0xdc, 0x14 }, 0x1e },
	{  98, 166, 108, { 0xdc, 0x14 }, 0x1e },
	{ 105, 174, 110, { 0xdc, 0x14 }, 0x1e },
	{ 111, 183, 112, { 0xdc, 0x13 }, 0x1e },
	{ 119, 195, 114, { 0xdc, 0x13 }, 0x1e },
	{ 126, 207, 116, { 0xdc, 0x13 }, 0x1e },
	{ 134, 217, 118, { 0xdc, 0x12 }, 0x1e },
	{ 143, 230, 120, { 0xdc, 0x12 }, 0x1e },
	{ 152, 243, 122, { 0xdc, 0x11 }, 0x1e },
	{ 162, 257, 124, { 0xdc, 0x11 }, 0x1e },
	{ 172, 274, 126, { 0xdc, 0x11 }, 0x1e },
	{ 183, 289, 128, { 0xdc, 0x10 }, 0x1e },
	{ 195, 289, 135, { 0xdc, 0x10 }, 0x1e },
	{ 207, 289, 142, { 0xdc, 0x10 }, 0x1e },
	{ 220, 289, 149, { 0xdc, 0x10 }, 0x1e },
	{ 234, 289, 157, { 0xdc, 0x10 }, 0x1e },
	{ 249, 292, 165, { 0xdc, 0x10 }, 0x1e },
	{ 265, 310, 174, { 0xdc, 0x10 }, 0x1e },
	{ 282, 325, 183, { 0xdc, 0x0f }, 0x1e },
	{ 300, 344, 193, { 0xdc, 0x0e }, 0x1e },
	{ 316, 361, 201, { 0xdc, 0x0d }, 0x1e },
	{ 333, 378, 210, { 0xdc, 0x0d }, 0x1e },
	{ 350, 399, 219, { 0xdc, 0x0c }, 0x1e },
	{ 357, 406, 223, { 0xdc, 0x0c }, 0x1e },
	{ 365, 409, 227, { 0xdc, 0x0b }, 0x1e },
	{ 372, 409, 230, { 0xdc, 0x0b }, 0x1e },
	{ 380, 409, 234, { 0xdc, 0x0b }, 0x1e },
	{ 387, 409, 238, { 0xdc, 0x0b }, 0x1e },
	{ 395, 409, 242, { 0xdc, 0x0b }, 0x1e },
	{ 403, 413, 246, { 0xdc, 0x0b }, 0x1e },
	{ 412, 416, 250, { 0xdc, 0x0a }, 0x1e },
	{ 420, 420, 255, { 0xdc, 0x0a }, 0x1e },
};

static const struct s6e3fa5_hbm_step {
	u16 cd;
	u16 max_level;
	u8 elvss;		/* B5h 3rd parameter */
} s6e3fa5_hbm_steps[S6E3FA5_NUM_HBM_STEPS] = {
	{ 443, 281, 0x12 },
	{ 465, 295, 0x11 },
	{ 488, 309, 0x0f },
	{ 510, 323, 0x0e },
	{ 533, 336, 0x0c },
	{ 555, 350, 0x0b },
	{ 578, 364, 0x0b },
	{ 600, 365, 0x0a },
};

/* B1h parameters for each brightness level */
static const u16 s6e3fa5_aid[S6E3FA5_MAX_LEVEL + 1] = {
	0x8764, 0x8762, 0x8760, 0x875e, 0x8756, 0x8754, 0x8752, 0x8750,
	0x874e, 0x873d, 0x873b, 0x8739, 0x8737, 0x8735, 0x8733, 0x872b,
	0x8729, 0x8727, 0x8725, 0x8723, 0x8721, 0x8710, 0x870e, 0x870c,
	0x870a, 0x8708, 0x86fb, 0x86f9, 0x86f7, 0x86f1, 0x86eb, 0x86e5,
	0x86df, 0x86d9, 0x86d3, 0x86cd, 0x86c7, 0x86c1, 0x86b7, 0x86ae,
	0x86a4, 0x869e, 0x8698, 0x8692, 0x868d, 0x8687, 0x8682, 0x867a,
	0x8672, 0x866a, 0x8662, 0x865a, 0x8653, 0x864b, 0x8643, 0x8630,
	0x861d, 0x860c, 0x8606, 0x8600, 0x85f6, 0x85ec, 0x85d8, 0x85c4,
	0x85b8, 0x85ac, 0x859c, 0x858c, 0x8573, 0x855a, 0x8550, 0x853a,
	0x8523, 0x8513, 0x8504, 0x84e9, 0x84ce, 0x84b2, 0x8496, 0x848a,
	0x847e, 0x845a, 0x8436, 0x841e, 0x8406, 0x83e9, 0x83cd, 0x83b0,
	0x8393, 0x8374, 0x8355, 0x832c, 0x8303, 0x82dd, 0x82b6, 0x82c7,
	0x82a2, 0x82c5, 0x82a2, 0x82cb, 0x82a2, 0x82c8, 0x82a2, 0x82c6,
	0x82a2, 0x82cb, 0x82a2, 0x82c2, 0x82a2, 0x82cc, 0x82a2, 0x82c4,
	0x82a2, 0x82cc, 0x82a2, 0x82c5, 0x82a2, 0x82c8, 0x82a2, 0x82ca,
	0x82a2, 0x82c7, 0x82a2, 0x82c9, 0x82a2, 0x82c7, 0x82a2, 0x82c5,
	0x829f, 0x8292, 0x8285, 0x8278, 0x826b, 0x825e, 0x8251, 0x8244,
	0x8237, 0x822a, 0x821c, 0x820f, 0x8202, 0x81f4, 0x81e7, 0x81d9,
	0x81cb, 0x81bd, 0x81b0, 0x81a2, 0x8194, 0x8186, 0x817a, 0x816d,
	0x8161, 0x8155, 0x8148, 0x813c, 0x812f, 0x8123, 0x8123, 0x8115,
	0x8108, 0x80fb, 0x80ee, 0x80e1, 0x80d4, 0x80c7, 0x8124, 0x8119,
	0x810d, 0x8101, 0x80f6, 0x80ea, 0x80de, 0x80d3, 0x80c7, 0x8124,
	0x8118, 0x810d, 0x8101, 0x80f6, 0x80ea, 0x80de, 0x80d3, 0x80c7,
	0x8125, 0x811a, 0x8110, 0x8106, 0x80fb, 0x80f1, 0x80e6, 0x80dc,
	0x80d1, 0x80c7, 0x8114, 0x8109, 0x80fe, 0x80f3, 0x80e8, 0x80dd,
	0x80d2, 0x80c7, 0x8116, 0x810c, 0x8102, 0x80f8, 0x80ee, 0x80e5,
	0x80db, 0x80d1, 0x80c7, 0x8112, 0x8109, 0x80ff, 0x80f6, 0x80ec,
	0x80e3, 0x80da, 0x80d0, 0x80c7, 0x80e1, 0x80d8, 0x80d0, 0x80c7,
	0x80e3, 0x80d9, 0x80d0, 0x80c6, 0x80bb, 0x80af, 0x80a4, 0x809f,
	0x8099, 0x8094, 0x808e, 0x8084, 0x807a, 0x806f, 0x8065, 0x805c,
	0x8052, 0x8048, 0x803f, 0x802d, 0x8023, 0x801a, 0x8010, 0x802f,
	0x8025, 0x801a, 0x8010, 0x802b, 0x8022, 0x8019, 0x8010, 0x8010,
};

/* Gray offsets of V255 to V7 */
static const s8 s6e3fa5_gradation[S6E3FA5_NUM_STEPS - 1][9] = {
	{  0,  9, 13, 18, 21, 25, 28, 23, 23 },	/*   2 cd */
	{  0,  7, 10, 14, 17, 19, 21, 23, 23 },	/*   3 cd */
	{  0,  6,  7, 11, 14, 16, 19, 23, 23 },	/*   4 cd */
	{  0,  6,  7, 10, 13, 15, 19, 23, 23 },	/*   5 cd */
	{  0,  6,  6, 10, 13, 15, 19, 23, 23 },	/*   6 cd */
	{  0,  6,  6, 10, 13, 15, 19, 23, 23 },	/*   7 cd */
	{  0,  6,  6, 10, 13, 15, 19, 23, 23 },	/*   8 cd */
	{  0,  5,  6, 10, 13, 15, 19, 23, 23 },	/*   9 cd */
	{  0,  5,  6, 10, 13, 15, 19, 23, 23 },	/*  10 cd */
	{  0,  5,  6, 10, 13, 15, 19, 23, 23 },	/*  11 cd */
	{  0,  4,  5,  9, 12, 14, 18, 22, 22 },	/*  12 cd */
	{  0,  4,  5,  9, 11, 14, 17, 21, 22 },	/*  13 cd */
	{  0,  4,  5,  8, 11, 13, 17, 21, 22 },	/*  14 cd */
	{  0,  4,  5,  7, 11, 13, 16, 20, 21 },	/*  15 cd */
	{  0,  4,  4,  7, 10, 12, 16, 20, 20 },	/*  16 cd */
	{  0,  4,  4,  7,  9, 12, 15, 19, 20 },	/*  17 cd */
	{  0,  4,  4,  6,  9, 11, 14, 18, 19 },	/*  19 cd */
	{  0,  4,  4,  6,  9, 11, 14, 18, 19 },	/*  20 cd */
	{  0,  4,  4,  5,  8, 10, 13, 17, 18 },	/*  21 cd */
	{  0,  4,  4,  4,  8, 10, 13, 17, 18 },	/*  22 cd */
	{  0,  3,  4,  4,  7,  9, 12, 16, 17 },	/*  24 cd */
	{  0,  3,  4,  4,  7,  9, 11, 16, 16 },	/*  25 cd */
	{  0,  3,  4,  3,  6,  8, 10, 15, 16 },	/*  27 cd */
	{  0,  3,  4,  3,  6,  7, 10, 14, 15 },	/*  29 cd */
	{  0,  3,  4,  3,  5,  7,  9, 14, 15 },	/*  30 cd */
	{  0,  3,  4,  3,  5,  7,  9, 13, 14 },	/*  32 cd */
	{  0,  3,  4,  3,  5,  6,  8, 13, 14 },	/*  34 cd */
	{  0,  3,  4,  3,  5,  5,  8, 12, 13 },	/*  37 cd */
	{  0,  3,  4,  3,  4,  4,  7, 11, 12 },	/*  39 cd */
	{  0,  3,  4,  3,  4,  4,  7, 11, 12 },	/*  41 cd */
	{  0,  3,  4,  3,  4,  4,  6, 10, 11 },	/*  44 cd */
	{  0,  3,  4,  3,  3,  4,  6,  9, 11 },	/*  47 cd */
	{  0,  3,  4,  3,  3,  3,  5,  9, 10 },	/*  50 cd */
	{  0,  3,  4,  3,  3,  3,  5,  8,  9 },	/*  53 cd */
	{  0,  3,  4,  3,  3,  3,  4,  8,  9 },	/*  56 cd */
	{  0,  3,  4,  3,  3,  3,  4,  7,  8 },	/*  60 cd */
	{  0,  3,  4,  3,  3,  3,  4,  7,  8 },	/*  64 cd */
	{  0,  3,  4,  3,  3,  3,  4,  6,  8 },	/*  68 cd */
	{  0,  3,  4,  3,  3,  3,  4,  6,  8 },	/*  72 cd */
	{  0,  3,  4,  3,  3,  3,  3,  6,  8 },	/*  77 cd */
	{  0,  3,  4,  2,  3,  3,  3,  6,  7 },	/*  82 cd */
	{  0,  2,  4,  2,  2,  3,  3,  6,  7 },	/*  87 cd */
	{  0,  2,  4,  2,  2,  2,  3,  5,  7 },	/*  93 cd */
	{  0,  2,  4,  2,  2,  2,  3,  5,  7 },	/*  98 cd */
	{  0,  2,  4,  2,  2,  1,  3,  5,  7 },	/* 105 cd */
	{  0,  2,  3,  1,  1,  1,  2,  5,  7 },	/* 111 cd */
	{  0,  2,  3,  1,  1,  1,  2,  5,  7 },	/* 119 cd */
	{  0,  2,  3,  1,  1,  1,  2,  4,  6 },	/* 126 cd */
	{  0,  2,  3,  1,  1,  1,  2,  4,  5 },	/* 134 cd */
	{  0,  2,  3,  1,  1,  1,  2,  4,  5 },	/* 143 cd */
	{  0,  2,  3,  1,  1,  1,  2,  4,  5 },	/* 152 cd */
	{  0,  2,  3,  1,  1,  1,  2,  4,  5 },	/* 162 cd */
	{  0,  1,  3,  1,  1,  1,  2,  3,  5 },	/* 172 cd */
	{  0,  1,  3,  1,  1,  1,  2,  3,  5 },	/* 183 cd */
	{  0,  1,  3,  1,  1,  1,  2,  3,  5 },	/* 195 cd */
	{  0,  1,  2,  1,  1,  1,  2,  2,  4 },	/* 207 cd */
	{  0,  0,  2,  0,  1,  1,  1,  2,  4 },	/* 220 cd */
	{  0,  0,  2,  0,  1,  1,  1,  2,  3 },	/* 234 cd */
	{  0,  0,  1,  0,  1,  1,  0,  2,  3 },	/* 249 cd */
	{  0,  0,  1,  0,  0,  0,  0,  1,  2 },	/* 265 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 282 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 300 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 316 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 333 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 350 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  2 },	/* 357 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  1 },	/* 365 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  1 },	/* 372 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  1 },	/* 380 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  1 },	/* 387 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  1 },	/* 395 cd */
	{  0,  0,  0,  0,  0,  0,  0,  0,  0 },	/* 403 cd */
	{  0,  0,  1,  0,  0,  0,  0,  0,  0 },	/* 412 cd */
};

/* Color offsets of V255 and V203 to V7, red, green and blue */
static const s8 s6e3fa5_rgb_offset[S6E3FA5_NUM_STEPS - 1][27] = {
	{ -10, 0, -7, -3, 0, -2, -6, 0, -4, -13, 0, -6, -21, 0, -6,
	  -16, 0, -5, -20, 0, -8, -16, 0, -9, -7, 0, -2 },
	{ -6, 0, -5, -3, 0, -3, -4, 0, -3, -11, 0, -3, -17, 0, -7,
	  -19, 0, -7, -16, 0, -8, -16, 0, -9, -7, 0, -2 },
	{ -5, 0, -4, -2, 0, -3, -5, 0, -3, -10, 0, -5, -17, 0, -10,
	  -22, 0, -4, -14, 0, -4, -16, 0, -9, -9, 0, -6 },
	{ -4, 0, -4, -2, 0, -2, -4, 0, -2, -9, 0, -5, -15, 0, -7,
	  -18, 0, -1, -14, 0, -4, -16, 0, -9, -9, 0, -6 },
	{ -3, 0, -3, -2, 0, -2, -4, 0, -3, -7, 0, -4, -15, 0, -8,
	  -13, 0, -4, -14, 0, -4, -16, 0, -15, -12, 0, -5 },
	{ -3, 0, -3, -2, 0, -2, -3, 0, -2, -7, 0, -5, -13, 0, -9,
	  -13, 0, -6, -14, 0, -6, -16, 0, -15, -12, 0, -6 },
	{ -2, 0, -3, -2, 0, -1, -3, 0, -2, -7, 0, -5, -11, 0, -10,
	  -12, 0, -6, -13, 0, -7, -16, 0, -15, -12, 0, -6 },
	{ -1, 0, -2, -3, 0, -1, -3, 0, -3, -5, 0, -4, -10, 0, -11,
	  -12, 0, -6, -11, 0, -8, -16, 0, -15, -12, 0, -6 },
	{ -1, 0, -2, -2, 0, -1, -2, 0, -2, -6, 0, -5, -9, 0, -10,
	  -12, 0, -8, -10, 0, -8, -16, 0, -17, -12, 0, -6 },
	{ 0, 0, -1, -3, 0, -2, -2, 0, -2, -5, 0, -4, -9, 0, -10,
	  -10, 0, -10, -12, 0, -9, -16, 0, -17, -11, 0, -6 },
	{ 0, 0, -1, -2, 0, -1, -2, 0, -2, -4, 0, -5, -9, 0, -10,
	  -8, 0, -10, -12, 0, -10, -16, 0, -17, -10, 0, -6 },
	{ 0, 0, -1, -2, 0, -1, -2, 0, -2, -4, 0, -4, -9, 0, -10,
	  -6, 0, -9, -11, 0, -9, -16, 0, -19, -10, 0, -6 },
	{ 0, 0, -1, -1, 0, -1, -2, 0, -1, -5, 0, -4, -8, 0, -10,
	  -9, 0, -11, -11, 0, -12, -16, 0, -17, -9, 0, -6 },
	{ 0, 0, -1, -1, 0, -1, -2, 0, -1, -4, 0, -4, -7, 0, -9,
	  -8, 0, -10, -10, 0, -12, -16, 0, -19, -9, 0, -6 },
	{ 1, 0, 0, -1, 0, -1, -2, 0, -2, -4, 0, -4, -7, 0, -8,
	  -8, 0, -10, -10, 0, -13, -15, 0, -17, -8, 0, -6 },
	{ 1, 0, 0, -1, 0, -1, -2, 0, -1, -4, 0, -4, -7, 0, -9,
	  -6, 0, -10, -9, 0, -12, -15, 0, -17, -8, 0, -6 },
	{ 1, 0, 0, -1, 0, -1, -1, 0, -1, -5, 0, -3, -5, 0, -8,
	  -7, 0, -9, -8, 0, -11, -15, 0, -23, -8, 0, -6 },
	{ 1, 0, 0, -1, 0, 0, -1, 0, -1, -4, 0, -3, -5, 0, -8,
	  -6, 0, -10, -8, 0, -11, -15, 0, -20, -8, 0, -6 },
	{ 1, 0, 0, -1, 0, 0, -1, 0, -1, -4, 0, -4, -6, 0, -8,
	  -7, 0, -9, -7, 0, -11, -15, 0, -22, -8, 0, -7 },
	{ 1, 0, 0, -1, 0, 0, -1, 0, -1, -4, 0, -4, -6, 0, -7,
	  -3, 0, -9, -10, 0, -11, -14, 0, -20, -8, 0, -7 },
	{ 2, 0, 1, -2, 0, -1, -1, 0, -1, -3, 0, -3, -4, 0, -6,
	  -4, 0, -10, -10, 0, -9, -11, 0, -20, -8, 0, -8 },
	{ 2, 0, 1, -2, 0, -1, -1, 0, -1, -3, 0, -2, -5, 0, -7,
	  -2, 0, -8, -10, 0, -13, -11, 0, -16, -10, 0, -13 },
	{ 2, 0, 1, -2, 0, 0, -1, 0, -2, -2, 0, -2, -5, 0, -6,
	  -4, 0, -8, -8, 0, -13, -11, 0, -15, -6, 0, -8 },
	{ 2, 0, 1, -2, 0, 0, -1, 0, -2, -2, 0, -2, -4, 0, -5,
	  -4, 0, -8, -8, 0, -10, -12, 0, -20, -6, 0, -7 },
	{ 2, 0, 1, -2, 0, 0, -1, 0, -2, -2, 0, -2, -4, 0, -6,
	  -4, 0, -7, -10, 0, -14, -12, 0, -18, -6, 0, -7 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -2, 0, -2, -4, 0, -5,
	  -2, 0, -6, -8, 0, -12, -15, 0, -24, -6, 0, -7 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -2, 0, -2, -5, 0, -5,
	  -2, 0, -6, -9, 0, -12, -9, 0, -15, -6, 0, -9 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -2, 0, -1, -4, 0, -5,
	  -3, 0, -7, -7, 0, -8, -11, 0, -20, -8, 0, -11 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -2, 0, -1, -2, 0, -4,
	  -4, 0, -6, -8, 0, -10, -11, 0, -23, -8, 0, -10 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -2, 0, -1, -2, 0, -4,
	  -2, 0, -6, -8, 0, -8, -11, 0, -21, -7, 0, -11 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -1, 0, 0, -2, 0, -4,
	  -1, 0, -5, -8, 0, -10, -9, 0, -22, -7, 0, -10 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -1, 0, 0, -1, 0, -3,
	  -1, 0, -5, -8, 0, -8, -11, 0, -26, -4, 0, -4 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, -1, -1, 0, 0, -1, 0, -3,
	  0, 0, -4, -7, 0, -8, -10, 0, -17, -8, 0, -13 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, 0, 0, 0, 0, -1, 0, -3,
	  0, 0, -4, -6, 0, -6, -9, 0, -24, -8, 0, -10 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, -2,
	  0, 0, -4, -7, 0, -8, -9, 0, -19, -7, 0, -12 },
	{ 2, 0, 1, -1, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, -2,
	  1, 0, -3, -7, 0, -6, -10, 0, -24, -7, 0, -11 },
	{ 2, 0, 1, -1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 0, -1,
	  1, 0, -3, -7, 0, -5, -10, 0, -20, -5, 0, -12 },
	{ 3, 0, 1, -1, 0, 0, -1, 0, -1, 0, 0, 1, 0, 0, -2,
	  1, 0, -3, -6, 0, -4, -10, 0, -22, -5, 0, -11 },
	{ 3, 0, 2, -1, 0, 0, 0, 0, -1, -1, 0, 1, 1, 0, -1,
	  1, 0, -3, -5, 0, -4, -11, 0, -22, -5, 0, -11 },
	{ 2, 0, 1, -1, 0, 1, 0, 0, -1, 0, 0, 0, 0, 0, -2,
	  1, 0, -2, -4, 0, -4, -11, 0, -21, -5, 0, -11 },
	{ 1, 0, 1, 0, 0, 0, 0, 0, 0, -1, 0, 0, -1, 0, -1,
	  2, 0, -4, -4, 0, -3, -11, 0, -22, -5, 0, -12 },
	{ 2, 0, 1, -1, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1,
	  2, 0, -2, -4, 0, -3, -8, 0, -19, -5, 0, -12 },
	{ 2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0,
	  0, 0, -1, -3, 0, -2, -7, 0, -16, -4, 0, -10 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1,
	  1, 0, -1, -3, 0, -2, -7, 0, -16, -4, 0, -10 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	  2, 0, -2, -5, 0, -2, -7, 0, -16, -3, 0, -9 },
	{ 2, 0, 1, 0, 0, -1, 1, 0, 0, -1, 0, 1, 0, 0, -1,
	  2, 0, -2, -7, 0, -2, -5, 0, -13, -3, 0, -6 },
	{ 2, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1, -1, 0, -1,
	  2, 0, -1, -5, 0, -3, -10, 0, -15, -4, 0, -9 },
	{ 3, 0, 1, 0, 0, -1, 0, 0, 1, 0, 0, 1, -1, 0, -1,
	  2, 0, -2, -3, 0, -3, -10, 0, -13, -9, 0, -20 },
	{ 2, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1, 0, 0, -1,
	  2, 0, -1, -3, 0, -3, -10, 0, -13, -8, 0, -18 },
	{ 2, 0, 0, 2, 0, 1, -1, 0, 0, -1, 0, 0, 0, 0, -1,
	  2, 0, -1, -2, 0, -2, -9, 0, -12, -8, 0, -17 },
	{ 2, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1, -1, 0, -1,
	  2, 0, -1, -2, 0, -3, -9, 0, -12, -8, 0, -16 },
	{ 1, 0, -1, 0, 0, 1, -1, 0, -1, 0, 0, 1, -1, 0, -1,
	  1, 0, -1, -2, 0, -2, -9, 0, -12, -7, 0, -16 },
	{ 2, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 1, -1, 0, -1,
	  1, 0, -2, -2, 0, -1, -9, 0, -12, -7, 0, -16 },
	{ 1, 0, -1, 0, 0, 1, -1, 0, -1, 0, 0, 0, -1, 0, 0,
	  1, 0, -1, -1, 0, -1, -9, 0, -11, -7, 0, -14 },
	{ 1, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 1, 0, 0, 0,
	  0, 0, -2, 0, 0, -1, -8, 0, -8, -7, 0, -11 },
	{ 1, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 1, 0, 0, 0,
	  0, 0, -1, 0, 0, -1, -8, 0, -9, -7, 0, -13 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, -1, 0, 1,
	  0, 0, -1, 0, 0, -1, -8, 0, -7, -6, 0, -11 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, -1, 0, 1,
	  1, 0, 0, 0, 0, -1, -8, 0, -7, -8, 0, -16 },
	{ 2, 0, 0, -1, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0, -1,
	  1, 0, 0, 0, 0, 0, -8, 0, -6, -8, 0, -15 },
	{ 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1,
	  1, 0, 0, -1, 0, -1, -8, 0, -7, -6, 0, -10 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 1,
	  0, 0, 0, -1, 0, -1, -7, 0, -5, -5, 0, -8 },
	{ 1, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0,
	  1, 0, 1, -1, 0, -1, -7, 0, -5, -5, 0, -5 },
	{ 0, 0, -1, 1, 0, 1, -1, 0, -1, 1, 0, 1, 0, 0, 1,
	  1, 0, 0, -1, 0, -2, -5, 0, -3, -5, 0, -3 },
	{ 0, 0, -1, 1, 0, 1, -1, 0, -1, 1, 0, 1, 0, 0, 0,
	  0, 0, 0, -1, 0, -1, -5, 0, -3, -5, 0, -3 },
	{ 0, 0, -1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	  1, 0, 1, -1, 0, -1, -4, 0, -1, -5, 0, -5 },
	{ 0, 0, -1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
	  1, 0, 0, 0, 0, -1, -4, 0, -1, -6, 0, -5 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, -1, 0, 0,
	  0, 0, 0, 0, 0, 0, -4, 0, -1, -10, 0, -8 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0,
	  -1, 0, 0, -1, 0, 0, -3, 0, -1, -9, 0, -7 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1,
	  -1, 0, 0, -1, 0, 0, -3, 0, 0, -9, 0, -5 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
	  0, 0, 0, -1, 0, 0, -2, 0, 0, -8, 0, -4 },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 1, -1, 0, -1, 0, 0, -1, 0, 0, -4 },
	{ 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 1, -1, 0, -1, 0, 0, 0, 0, 0, -1 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* (gray / 255) ^ 2.15 << 22 */
static const int s6e3fa5_coeff[256] = {
	0, 28, 125, 298, 553, 894, 1323, 1843,
	2456, 3164, 3968, 4871, 5873, 6976, 8180, 9488,
	10901, 12418, 14042, 15773, 17612, 19560, 21618, 23786,
	26065, 28456, 30959, 33576, 36307, 39152, 42112, 45188,
	48381, 51690, 55116, 58660, 62323, 66105, 70006, 74027,
	78168, 82430, 86813, 91318, 95945, 100694, 105567, 110563,
	115682, 120926, 126294, 131788, 137406, 143150, 149020, 155017,
	161140, 167390, 173768, 180273, 186906, 193668, 200558, 207578,
	214726, 222005, 229413, 236951, 244620, 252420, 260351, 268413,
	276607, 284933, 293391, 301981, 310705, 319561, 328550, 337673,
	346930, 356321, 365846, 375506, 385300, 395229, 405294, 415494,
	425830, 436302, 446910, 457654, 468535, 479553, 490708, 502001,
	513431, 524998, 536704, 548547, 560530, 572650, 584910, 597308,
	609846, 622523, 635340, 648296, 661393, 674630, 688007, 701525,
	715183, 728983, 742923, 757005, 771229, 785594, 800101, 814750,
	829542, 844476, 859552, 874771, 890133, 905639, 921288, 937080,
	953015, 969095, 985319, 1001686, 1018199, 1034855, 1051656, 1068602,
	1085693, 1102929, 1120311, 1137838, 1155510, 1173328, 1191293, 1209403,
	1227659, 1246062, 1264612, 1283308, 1302151, 1321140, 1340277, 1359562,
	1378994, 1398573, 1418300, 1438175, 1458198, 1478369, 1498688, 1519156,
	1539772, 1560537, 1581451, 1602514, 1623726, 1645087, 1666598, 1688258,
	1710068, 1732028, 1754138, 1776398, 1798807, 1821368, 1844078, 1866940,
	1889952, 1913115, 1936429, 1959894, 1983510, 2007278, 2031197, 2055268,
	2079490, 2103864, 2128391, 2153069, 2177900, 2202883, 2228018, 2253306,
	2278747, 2304341, 2330088, 2355987, 2382040, 2408246, 2434606, 2461119,
	2487786, 2514607, 2541581, 2568710, 2595992, 2623429, 2651020, 2678766,
	2706666, 2734721, 2762931, 2791295, 2819815, 2848490, 2877320, 2906305,
	2935446, 2964742, 2994194, 3023802, 3053566, 3083485, 3113561, 3143793,
	3174181, 3204726, 3235427, 3266285, 3297300, 3328471, 3359800, 3391285,
	3422927, 3454727, 3486684, 3518799, 3551071, 3583500, 3616088, 3648833,
	3681736, 3714798, 3748017, 3781395, 3814931, 3848625, 3882478, 3916489,
	3950660, 3984989, 4019477, 4054124, 4088930, 4123895, 4159020, 4194304,
};

/* 420 * (gray / 255) ^ 2.2 << 22 */
static const int s6e3fa5_curve[256] = {
	0, 8944, 41095, 100274, 188822, 308500,
	460737, 646750, 867598, 1124228, 1417493, 1748174,
	2116994, 2524621, 2971683, 3458769, 3986436, 4555210,
	5165594, 5818067, 6513086, 7251089, 8032499, 8857722,
	9727148, 10641156, 11600111, 12604368, 13654269, 14750149,
	15892329, 17081127, 18316848, 19599792, 20930250, 22308506,
	23734840, 25209521, 26732816, 28304985, 29926283, 31596959,
	33317257, 35087417, 36907675, 38778261, 40699402, 42671321,
	44694236, 46768364, 48893914, 51071097, 53300116, 55581173,
	57914468, 60300195, 62738547, 65229715, 67773885, 70371243,
	73021971, 75726247, 78484250, 81296155, 84162134, 87082358,
	90056996, 93086213, 96170175, 99309043, 102502979, 105752140,
	109056684, 112416767, 115832540, 119304157, 122831767, 126415519,
	130055560, 133752035, 137505088, 141314862, 145181498, 149105135,
	153085913, 157123967, 161219434, 165372447, 169583142, 173851648,
	178178098, 182562621, 187005344, 191506397, 196065904, 200683991,
	205360783, 210096401, 214890969, 219744607, 224657436, 229629574,
	234661140, 239752250, 244903022, 250113570, 255384010, 260714454,
	266105015, 271555807, 277066938, 282638521, 288270664, 293963476,
	299717065, 305531538, 311407003, 317343563, 323341325, 329400393,
	335520870, 341702859, 347946463, 354251782, 360618918, 367047970,
	373539039, 380092223, 386707621, 393385330, 400125448, 406928070,
	413793293, 420721211, 427711921, 434765515, 441882087, 449061731,
	456304538, 463610602, 470980012, 478412861, 485909238, 493469233,
	501092936, 508780436, 516531820, 524347177, 532226595, 540170159,
	548177957, 556250074, 564386597, 572587609, 580853197, 589183443,
	597578432, 606038247, 614562971, 623152686, 631807475, 640527419,
	649312599, 658163097, 667078992, 676060365, 685107295, 694219861,
	703398144, 712642220, 721952168, 731328067, 740769992, 750278022,
	759852233, 769492702, 779199504, 788972715, 798812410, 808718664,
	818691553, 828731149, 838837528, 849010762, 859250926, 869558091,
	879932331, 890373719, 900882325, 911458223, 922101482, 932812175,
	943590373, 954436145, 965349562, 976330694, 987379611, 998496382,
	1009681076, 1020933762, 1032254509, 1043643384, 1055100456, 1066625793,
	1078219461, 1089881529, 1101612063, 1113411129, 1125278795, 1137215126,
	1149220188, 1161294047, 1173436768, 1185648417, 1197929057, 1210278755,
	1222697574, 1235185579, 1247742833, 1260369400, 1273065344, 1285830728,
	1298665615, 1311570068, 1324544149, 1337587920, 1350701444, 1363884783,
	1377137998, 1390461151, 1403854302, 1417317514, 1430850847, 1444454361,
	1458128116, 1471872174, 1485686594, 1499571436, 1513526759, 1527552622,
	1541649086, 1555816209, 1570054049, 1584362665, 1598742117, 1613192461,
	1627713756, 1642306059, 1656969429, 1671703923, 1686509598, 1701386511,
	1716334719, 1731354279, 1746445247, 1761607680,
};

static const u8 s6e3fa5_tp_gray[NUM_TP] = {
	0, 1, 7, 11, 23, 35, 51, 87, 151, 203, 255,
};

/* Gamma code scale of each tap point: { numerator, denominator } */
static const int s6e3fa5_tp_frac[NUM_TP][2] = {
	[TP_VT] = { 0, 860 },
	[TP_V1] = { 0, 256 },
	[TP_V7 ... TP_V203] = { 64, 320 },
	[TP_V255] = { 129, 860 },
};

static const int s6e3fa5_vt_coeff[16] = {
	0, 12, 24, 36, 48, 60, 72, 84, 96, 108, 138, 148, 158, 168, 178, 186,
};

/* Uncalibrated gamma, used for the maximum normal luminance */
static const u8 s6e3fa5_center_gamma[S6E3FA5_GAMMA_LEN] = {
	0x01, 0x00, 0x01, 0x00, 0x01, 0x00,
	[6 ... 32] = SD_CENTER,
};

static const u8 s6e3fa5_key_on[] = { MCS_LEVEL1_KEY, 0x5a, 0x5a };
static const u8 s6e3fa5_key_off[] = { MCS_LEVEL1_KEY, 0xa5, 0xa5 };

/* ACL: 32 frame average, starts at 50% APL, 15% limit */
static const u8 s6e3fa5_acl_opr[] = {
	MCS_ACL_OPR, 0x00, 0x50, 0x7f, 0x00, 0x00, 0x14,
};
static const u8 s6e3fa5_hbm_acl_opr[] = {
	MCS_ACL_OPR, 0x00, 0x50, 0x99, 0x00, 0x00, 0x0a,
};
static const u8 s6e3fa5_acl_on[] = { MIPI_DCS_WRITE_POWER_SAVE, 0x02 };

static const u8 s6e3fa5_elvss[] = {
	MCS_ELVSS, S6E3FA5_TSET, 0xdc, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x22, 0x33, 0x44, 0xc0, 0x00, 0x09, 0x99, 0x33, 0x13,
	0x01, 0x12, 0x10, 0x00, 0x00,
};

static const u8 s6e3fa5_hbm_aid[] = { MCS_AID, 0x80, 0x10 };
static const u8 s6e3fa5_hbm_vint[] = { MCS_VINT, 0xdb, 0x1e };
static const u8 s6e3fa5_hbm_ctrl[] = { MIPI_DCS_WRITE_CONTROL_DISPLAY, 0x00 };

static const u8 s6e3fa5_key2_on[] = { MCS_LEVEL2_KEY, 0x5a, 0x5a };
static const u8 s6e3fa5_key2_off[] = { MCS_LEVEL2_KEY, 0xa5, 0xa5 };

/* HLPM at 2 or 60 cd, the panel refreshes itself from its frame memory */
static const u8 s6e3fa5_hlpm_2nit_ctrl[] = { MCS_LPM_CTRL, 0x54 };
static const u8 s6e3fa5_hlpm_2nit_on[] = { MIPI_DCS_WRITE_CONTROL_DISPLAY, 0x03 };
static const u8 s6e3fa5_hlpm_60nit_ctrl[] = { MCS_LPM_CTRL, 0x14 };
static const u8 s6e3fa5_hlpm_60nit_on[] = { MIPI_DCS_WRITE_CONTROL_DISPLAY, 0x02 };
static const u8 s6e3fa5_lpm_off[] = { MIPI_DCS_WRITE_CONTROL_DISPLAY, 0x00 };
static const u8 s6e3fa5_ltps_eq_offset[] = { MCS_GLOBAL_PARAM, 0x23 };
static const u8 s6e3fa5_ltps_eq[] = { MCS_LTPS_EQ, 0x41, 0x01 };

/* Levels up to this luminance use the 2 cd HLPM */
#define S6E3FA5_LPM_2NIT_MAX_CD	10

/* Applies the gamma and AID written since the last update */
static const u8 s6e3fa5_update[] = { MCS_UPDATE, 0x03 };
static const u8 s6e3fa5_update_end[] = { MCS_UPDATE, 0x00 };
/* NOP packet that keeps the update writes >100 ns apart in a batch */
static const u8 s6e3fa5_update_delay[60];

static const struct dsi_mdnie_data s6e3fa5_mdnie_data = {
	.tune = s6e3fa5_mdnie_tune,
	.bypass = &DSI_BYPASS_MDNIE,
	.negative = &DSI_NEGATIVE_MDNIE,
	.color_blind = &DSI_COLOR_BLIND_MDNIE,
	.curtain = &DSI_SCREEN_CURTAIN_MDNIE,
	.grayscale = &DSI_GRAYSCALE_MDNIE,
	.grayscale_negative = &DSI_GRAYSCALE_NEGATIVE_MDNIE,
	.hbm_ce = &DSI_HBM_CE_MDNIE,
	.key_on = s6e3fa5_key_on,
	.key_off = s6e3fa5_key_off,
	.key_len = sizeof(s6e3fa5_key_on),
	.white = {
		[MDNIE_RED] = S6E3FA5_MDNIE_WHITE_RED,
		[MDNIE_GREEN] = S6E3FA5_MDNIE_WHITE_GREEN,
		[MDNIE_BLUE] = S6E3FA5_MDNIE_WHITE_BLUE,
	},
	.color_blind_offset = S6E3FA5_MDNIE_COLOR_BLIND,
};

/*
 * mDNIe white point for the color coordinates of a panel, by the tune number
 * from s6e3fa5_white_tune()
 */
#define S6E3FA5_NUM_WHITE_TUNES	10

static const u8 s6e3fa5_white_normal[S6E3FA5_NUM_WHITE_TUNES][MDNIE_NUM_COLORS] = {
	{ 0xff, 0xff, 0xff },
	{ 0xff, 0xfb, 0xfb },
	{ 0xff, 0xfd, 0xff },
	{ 0xfb, 0xfa, 0xff },
	{ 0xff, 0xfe, 0xfc },
	{ 0xff, 0xff, 0xff },
	{ 0xfb, 0xfc, 0xff },
	{ 0xfd, 0xff, 0xfa },
	{ 0xfd, 0xff, 0xfd },
	{ 0xfb, 0xff, 0xff },
};

/* sRGB based modes */
static const u8 s6e3fa5_white_srgb[S6E3FA5_NUM_WHITE_TUNES][MDNIE_NUM_COLORS] = {
	{ 0xff, 0xff, 0xff },
	{ 0xff, 0xf3, 0xeb },
	{ 0xff, 0xf4, 0xef },
	{ 0xff, 0xf6, 0xf3 },
	{ 0xff, 0xf7, 0xec },
	{ 0xff, 0xf7, 0xef },
	{ 0xff, 0xf9, 0xf3 },
	{ 0xff, 0xf9, 0xec },
	{ 0xff, 0xfa, 0xef },
	{ 0xff, 0xfc, 0xf4 },
};

static const u8 (*const s6e3fa5_white[MDNIE_MODE_MAX])[MDNIE_NUM_COLORS] = {
	[MDNIE_MODE_DYNAMIC] = s6e3fa5_white_srgb,
	[MDNIE_MODE_STANDARD] = s6e3fa5_white_srgb,
	[MDNIE_MODE_NATURAL] = s6e3fa5_white_srgb,
	[MDNIE_MODE_MOVIE] = s6e3fa5_white_normal,
	[MDNIE_MODE_AUTO] = s6e3fa5_white_normal,
	[MDNIE_MODE_READING] = s6e3fa5_white_normal,
};

static int s6e3fa5_send(struct dsi_panel *panel,
			const struct s6e3fa5_cmd *cmds, size_t count)
{
	const struct mipi_dsi_host_ops *ops = panel->host->ops;
	ssize_t rc;
	size_t i;

	for (i = 0; i < count; i++) {
		struct mipi_dsi_msg msg = {
			.channel = panel->mipi_device.channel,
			.type = MIPI_DSI_GENERIC_LONG_WRITE,
			.tx_buf = cmds[i].data,
			.tx_len = cmds[i].len,
			/* Send all commands in one transfer */
			.flags = i == count - 1 ? MIPI_DSI_MSG_LASTCOMMAND : 0,
		};

		rc = ops->transfer(panel->host, &msg);
		if (rc < 0)
			return rc;
	}

	return 0;
}

static int s6e3fa5_read(struct dsi_panel *panel, u8 reg, u8 offset,
			u8 *data, size_t len)
{
	const struct mipi_dsi_host_ops *ops = panel->host->ops;
	struct mipi_dsi_device *dsi = &panel->mipi_device;
	/* The controller stores the whole packet, header and CRC included */
	u8 buf[16];
	ssize_t rc;

	while (len) {
		size_t chunk = min_t(size_t, len, S6E3FA5_READ_CHUNK);
		struct mipi_dsi_msg msg = {
			.channel = dsi->channel,
			.type = MIPI_DSI_DCS_READ,
			.tx_buf = &reg,
			.tx_len = 1,
			.rx_buf = buf,
			.rx_len = chunk,
			/* Reads in HS mode fail with SoT errors */
			.flags = MIPI_DSI_MSG_LASTCOMMAND |
				 MIPI_DSI_MSG_USE_LPM,
		};

		rc = mipi_dsi_dcs_write(dsi, MCS_GLOBAL_PARAM, &offset, 1);
		if (rc < 0)
			return rc;

		rc = ops->transfer(panel->host, &msg);
		if (rc < 0)
			return rc;
		if (rc != chunk)
			return -EIO;

		memcpy(data, buf, chunk);
		data += chunk;
		offset += chunk;
		len -= chunk;
	}

	return 0;
}

/* vreg1 - vreg1 * num / den */
static int s6e3fa5_vreg1_volt(int num, int den)
{
	u64 val = div_u64((u64)num << SD_SHIFT, den);

	return (int)(SD_VREG1 - ((SD_VREG1 * val) >> SD_SHIFT));
}

/* ref - (ref - v_next) * num / den */
static int s6e3fa5_tp_volt(int ref, int v_next, int num, int den)
{
	u64 val = div_u64((u64)num << SD_SHIFT, den);

	return (int)(ref - (((u64)(ref - v_next) * val) >> SD_SHIFT));
}

/* v_down + (v_up - v_down) * num / den */
static int s6e3fa5_interpolate(int v_up, int v_down, int num, int den)
{
	u64 val = ((u64)(v_up - v_down) * num) << SD_SHIFT;

	return (int)((div_u64(val, den) >> SD_SHIFT) + v_down);
}

/* (vreg1 - v) * den / vreg1 - num */
static int s6e3fa5_v255_code(int v, const int *frac)
{
	u64 val = (u64)(SD_VREG1 - v) * frac[1];

	return (int)(div_u64(val, SD_VREG1) - frac[0]);
}

/* (ref - v) * den / (ref - v_next) - num */
static int s6e3fa5_tp_code(int ref, int v, int v_next, const int *frac)
{
	u64 val = (u64)(ref - v) * frac[1];
	u32 div = ref - v_next;

	if (!div)
		return 0;

	return (int)(div_u64(val, div) - frac[0]);
}

static int s6e3fa5_sign_magnitude(u8 val)
{
	return val & 0x80 ? -(val & 0x7f) : val;
}

static void s6e3fa5_sd_init(struct s6e3fa5_sd *sd, const u8 *mtp)
{
	int tp, c, g, i = 6;

	for (c = 0; c < 3; c++)
		sd->mtp[TP_V255][c] = mtp[2 * c] ? -mtp[2 * c + 1] :
						   mtp[2 * c + 1];
	for (tp = TP_V203; tp > TP_VT; tp--)
		for (c = 0; c < 3; c++)
			sd->mtp[tp][c] = s6e3fa5_sign_magnitude(mtp[i++]);
	sd->mtp[TP_VT][0] = mtp[33] >> 4;
	sd->mtp[TP_VT][1] = mtp[33] & 0xf;
	sd->mtp[TP_VT][2] = mtp[34] & 0xf;

	/* Output voltage of each tap point */
	for (c = 0; c < 3; c++) {
		sd->vout[TP_VT][c] = s6e3fa5_vreg1_volt(
				s6e3fa5_vt_coeff[sd->mtp[TP_VT][c]],
				s6e3fa5_tp_frac[TP_VT][1]);
		sd->vout[TP_V255][c] = s6e3fa5_vreg1_volt(
				s6e3fa5_tp_frac[TP_V255][0] +
				sd->mtp[TP_V255][c] + SD_CENTER_V255,
				s6e3fa5_tp_frac[TP_V255][1]);

		for (tp = TP_V203; tp >= TP_V1; tp--) {
			int ref = tp >= TP_V11 ? sd->vout[TP_VT][c] : SD_VREG1;

			sd->vout[tp][c] = s6e3fa5_tp_volt(ref,
					sd->vout[tp + 1][c],
					s6e3fa5_tp_frac[tp][0] +
					sd->mtp[tp][c] + SD_CENTER,
					s6e3fa5_tp_frac[tp][1]);
		}
	}

	/* Output voltage of each gray level */
	for (c = 0; c < 3; c++) {
		sd->gray[0][c] = SD_VREG1;
		for (tp = TP_V1; tp < NUM_TP; tp++)
			sd->gray[s6e3fa5_tp_gray[tp]][c] = sd->vout[tp][c];
	}

	for (tp = TP_V1; tp < NUM_TP; tp++) {
		int lo = s6e3fa5_tp_gray[tp - 1];
		int hi = s6e3fa5_tp_gray[tp];

		for (g = lo + 1; g < hi; g++)
			for (c = 0; c < 3; c++)
				sd->gray[g][c] = s6e3fa5_interpolate(
						sd->gray[lo][c],
						sd->gray[hi][c],
						hi - g, hi - lo);
	}
}

/* Gray level closest to a luminance on the target gamma 2.2 curve */
static int s6e3fa5_find_gray(s64 lum)
{
	int g;

	for (g = 0; g < 255; g++) {
		s64 d1 = lum - s6e3fa5_curve[g];
		s64 d2 = lum - s6e3fa5_curve[g + 1];

		if (d2 < 0)
			return d1 + d2 <= 0 ? g : g + 1;
		if (d1 == 0)
			return g;
		if (d2 == 0)
			return g + 1;
	}

	return 255;
}

static void s6e3fa5_sd_gamma(const struct s6e3fa5_sd *sd, int step, u8 *out)
{
	int m_gray[NUM_TP], code[S6E3FA5_GAMMA_LEN] = { 0 };
	int tp, c, i, v;

	/* Gray level that each tap point must drive */
	m_gray[TP_VT] = 0;
	m_gray[TP_V1] = 1;
	for (tp = TP_V7; tp < NUM_TP; tp++) {
		s64 lum = (s64)s6e3fa5_coeff[s6e3fa5_tp_gray[tp]] *
			  s6e3fa5_steps[step].base_cd;

		m_gray[tp] = clamp(s6e3fa5_find_gray(lum) +
				   s6e3fa5_gradation[step][TP_V255 - tp],
				   0, 255);
	}

	/* V255 takes two bytes per color, V203 to V1 one */
	for (c = 0; c < 3; c++) {
		v = s6e3fa5_v255_code(sd->gray[m_gray[TP_V255]][c],
				      s6e3fa5_tp_frac[TP_V255]);
		code[2 * c] = (v & 0xff00) >> 8;
		code[2 * c + 1] = v & 0xff;
	}

	for (tp = TP_V203, i = 6; tp >= TP_V1; tp--) {
		for (c = 0; c < 3; c++) {
			int ref = tp >= TP_V11 ? sd->vout[TP_VT][c] : SD_VREG1;

			code[i++] = s6e3fa5_tp_code(ref,
					sd->gray[m_gray[tp]][c],
					sd->gray[m_gray[tp + 1]][c],
					s6e3fa5_tp_frac[tp]);
		}
	}

	/* Color shift compensation */
	for (c = 0; c < 3; c++) {
		v = (code[2 * c] << 8 | code[2 * c + 1]) +
		    s6e3fa5_rgb_offset[step][c];
		code[2 * c] = (v / 256) & 0xff;
		code[2 * c + 1] = v & 0xff;
	}
	for (i = 3; i < ARRAY_SIZE(s6e3fa5_rgb_offset[0]); i++)
		code[i + 3] += s6e3fa5_rgb_offset[step][i];

	/* The panel adds its calibration offsets back */
	for (c = 0; c < 3; c++) {
		v = (code[2 * c] << 8 | code[2 * c + 1]) -
		    sd->mtp[TP_V255][c];
		code[2 * c] = (v / 256) & 0xff;
		code[2 * c + 1] = v & 0xff;
	}
	for (tp = TP_V203, i = 6; tp >= TP_V1; tp--)
		for (c = 0; c < 3; c++, i++)
			code[i] = clamp(code[i] - sd->mtp[tp][c], 0, 255);

	for (i = 0; i < S6E3FA5_GAMMA_LEN; i++)
		out[i] = code[i];
}

/* Interpolate between the maximum normal and the calibrated HBM gamma */
static void s6e3fa5_hbm_gamma_init(struct s6e3fa5_cal *cal, const u8 *hbm)
{
	const u8 *max = s6e3fa5_center_gamma;
	int max_cd = s6e3fa5_steps[S6E3FA5_NUM_STEPS - 1].cd;
	int hbm_cd = s6e3fa5_hbm_steps[S6E3FA5_NUM_HBM_STEPS - 1].cd;
	int hbm_v[30], max_v[30];
	int step, i, j;

	for (i = 0, j = 0; j < S6E3FA5_HBM_MTP_LEN; i++) {
		if (j < 6) {
			hbm_v[i] = hbm[j] << 8 | hbm[j + 1];
			max_v[i] = max[j] << 8 | max[j + 1];
			j += 2;
		} else {
			hbm_v[i] = hbm[j];
			max_v[i] = max[j];
			j++;
		}
	}

	for (step = 0; step < S6E3FA5_NUM_HBM_STEPS; step++) {
		u8 *out = cal->hbm_gamma[step];
		s64 rate = div_s64((s64)(s6e3fa5_hbm_steps[step].cd - max_cd)
				   << SD_SHIFT, hbm_cd - max_cd);

		for (i = 0; i < ARRAY_SIZE(hbm_v); i++) {
			int v = max_v[i] + (int)div_s64((hbm_v[i] - max_v[i]) *
							rate, 1 << SD_SHIFT);

			if (i < 3) {
				out[2 * i] = (v & 0xf00) >> 8;
				out[2 * i + 1] = v & 0xff;
			} else {
				out[i + 3] = v;
			}
		}
	}
}

static int s6e3fa5_read_calibration(struct dsi_panel *panel, u8 *mtp,
				    u8 *elvss, u8 *hbm)
{
	const struct s6e3fa5_cmd key_on = S6E3FA5_CMD(s6e3fa5_key_on);
	const struct s6e3fa5_cmd key_off = S6E3FA5_CMD(s6e3fa5_key_off);
	u8 v255[4];
	int rc, ret;

	rc = s6e3fa5_send(panel, &key_on, 1);
	if (rc)
		return rc;

	rc = s6e3fa5_read(panel, MCS_MTP, 0, mtp, S6E3FA5_GAMMA_LEN);
	if (!rc)
		rc = s6e3fa5_read(panel, MCS_ELVSS, 23, elvss, 2);
	if (!rc)
		rc = s6e3fa5_read(panel, MCS_HBM_MTP, 2, v255, sizeof(v255));
	if (!rc)
		rc = s6e3fa5_read(panel, MCS_HBM_MTP, 6, hbm + 6,
				  S6E3FA5_HBM_MTP_LEN - 6);

	ret = s6e3fa5_send(panel, &key_off, 1);
	if (rc)
		return rc;

	/* The HBM V255 MSBs are packed into one byte */
	hbm[0] = (v255[0] >> 2) & 1;
	hbm[1] = v255[1];
	hbm[2] = (v255[0] >> 1) & 1;
	hbm[3] = v255[2];
	hbm[4] = v255[0] & 1;
	hbm[5] = v255[3];

	return ret;
}

/* Areas of the CIE 1931 color coordinates of the panel white */
static int s6e3fa5_white_tune(int x, int y)
{
	int f1 = y - 353 * x / 326 + 30;
	int f2 = y - 20 * x / 19 - 14;
	int f3 = y + 185 * x / 42 - 16412;
	int f4 = y + 337 * x / 106 - 12601;

	if (f1 > 0) {
		if (f3 > 0)
			return 3;
		return f4 < 0 ? 1 : 2;
	}
	if (f2 < 0) {
		if (f3 > 0)
			return 9;
		return f4 < 0 ? 7 : 8;
	}
	if (f3 > 0)
		return 6;
	return f4 < 0 ? 4 : 5;
}

static int s6e3fa5_read_white_tune(struct dsi_panel *panel)
{
	const struct s6e3fa5_cmd key_on = S6E3FA5_CMD(s6e3fa5_key_on);
	const struct s6e3fa5_cmd key_off = S6E3FA5_CMD(s6e3fa5_key_off);
	u8 coord[4];
	int x, y, rc, ret;

	rc = s6e3fa5_send(panel, &key_on, 1);
	if (rc)
		return rc;

	rc = s6e3fa5_read(panel, MIPI_DCS_READ_DDB_START, 0, coord,
			  sizeof(coord));

	ret = s6e3fa5_send(panel, &key_off, 1);
	if (rc)
		return rc;
	if (ret)
		return ret;

	x = coord[0] << 8 | coord[1];
	y = coord[2] << 8 | coord[3];
	ret = s6e3fa5_white_tune(x, y);
	DSI_INFO("[%s] %s panel white at %d, %d: mDNIe tune %d\n",
		 panel->name, panel->sel ? "outer" : "inner", x, y, ret);

	return ret;
}

static void s6e3fa5_set_white(struct dsi_panel *panel,
			      const struct s6e3fa5_cal *cal)
{
	u8 white[MDNIE_MODE_MAX][MDNIE_NUM_COLORS];
	int mode;

	if (!cal->white_tune)
		return;

	for (mode = 0; mode < MDNIE_MODE_MAX; mode++)
		memcpy(white[mode], s6e3fa5_white[mode][cal->white_tune],
		       MDNIE_NUM_COLORS);
	dsi_mdnie_set_white(panel->mdnie, panel->sel, &white[0][0]);
}

static int s6e3fa5_calibrate(struct dsi_panel *panel, struct s6e3fa5_cal *cal)
{
	u8 mtp[S6E3FA5_GAMMA_LEN], hbm[S6E3FA5_HBM_MTP_LEN];
	struct s6e3fa5_sd *sd;
	int step, rc;

	rc = s6e3fa5_read_calibration(panel, mtp, cal->elvss_otp, hbm);
	if (rc)
		return rc;

	/* mDNIe keeps the white point of its settings without it */
	rc = s6e3fa5_read_white_tune(panel);
	if (rc < 0)
		DSI_ERR("[%s] failed to read color coordinates, rc=%d\n",
			panel->name, rc);
	cal->white_tune = max(rc, 0);

	sd = kzalloc(sizeof(*sd), GFP_KERNEL);
	if (!sd)
		return -ENOMEM;

	s6e3fa5_sd_init(sd, mtp);
	for (step = 0; step < S6E3FA5_NUM_STEPS - 1; step++)
		s6e3fa5_sd_gamma(sd, step, cal->gamma[step]);
	memcpy(cal->gamma[step], s6e3fa5_center_gamma, S6E3FA5_GAMMA_LEN);

	kfree(sd);

	s6e3fa5_hbm_gamma_init(cal, hbm);

	return 0;
}

static int s6e3fa5_set_normal(struct dsi_panel *panel, struct s6e3fa5_cal *cal,
			      u32 level)
{
	const struct s6e3fa5_step *step;
	u8 aid[3], elvss[sizeof(s6e3fa5_elvss)], vint[3];
	u8 gamma[S6E3FA5_GAMMA_LEN + 1];
	const struct s6e3fa5_cmd cmds[] = {
		S6E3FA5_CMD(s6e3fa5_key_on),
		S6E3FA5_CMD(aid),
		S6E3FA5_CMD(s6e3fa5_acl_opr),
		S6E3FA5_CMD(s6e3fa5_acl_on),
		S6E3FA5_CMD(elvss),
		S6E3FA5_CMD(vint),
		S6E3FA5_CMD(gamma),
		S6E3FA5_CMD(s6e3fa5_update),
		S6E3FA5_CMD(s6e3fa5_update_delay),
		S6E3FA5_CMD(s6e3fa5_update_end),
		S6E3FA5_CMD(s6e3fa5_key_off),
	};
	int i;

	for (i = 0; s6e3fa5_steps[i].max_level < level; i++)
		;
	step = &s6e3fa5_steps[i];

	aid[0] = MCS_AID;
	aid[1] = s6e3fa5_aid[level] >> 8;
	aid[2] = s6e3fa5_aid[level] & 0xff;

	memcpy(elvss, s6e3fa5_elvss, sizeof(elvss));
	elvss[2] = step->elvss[0];
	elvss[3] = step->elvss[1];
	elvss[24] = cal->elvss_otp[0];

	vint[0] = MCS_VINT;
	vint[1] = 0xdb;
	vint[2] = step->vint;

	gamma[0] = MCS_GAMMA;
	memcpy(&gamma[1], cal->gamma[i], S6E3FA5_GAMMA_LEN);

	return s6e3fa5_send(panel, cmds, ARRAY_SIZE(cmds));
}

static int s6e3fa5_set_hbm(struct dsi_panel *panel, struct s6e3fa5_cal *cal,
			   u32 level)
{
	u8 elvss[sizeof(s6e3fa5_elvss)], gamma[S6E3FA5_GAMMA_LEN + 1];
	const struct s6e3fa5_cmd cmds[] = {
		S6E3FA5_CMD(s6e3fa5_key_on),
		S6E3FA5_CMD(gamma),
		S6E3FA5_CMD(s6e3fa5_hbm_aid),
		S6E3FA5_CMD(elvss),
		S6E3FA5_CMD(s6e3fa5_hbm_acl_opr),
		S6E3FA5_CMD(s6e3fa5_acl_on),
		S6E3FA5_CMD(s6e3fa5_hbm_vint),
		S6E3FA5_CMD(s6e3fa5_hbm_ctrl),
		S6E3FA5_CMD(s6e3fa5_update),
		S6E3FA5_CMD(s6e3fa5_update_end),
		S6E3FA5_CMD(s6e3fa5_key_off),
	};
	int i;

	for (i = 0; s6e3fa5_hbm_steps[i].max_level < level; i++)
		;

	gamma[0] = MCS_GAMMA;
	memcpy(&gamma[1], cal->hbm_gamma[i], S6E3FA5_GAMMA_LEN);

	memcpy(elvss, s6e3fa5_elvss, sizeof(elvss));
	elvss[3] = s6e3fa5_hbm_steps[i].elvss;
	elvss[24] = cal->elvss_otp[1];

	return s6e3fa5_send(panel, cmds, ARRAY_SIZE(cmds));
}

static int s6e3fa5_apply(struct dsi_panel *panel, struct s6e3fa5_bl *bl,
			 u32 level)
{
	struct s6e3fa5_cal *cal = &bl->cal[panel->sel & 1];
	int rc;

	/* The calibration is in OTP memory and only needs reading once */
	if (!cal->valid) {
		rc = s6e3fa5_calibrate(panel, cal);
		if (rc) {
			DSI_ERR("[%s] failed to read calibration, rc=%d\n",
				panel->name, rc);
			return rc;
		}
		cal->valid = true;
		s6e3fa5_set_white(panel, cal);
	}

	if (level >= S6E3FA5_HBM_MIN_LEVEL)
		rc = s6e3fa5_set_hbm(panel, cal,
				     min_t(u32, level, S6E3FA5_HBM_MAX_LEVEL));
	else
		rc = s6e3fa5_set_normal(panel, cal,
					min_t(u32, level, S6E3FA5_MAX_LEVEL));
	if (rc)
		return rc;

	/* The mDNIe color enhancement follows high brightness mode */
	dsi_mdnie_set_hbm(panel->mdnie, level >= S6E3FA5_HBM_MIN_LEVEL);
	dsi_mdnie_sync(panel->mdnie);

	return 0;
}

static bool s6e3fa5_lpm_dim(u32 level)
{
	int i;

	if (level > S6E3FA5_MAX_LEVEL)
		return false;

	for (i = 0; s6e3fa5_steps[i].max_level < level; i++)
		;

	return s6e3fa5_steps[i].cd <= S6E3FA5_LPM_2NIT_MAX_CD;
}

static int s6e3fa5_set_lpm(struct dsi_panel *panel, u32 level)
{
	bool dim = s6e3fa5_lpm_dim(level);
	const struct s6e3fa5_cmd cmds[] = {
		S6E3FA5_CMD(s6e3fa5_key_on),
		S6E3FA5_CMD(s6e3fa5_key2_on),
		{ dim ? s6e3fa5_hlpm_2nit_ctrl : s6e3fa5_hlpm_60nit_ctrl,
		  sizeof(s6e3fa5_hlpm_60nit_ctrl) },
		{ dim ? s6e3fa5_hlpm_2nit_on : s6e3fa5_hlpm_60nit_on,
		  sizeof(s6e3fa5_hlpm_60nit_on) },
		S6E3FA5_CMD(s6e3fa5_ltps_eq_offset),
		S6E3FA5_CMD(s6e3fa5_ltps_eq),
		S6E3FA5_CMD(s6e3fa5_update),
		S6E3FA5_CMD(s6e3fa5_update_delay),
		S6E3FA5_CMD(s6e3fa5_update_end),
		S6E3FA5_CMD(s6e3fa5_key2_off),
		S6E3FA5_CMD(s6e3fa5_key_off),
	};

	return s6e3fa5_send(panel, cmds, ARRAY_SIZE(cmds));
}

static int s6e3fa5_send_dcs(struct dsi_panel *panel, u8 cmd)
{
	const struct mipi_dsi_host_ops *ops = panel->host->ops;
	struct mipi_dsi_msg msg = {
		.channel = panel->mipi_device.channel,
		.type = MIPI_DSI_DCS_SHORT_WRITE,
		.tx_buf = &cmd,
		.tx_len = 1,
		.flags = MIPI_DSI_MSG_LASTCOMMAND,
	};
	ssize_t rc;

	rc = ops->transfer(panel->host, &msg);

	return rc < 0 ? rc : 0;
}

static int s6e3fa5_exit_lpm(struct dsi_panel *panel)
{
	static const struct s6e3fa5_cmd cmds[] = {
		S6E3FA5_CMD(s6e3fa5_key_on),
		S6E3FA5_CMD(s6e3fa5_key2_on),
		S6E3FA5_CMD(s6e3fa5_lpm_off),
		S6E3FA5_CMD(s6e3fa5_update),
		S6E3FA5_CMD(s6e3fa5_update_delay),
		S6E3FA5_CMD(s6e3fa5_update_end),
		S6E3FA5_CMD(s6e3fa5_key2_off),
		S6E3FA5_CMD(s6e3fa5_key_off),
	};

	return s6e3fa5_send(panel, cmds, ARRAY_SIZE(cmds));
}

int dsi_panel_s6e3fa5_bl_register(struct dsi_panel *panel)
{
	struct s6e3fa5_bl *bl;

	bl = kzalloc(sizeof(*bl), GFP_KERNEL);
	if (!bl)
		return -ENOMEM;

	panel->mdnie = dsi_mdnie_create(panel, &s6e3fa5_mdnie_data);
	if (IS_ERR(panel->mdnie)) {
		int rc = PTR_ERR(panel->mdnie);

		panel->mdnie = NULL;
		kfree(bl);
		return rc;
	}

	bl->level = S6E3FA5_MAX_LEVEL;
	panel->bl_config.s6e3fa5 = bl;

	return 0;
}

void dsi_panel_s6e3fa5_bl_unregister(struct dsi_panel *panel)
{
	dsi_mdnie_destroy(panel->mdnie);
	panel->mdnie = NULL;
	kfree(panel->bl_config.s6e3fa5);
	panel->bl_config.s6e3fa5 = NULL;
}

/*
 * The on commands leave the panel at the maximum normal luminance and the
 * backlight is only updated after the display is on: restore the last
 * level before that.
 */
int dsi_panel_s6e3fa5_enable(struct dsi_panel *panel)
{
	struct s6e3fa5_bl *bl = panel->bl_config.s6e3fa5;

	/* The panel was reset */
	bl->lpm = false;
	bl->blanked = false;
	dsi_mdnie_reset(panel->mdnie);

	return s6e3fa5_apply(panel, bl, bl->level);
}

int dsi_panel_s6e3fa5_set_lpm(struct dsi_panel *panel, bool enable)
{
	struct s6e3fa5_bl *bl = panel->bl_config.s6e3fa5;
	int rc;

	if (enable == bl->lpm)
		return 0;

	if (enable) {
		/*
		 * AOD is for the outer panel only: blank the inner one, closing
		 * the lid moves the doze mode to the outer panel.
		 */
		bl->blanked = !panel->sel;
		if (bl->blanked)
			rc = s6e3fa5_send_dcs(panel, MIPI_DCS_SET_DISPLAY_OFF);
		else
			rc = s6e3fa5_set_lpm(panel, bl->level);
		if (!rc) {
			dsi_mdnie_set_lpm(panel->mdnie, true);
			dsi_mdnie_sync(panel->mdnie);
		}
	} else {
		/* Sent with the brightness, before the display is on */
		dsi_mdnie_set_lpm(panel->mdnie, false);
		if (bl->blanked) {
			rc = s6e3fa5_apply(panel, bl, bl->level);
			if (!rc)
				rc = s6e3fa5_send_dcs(panel,
						      MIPI_DCS_SET_DISPLAY_ON);
		} else {
			rc = s6e3fa5_exit_lpm(panel);
			if (!rc)
				rc = s6e3fa5_apply(panel, bl, bl->level);
		}
		if (rc)
			dsi_mdnie_set_lpm(panel->mdnie, true);
	}
	if (!rc)
		bl->lpm = enable;
	else if (enable)
		bl->blanked = false;

	DSI_DEBUG("[%s] doze %s on the %s panel%s, rc=%d\n", panel->name,
		  enable ? "enter" : "exit", panel->sel ? "outer" : "inner",
		  bl->blanked ? " (blanked)" : "", rc);

	return rc;
}

int dsi_panel_s6e3fa5_set_backlight(struct dsi_panel *panel, u32 bl_lvl)
{
	struct s6e3fa5_bl *bl = panel->bl_config.s6e3fa5;

	/* Level 0 is set before the panel is turned off */
	if (bl_lvl)
		bl->level = bl_lvl;

	if (bl->lpm)
		return bl_lvl && !bl->blanked ?
			s6e3fa5_set_lpm(panel, bl_lvl) : 0;

	return s6e3fa5_apply(panel, bl, bl_lvl);
}
