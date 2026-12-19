/*
 * Copyright (C) ST-Ericsson SA 2010
 *
 * License Terms: GNU General Public License, version 2
 * Author: Rabin Vincent <rabin.vincent@stericsson.com> for ST-Ericsson
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <linux/input/matrix_keypad.h>
#include <linux/leds.h>
#include <linux/mfd/stmpe.h>
#include <linux/mutex.h>
#include <linux/regulator/consumer.h>
#include <linux/workqueue.h>

/* These are at the same addresses in all STMPE variants */
#define STMPE_KPC_COL			0x60
#define STMPE_KPC_ROW_MSB		0x61
#define STMPE_KPC_ROW_LSB		0x62
#define STMPE_KPC_CTRL_MSB		0x63
#define STMPE_KPC_CTRL_LSB		0x64
#define STMPE_KPC_COMBI_KEY_0		0x65
#define STMPE_KPC_COMBI_KEY_1		0x66
#define STMPE_KPC_COMBI_KEY_2		0x67
#define STMPE_KPC_DATA_BYTE0		0x68
#define STMPE_KPC_DATA_BYTE1		0x69
#define STMPE_KPC_DATA_BYTE2		0x6a
#define STMPE_KPC_DATA_BYTE3		0x6b
#define STMPE_KPC_DATA_BYTE4		0x6c

#define STMPE_KPC_CTRL_LSB_SCAN		(0x1 << 0)
#define STMPE_KPC_CTRL_LSB_DEBOUNCE	(0x7f << 1)
#define STMPE_KPC_CTRL_MSB_SCAN_COUNT	(0xf << 4)

#define STMPE_KPC_ROW_MSB_ROWS		0xff

#define STMPE_KPC_DATA_UP		(0x1 << 7)
#define STMPE_KPC_DATA_ROW		(0xf << 3)
#define STMPE_KPC_DATA_COL		(0x7 << 0)
#define STMPE_KPC_DATA_NOKEY_MASK	0x78

/* The STMPE1801 has its own keypad controller register map */
#define STMPE1801_KPC_ROW		0x30
#define STMPE1801_KPC_COL_LOW		0x31
#define STMPE1801_KPC_COL_HIGH		0x32
#define STMPE1801_KPC_CTRL_LOW		0x33
#define STMPE1801_KPC_CTRL_MID		0x34
#define STMPE1801_KPC_CMD		0x36
#define STMPE1801_KPC_DATA_BYTE0	0x3a

#define STMPE1801_KPC_CTRL_LOW_SCAN_COUNT	(0xf << 4)
#define STMPE1801_KPC_CTRL_MID_SCAN		(0x1 << 0)
#define STMPE1801_KPC_CTRL_MID_DEBOUNCE		(0x7f << 1)
#define STMPE1801_KPC_CMD_SCAN			(0x1 << 0)

#define STMPE1801_KPC_DATA_ROW		(0x7 << 0)
#define STMPE1801_KPC_DATA_COL		(0xf << 3)
#define STMPE1801_KPC_DATA_NOKEY	0xf

/* Events are queued: every read of the data bytes pops one entry */
#define STMPE1801_KPC_FIFO_DEPTH	10

#define STMPE_KEYPAD_MAX_DEBOUNCE	127
#define STMPE_KEYPAD_MAX_SCAN_COUNT	15

#define STMPE_KEYPAD_MAX_ROWS		8
#define STMPE_KEYPAD_MAX_COLS		8
#define STMPE_KEYPAD_ROW_SHIFT		3
#define STMPE_KEYPAD_KEYMAP_MAX_SIZE \
	(STMPE_KEYPAD_MAX_ROWS * STMPE_KEYPAD_MAX_COLS)


#define STMPE1601_NUM_DATA	5
#define STMPE1801_NUM_DATA	5
#define STMPE2401_NUM_DATA	3
#define STMPE2403_NUM_DATA	5

/* Make sure it covers all cases above */
#define MAX_NUM_DATA		5

/**
 * struct stmpe_keypad_variant - model-specific attributes
 * @auto_increment: whether the KPC_DATA_BYTE register address
 *		    auto-increments on multiple read
 * @set_pullup: whether the pins need to have their pull-ups set
 * @num_data: number of data bytes
 * @num_normal_data: number of normal keys' data bytes
 * @max_cols: maximum number of columns supported
 * @max_rows: maximum number of rows supported
 * @col_gpios: bitmask of gpios which can be used for columns
 * @row_gpios: bitmask of gpios which can be used for rows
 */
