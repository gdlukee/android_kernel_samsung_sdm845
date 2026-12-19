/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Samsung S2MPB02 flash LED
 */

#ifndef __LINUX_LEDS_S2MPB02_H
#define __LINUX_LEDS_S2MPB02_H

enum s2mpb02_led_id {
	S2MPB02_FLASH_LED_1,
	S2MPB02_TORCH_LED_1,
	S2MPB02_LED_MAX,
};

/* Flash current, 100 mA steps */
#define S2MPB02_FLASH_OUT_I_1200MA	12
#define S2MPB02_FLASH_OUT_I_MAX		15

/* Torch current, 20 mA steps */
#define S2MPB02_TORCH_OUT_I_60MA	3
#define S2MPB02_TORCH_OUT_I_180MA	9
#define S2MPB02_TORCH_OUT_I_240MA	12
#define S2MPB02_TORCH_OUT_I_MAX		15

enum s2mpb02_led_turn_way {
	S2MPB02_LED_TURN_WAY_I2C,
};

/**
 * s2mpb02_led_en() - drive the flash LED
 * @mode: enum s2mpb02_led_id
 * @onoff: current in steps of the mode, 0 to turn the LED off
 * @turn_way: only S2MPB02_LED_TURN_WAY_I2C is supported
 */
int s2mpb02_led_en(int mode, int onoff, enum s2mpb02_led_turn_way turn_way);

/* IR LED current, DAC steps */
#define S2MPB02_IR_CURRENT_MAX		10

/*
 * The iris IR LED: current in DAC steps (1 - S2MPB02_IR_CURRENT_MAX), pulse
 * width and delay in register units (0 - 1023), as the camera HAL sends them
 */
int s2mpb02_ir_led_current(int value);
int s2mpb02_ir_led_pulse_width(int value);
int s2mpb02_ir_led_pulse_delay(int value);

#endif