struct stmpe_keypad_variant {
	bool		auto_increment;
	bool		set_pullup;
	int		num_data;
	int		num_normal_data;
	int		max_cols;
	int		max_rows;
	unsigned int	col_gpios;
	unsigned int	row_gpios;
};

static const struct stmpe_keypad_variant stmpe_keypad_variants[] = {
	[STMPE1601] = {
		.auto_increment		= true,
		.num_data		= STMPE1601_NUM_DATA,
		.num_normal_data	= 3,
		.max_cols		= 8,
		.max_rows		= 8,
		.col_gpios		= 0x000ff,	/* GPIO 0 - 7 */
		.row_gpios		= 0x0ff00,	/* GPIO 8 - 15 */
	},
	[STMPE1801] = {
		/* Rows and columns are swapped compared to the others */
		.auto_increment		= true,
		.num_data		= STMPE1801_NUM_DATA,
		.num_normal_data	= 3,
		/* The chip has 10 columns, the keymap layout fits 8 */
		.max_cols		= 8,
		.max_rows		= 8,
		.col_gpios		= 0x0ff00,	/* GPIO 8 - 15 */
		.row_gpios		= 0x000ff,	/* GPIO 0 - 7 */
	},
	[STMPE2401] = {
		.auto_increment		= false,
		.set_pullup		= true,
		.num_data		= STMPE2401_NUM_DATA,
		.num_normal_data	= 2,
		.max_cols		= 8,
		.max_rows		= 12,
		.col_gpios		= 0x0000ff,	/* GPIO 0 - 7*/
		.row_gpios		= 0x1f7f00,	/* GPIO 8-14, 16-20 */
	},
	[STMPE2403] = {
		.auto_increment		= true,
		.set_pullup		= true,
		.num_data		= STMPE2403_NUM_DATA,
		.num_normal_data	= 3,
		.max_cols		= 8,
		.max_rows		= 12,
		.col_gpios		= 0x0000ff,	/* GPIO 0 - 7*/
		.row_gpios		= 0x1fef00,	/* GPIO 8-14, 16-20 */
	},
};

/**
 * struct stmpe_keypad - STMPE keypad state container
 * @stmpe: pointer to parent STMPE device
 * @input: spawned input device
 * @variant: STMPE variant
 * @debounce_ms: debounce interval, in ms.  Maximum is
 *		 %STMPE_KEYPAD_MAX_DEBOUNCE.
 * @scan_count: number of key scanning cycles to confirm key data.
 *		Maximum is %STMPE_KEYPAD_MAX_SCAN_COUNT.
 * @no_autorepeat: disable key autorepeat
 * @rows: bitmask for the rows
 * @cols: bitmask for the columns
 * @keymap: the keymap
 * @led: optional backlight, an on/off switch of @led_supply
 * @led_supply: backlight supply
 * @led_lock: protects @led_on and @led_enabled
 * @led_on: backlight state requested through @led
 * @led_enabled: whether @led_supply is enabled by us
 * @lid_handler: follows SW_LID; the keypad sits under the lid
 * @lid_work: applies a lid state change to the backlight
 * @lid_closed: last SW_LID state
 */
struct stmpe_keypad {
	struct stmpe *stmpe;
	struct input_dev *input;
	const struct stmpe_keypad_variant *variant;
	unsigned int debounce_ms;
	unsigned int scan_count;
	bool no_autorepeat;
	unsigned int rows;
	unsigned int cols;
	unsigned short keymap[STMPE_KEYPAD_KEYMAP_MAX_SIZE];

	struct led_classdev led;
	struct regulator *led_supply;
	struct mutex led_lock;
	bool led_on;
	bool led_enabled;

	struct input_handler lid_handler;
	struct work_struct lid_work;
	bool lid_closed;
};

static bool stmpe_keypad_is_1801(const struct stmpe_keypad *keypad)
{
	return keypad->stmpe->partnum == STMPE1801;
}

static int stmpe_keypad_read_data(struct stmpe_keypad *keypad, u8 *data)
{
	const struct stmpe_keypad_variant *variant = keypad->variant;
	struct stmpe *stmpe = keypad->stmpe;
	int ret;
	int i;

	if (stmpe_keypad_is_1801(keypad))
		return stmpe_block_read(stmpe, STMPE1801_KPC_DATA_BYTE0,
					variant->num_data, data);

	if (variant->auto_increment)
		return stmpe_block_read(stmpe, STMPE_KPC_DATA_BYTE0,
					variant->num_data, data);

	for (i = 0; i < variant->num_data; i++) {
		ret = stmpe_reg_read(stmpe, STMPE_KPC_DATA_BYTE0 + i);
		if (ret < 0)
			return ret;

		data[i] = ret;
	}

	return 0;
}

/* Returns false if the data byte holds no key */
static bool stmpe_keypad_report(struct stmpe_keypad *keypad, u8 data)
{
	struct input_dev *input = keypad->input;
	bool up = data & STMPE_KPC_DATA_UP;
	int row, col, code;

	if (stmpe_keypad_is_1801(keypad)) {
		row = data & STMPE1801_KPC_DATA_ROW;
		col = (data & STMPE1801_KPC_DATA_COL) >> 3;
		if (col == STMPE1801_KPC_DATA_NOKEY)
			return false;
		if (col >= STMPE_KEYPAD_MAX_COLS)
			return true;
	} else {
		if ((data & STMPE_KPC_DATA_NOKEY_MASK)
			== STMPE_KPC_DATA_NOKEY_MASK)
			return false;
		row = (data & STMPE_KPC_DATA_ROW) >> 3;
		col = data & STMPE_KPC_DATA_COL;
	}

	code = MATRIX_SCAN_CODE(row, col, STMPE_KEYPAD_ROW_SHIFT);
	input_event(input, EV_MSC, MSC_SCAN, code);
	input_report_key(input, keypad->keymap[code], !up);
	input_sync(input);

	return true;
}

static irqreturn_t stmpe_keypad_irq(int irq, void *dev)
{
	struct stmpe_keypad *keypad = dev;
	const struct stmpe_keypad_variant *variant = keypad->variant;
	int entries = stmpe_keypad_is_1801(keypad) ?
		      STMPE1801_KPC_FIFO_DEPTH : 1;
	u8 fifo[MAX_NUM_DATA];
	bool keys;
	int ret;
	int i;

	while (entries--) {
		ret = stmpe_keypad_read_data(keypad, fifo);
		if (ret < 0)
			return IRQ_NONE;

		keys = false;
		for (i = 0; i < variant->num_normal_data; i++)
			keys |= stmpe_keypad_report(keypad, fifo[i]);

		if (!keys)
			break;
	}

	return IRQ_HANDLED;
}

static int stmpe_keypad_altfunc_init(struct stmpe_keypad *keypad)
{
	const struct stmpe_keypad_variant *variant = keypad->variant;
	unsigned int col_gpios = variant->col_gpios;
	unsigned int row_gpios = variant->row_gpios;
	struct stmpe *stmpe = keypad->stmpe;
	u8 pureg = stmpe->regs[STMPE_IDX_GPPUR_LSB];
	unsigned int pins = 0;
	unsigned int pu_pins = 0;
	int ret;
	int i;

	/*
	 * Figure out which pins need to be set to the keypad alternate
	 * function.
	 *
	 * {cols,rows}_gpios are bitmasks of which pins on the chip can be used
	 * for the keypad.
	 *
	 * keypad->{cols,rows} are a bitmask of which pins (of the ones useable
	 * for the keypad) are used on the board.
	 */

	for (i = 0; i < variant->max_cols; i++) {
		int num = __ffs(col_gpios);

		if (keypad->cols & (1 << i)) {
			pins |= 1 << num;
			pu_pins |= 1 << num;
		}

		col_gpios &= ~(1 << num);
	}

	for (i = 0; i < variant->max_rows; i++) {
		int num = __ffs(row_gpios);

		if (keypad->rows & (1 << i))
			pins |= 1 << num;

		row_gpios &= ~(1 << num);
	}

	ret = stmpe_set_altfunc(stmpe, pins, STMPE_BLOCK_KEYPAD);
	if (ret)
		return ret;

	/*
	 * On STMPE24xx, set pin bias to pull-up on all keypad input
	 * pins (columns), this incidentally happen to be maximum 8 pins
	 * and placed at GPIO0-7 so only the LSB of the pull up register
	 * ever needs to be written.
	 */
	if (variant->set_pullup) {
		u8 val;

		ret = stmpe_reg_read(stmpe, pureg);
		if (ret)
			return ret;

		/* Do not touch unused pins, may be used for GPIO */
		val = ret & ~pu_pins;
		val |= pu_pins;

		ret = stmpe_reg_write(stmpe, pureg, val);
	}

	return 0;
}

static int stmpe1801_keypad_kpc_init(struct stmpe_keypad *keypad)
{
	struct stmpe *stmpe = keypad->stmpe;
	int ret;

	ret = stmpe_reg_write(stmpe, STMPE1801_KPC_ROW, keypad->rows);
	if (ret < 0)
		return ret;

	ret = stmpe_reg_write(stmpe, STMPE1801_KPC_COL_LOW, keypad->cols);
	if (ret < 0)
		return ret;

	ret = stmpe_reg_write(stmpe, STMPE1801_KPC_COL_HIGH, 0);
	if (ret < 0)
		return ret;

	ret = stmpe_set_bits(stmpe, STMPE1801_KPC_CTRL_LOW,
			     STMPE1801_KPC_CTRL_LOW_SCAN_COUNT,
			     keypad->scan_count << 4);
	if (ret < 0)
		return ret;

	ret = stmpe_set_bits(stmpe, STMPE1801_KPC_CTRL_MID,
			     STMPE1801_KPC_CTRL_MID_SCAN |
			     STMPE1801_KPC_CTRL_MID_DEBOUNCE,
			     STMPE1801_KPC_CTRL_MID_SCAN |
			     (keypad->debounce_ms << 1));
	if (ret < 0)
		return ret;

	return stmpe_reg_write(stmpe, STMPE1801_KPC_CMD,
			       STMPE1801_KPC_CMD_SCAN);
}

static int stmpe_keypad_chip_init(struct stmpe_keypad *keypad)
{
	const struct stmpe_keypad_variant *variant = keypad->variant;
	struct stmpe *stmpe = keypad->stmpe;
	int ret;

	if (keypad->debounce_ms > STMPE_KEYPAD_MAX_DEBOUNCE)
		return -EINVAL;

	if (keypad->scan_count > STMPE_KEYPAD_MAX_SCAN_COUNT)
		return -EINVAL;

	ret = stmpe_enable(stmpe, STMPE_BLOCK_KEYPAD);
	if (ret < 0)
		return ret;

	ret = stmpe_keypad_altfunc_init(keypad);
	if (ret < 0)
		return ret;

	if (stmpe_keypad_is_1801(keypad))
		return stmpe1801_keypad_kpc_init(keypad);

	ret = stmpe_reg_write(stmpe, STMPE_KPC_COL, keypad->cols);
	if (ret < 0)
		return ret;

	ret = stmpe_reg_write(stmpe, STMPE_KPC_ROW_LSB, keypad->rows);
	if (ret < 0)
		return ret;

	if (variant->max_rows > 8) {
		ret = stmpe_set_bits(stmpe, STMPE_KPC_ROW_MSB,
				     STMPE_KPC_ROW_MSB_ROWS,
				     keypad->rows >> 8);
		if (ret < 0)
			return ret;
	}

	ret = stmpe_set_bits(stmpe, STMPE_KPC_CTRL_MSB,
			     STMPE_KPC_CTRL_MSB_SCAN_COUNT,
			     keypad->scan_count << 4);
	if (ret < 0)
		return ret;

	return stmpe_set_bits(stmpe, STMPE_KPC_CTRL_LSB,
			      STMPE_KPC_CTRL_LSB_SCAN |
			      STMPE_KPC_CTRL_LSB_DEBOUNCE,
			      STMPE_KPC_CTRL_LSB_SCAN |
			      (keypad->debounce_ms << 1));
}

static void stmpe_keypad_fill_used_pins(struct stmpe_keypad *keypad,
					u32 used_rows, u32 used_cols)
{
	int row, col;

	for (row = 0; row < used_rows; row++) {
		for (col = 0; col < used_cols; col++) {
			int code = MATRIX_SCAN_CODE(row, col,
						    STMPE_KEYPAD_ROW_SHIFT);
			if (keypad->keymap[code] != KEY_RESERVED) {
				keypad->rows |= 1 << row;
				keypad->cols |= 1 << col;
			}
		}
	}
}

/* The backlight stays off while the lid covers the keypad */
static int stmpe_keypad_led_apply(struct stmpe_keypad *keypad)
{
	bool enable = keypad->led_on && !READ_ONCE(keypad->lid_closed);
	int ret;

	lockdep_assert_held(&keypad->led_lock);

	if (enable == keypad->led_enabled)
		return 0;

	if (enable)
		ret = regulator_enable(keypad->led_supply);
	else
		ret = regulator_disable(keypad->led_supply);
	if (ret)
		return ret;

	keypad->led_enabled = enable;

	return 0;
}

static int stmpe_keypad_led_set(struct led_classdev *led,
				enum led_brightness brightness)
{
	struct stmpe_keypad *keypad =
		container_of(led, struct stmpe_keypad, led);
	int ret;

	mutex_lock(&keypad->led_lock);
	keypad->led_on = brightness != LED_OFF;
	ret = stmpe_keypad_led_apply(keypad);
	mutex_unlock(&keypad->led_lock);

	return ret;
}

static void stmpe_keypad_lid_work(struct work_struct *work)
{
	struct stmpe_keypad *keypad =
		container_of(work, struct stmpe_keypad, lid_work);
	int ret;

	mutex_lock(&keypad->led_lock);
	ret = stmpe_keypad_led_apply(keypad);
	mutex_unlock(&keypad->led_lock);

	if (ret)
		dev_err(keypad->led.dev,
			"failed to switch the backlight: %d\n", ret);
}

static void stmpe_keypad_lid_event(struct input_handle *handle,
				   unsigned int type, unsigned int code,
				   int value)
{
	struct stmpe_keypad *keypad = handle->private;

	if (type != EV_SW || code != SW_LID)
		return;

	WRITE_ONCE(keypad->lid_closed, !!value);
	queue_work(system_freezable_wq, &keypad->lid_work);
}

static int stmpe_keypad_lid_connect(struct input_handler *handler,
				    struct input_dev *dev,
				    const struct input_device_id *id)
{
	struct stmpe_keypad *keypad = handler->private;
	struct input_handle *handle;
	int ret;

	handle = kzalloc(sizeof(*handle), GFP_KERNEL);
	if (!handle)
		return -ENOMEM;

	handle->dev = dev;
	handle->handler = handler;
	handle->name = "stmpe_keypad_lid";
	handle->private = keypad;

	ret = input_register_handle(handle);
	if (ret)
		goto err_free;

	ret = input_open_device(handle);
	if (ret)
		goto err_unregister;

	WRITE_ONCE(keypad->lid_closed, test_bit(SW_LID, dev->sw));
	queue_work(system_freezable_wq, &keypad->lid_work);

	return 0;

err_unregister:
	input_unregister_handle(handle);
err_free:
	kfree(handle);
	return ret;
}

static void stmpe_keypad_lid_disconnect(struct input_handle *handle)
{
	input_close_device(handle);
	input_unregister_handle(handle);
	kfree(handle);
}

static const struct input_device_id stmpe_keypad_lid_ids[] = {
	{
		.flags = INPUT_DEVICE_ID_MATCH_EVBIT |
			 INPUT_DEVICE_ID_MATCH_SWBIT,
		.evbit = { BIT_MASK(EV_SW) },
		.swbit = { [BIT_WORD(SW_LID)] = BIT_MASK(SW_LID) },
	},
	{ },
};

static void stmpe_keypad_lid_unregister(void *data)
{
	struct stmpe_keypad *keypad = data;

	input_unregister_handler(&keypad->lid_handler);
	cancel_work_sync(&keypad->lid_work);
}

/* Runs after the LED and the lid handler are gone */
static void stmpe_keypad_led_release(void *data)
{
	struct stmpe_keypad *keypad = data;

	if (keypad->led_enabled)
		regulator_disable(keypad->led_supply);
}

static int stmpe_keypad_led_init(struct stmpe_keypad *keypad,
				 struct device *dev)
{
	int ret;

	keypad->led_supply = devm_regulator_get_optional(dev, "led");
	if (IS_ERR(keypad->led_supply)) {
		ret = PTR_ERR(keypad->led_supply);
		return ret == -ENODEV ? 0 : ret;
	}

	mutex_init(&keypad->led_lock);
	INIT_WORK(&keypad->lid_work, stmpe_keypad_lid_work);

	ret = devm_add_action_or_reset(dev, stmpe_keypad_led_release, keypad);
	if (ret)
		return ret;

	keypad->led.name = "button-backlight";
	of_property_read_string(dev->of_node, "st,led-label",
				&keypad->led.name);
	keypad->led.max_brightness = 1;
	keypad->led.brightness_set_blocking = stmpe_keypad_led_set;

	ret = devm_led_classdev_register(dev, &keypad->led);
	if (ret)
		return ret;

	keypad->lid_handler.event = stmpe_keypad_lid_event;
	keypad->lid_handler.connect = stmpe_keypad_lid_connect;
	keypad->lid_handler.disconnect = stmpe_keypad_lid_disconnect;
	keypad->lid_handler.name = "stmpe_keypad_lid";
	keypad->lid_handler.id_table = stmpe_keypad_lid_ids;
	keypad->lid_handler.private = keypad;

	ret = input_register_handler(&keypad->lid_handler);
	if (ret)
		return ret;

	return devm_add_action_or_reset(dev, stmpe_keypad_lid_unregister,
					keypad);
}

static int stmpe_keypad_probe(struct platform_device *pdev)
{
	struct stmpe *stmpe = dev_get_drvdata(pdev->dev.parent);
	struct device_node *np = pdev->dev.of_node;
	struct stmpe_keypad *keypad;
	struct input_dev *input;
	u32 rows;
	u32 cols;
	int error;
	int irq;

	irq = platform_get_irq(pdev, 0);
	if (irq < 0)
		return irq;

	keypad = devm_kzalloc(&pdev->dev, sizeof(struct stmpe_keypad),
			      GFP_KERNEL);
	if (!keypad)
		return -ENOMEM;

	keypad->stmpe = stmpe;
	keypad->variant = &stmpe_keypad_variants[stmpe->partnum];

	of_property_read_u32(np, "debounce-interval", &keypad->debounce_ms);
	of_property_read_u32(np, "st,scan-count", &keypad->scan_count);
	keypad->no_autorepeat = of_property_read_bool(np, "st,no-autorepeat");

	error = stmpe_keypad_led_init(keypad, &pdev->dev);
	if (error) {
		if (error != -EPROBE_DEFER)
			dev_err(&pdev->dev,
				"failed to set up the backlight: %d\n", error);
		return error;
	}

	input = devm_input_allocate_device(&pdev->dev);
	if (!input)
		return -ENOMEM;

	input->name = "STMPE keypad";
	input->id.bustype = BUS_I2C;
	input->dev.parent = &pdev->dev;

	error = matrix_keypad_parse_properties(&pdev->dev, &rows, &cols);
	if (error)
		return error;

	error = matrix_keypad_build_keymap(NULL, NULL, rows, cols,
					   keypad->keymap, input);
	if (error)
		return error;

	input_set_capability(input, EV_MSC, MSC_SCAN);
	if (!keypad->no_autorepeat)
		__set_bit(EV_REP, input->evbit);

	stmpe_keypad_fill_used_pins(keypad, rows, cols);

	keypad->input = input;

	error = stmpe_keypad_chip_init(keypad);
	if (error < 0)
		return error;

	error = devm_request_threaded_irq(&pdev->dev, irq,
					  NULL, stmpe_keypad_irq,
					  IRQF_ONESHOT, "stmpe-keypad", keypad);
	if (error) {
		dev_err(&pdev->dev, "unable to get irq: %d\n", error);
		return error;
	}

	error = input_register_device(input);
	if (error) {
		dev_err(&pdev->dev,
			"unable to register input device: %d\n", error);
		return error;
	}

	platform_set_drvdata(pdev, keypad);

	return 0;
}

static int stmpe_keypad_remove(struct platform_device *pdev)
{
	struct stmpe_keypad *keypad = platform_get_drvdata(pdev);

	if (stmpe_keypad_is_1801(keypad))
		stmpe_reg_write(keypad->stmpe, STMPE1801_KPC_CMD, 0);

	stmpe_disable(keypad->stmpe, STMPE_BLOCK_KEYPAD);

	return 0;
}

static struct platform_driver stmpe_keypad_driver = {
	.driver.name	= "stmpe-keypad",
	.driver.owner	= THIS_MODULE,
	.probe		= stmpe_keypad_probe,
	.remove		= stmpe_keypad_remove,
};
module_platform_driver(stmpe_keypad_driver);

MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("STMPExxxx keypad driver");
MODULE_AUTHOR("Rabin Vincent <rabin.vincent@stericsson.com>");
