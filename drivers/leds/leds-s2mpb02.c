// SPDX-License-Identifier: GPL-2.0-only
/*
 * Samsung S2MPB02 flash LED driver
 *
 * The flash and the torch are two current ranges of the same LED. The second
 * channel drives the iris IR LED: it is gated by the IRIS_EN GPIO and fires
 * pulses of the programmed width and delay, so only its current and timing are
 * set here.
 */

#include <linux/leds.h>
#include <linux/leds-s2mpb02.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>

#define S2MPB02_REG_FLED_CTRL1		0x12
#define S2MPB02_REG_FLED_CUR1		0x14
#define S2MPB02_REG_FLED_TIME1		0x15
#define S2MPB02_REG_FLED_CTRL2		0x13
#define S2MPB02_REG_FLED_CUR2		0x16
#define S2MPB02_REG_FLED_TIME2		0x17
#define S2MPB02_REG_FLED_IRON1		0x18
#define S2MPB02_REG_FLED_IRON2		0x19
#define S2MPB02_REG_FLED_IRD1		0x1a
#define S2MPB02_REG_FLED_IRD2		0x1b

/* IR channel setup of the stock kernel: GPIO controlled, max time off */
#define S2MPB02_IR_CTRL2_INIT		0x38
#define S2MPB02_IR_TIME2_INIT		0x34
#define S2MPB02_IR_CUR_LOW_BITS		0x0f
#define S2MPB02_IR_IRON2_RSVD		0x0b
#define S2MPB02_IR_IRD2_RSVD		0x2c
#define S2MPB02_IR_TIMING_MAX		0x3ff
#define S2MPB02_IR_CURRENT_DEFAULT	5
#define S2MPB02_IR_PULSE_WIDTH_DEFAULT	240

#define S2MPB02_FLED_ENABLE		BIT(7)
#define S2MPB02_FLED_TORCH_MODE		BIT(6)
#define S2MPB02_FLED_MODE_MASK		GENMASK(7, 6)
#define S2MPB02_FLED_LV_SEL_MASK	GENMASK(2, 0)
#define S2MPB02_FLED_LV_SEL_3P1V	2

#define S2MPB02_FLED_FLASH_MASK		GENMASK(7, 4)
#define S2MPB02_FLED_FLASH_SHIFT	4
#define S2MPB02_FLED_TORCH_MASK		GENMASK(3, 0)

#define S2MPB02_FLASH_TIMEOUT_500MS	7
#define S2MPB02_TORCH_TIMEOUT_16S	15

struct s2mpb02_led {
	struct led_classdev torch;
	struct regmap *regmap;
	struct mutex lock;
};

static struct s2mpb02_led *s2mpb02_led;

static int s2mpb02_led_set(struct s2mpb02_led *led, int mode, int current_sel)
{
	unsigned int ctrl = S2MPB02_FLED_ENABLE;
	int ret;

	mutex_lock(&led->lock);

	if (!current_sel) {
		ret = regmap_update_bits(led->regmap, S2MPB02_REG_FLED_CTRL1,
					 S2MPB02_FLED_MODE_MASK, 0);
		goto out;
	}

	if (mode == S2MPB02_TORCH_LED_1) {
		ctrl |= S2MPB02_FLED_TORCH_MODE;
		current_sel = min(current_sel, S2MPB02_TORCH_OUT_I_MAX);
		ret = regmap_update_bits(led->regmap, S2MPB02_REG_FLED_CUR1,
					 S2MPB02_FLED_TORCH_MASK, current_sel);
	} else {
		current_sel = min(current_sel, S2MPB02_FLASH_OUT_I_MAX);
		ret = regmap_update_bits(led->regmap, S2MPB02_REG_FLED_CUR1,
					 S2MPB02_FLED_FLASH_MASK,
					 current_sel << S2MPB02_FLED_FLASH_SHIFT);
	}
	if (ret)
		goto out;

	ret = regmap_update_bits(led->regmap, S2MPB02_REG_FLED_CTRL1,
				 S2MPB02_FLED_MODE_MASK, ctrl);
out:
	mutex_unlock(&led->lock);
	return ret;
}

int s2mpb02_led_en(int mode, int onoff, enum s2mpb02_led_turn_way turn_way)
{
	if (!s2mpb02_led)
		return -ENODEV;

	if (mode < 0 || mode >= S2MPB02_LED_MAX || onoff < 0 ||
	    turn_way != S2MPB02_LED_TURN_WAY_I2C)
		return -EINVAL;

	return s2mpb02_led_set(s2mpb02_led, mode, onoff);
}
EXPORT_SYMBOL_GPL(s2mpb02_led_en);

static int s2mpb02_ir_write_timing(u8 reg1, u8 reg2, u8 rsvd, int value)
{
	u8 regs[2];

	if (!s2mpb02_led)
		return -ENODEV;

	value = clamp(value, 0, S2MPB02_IR_TIMING_MAX);
	regs[0] = value >> 2;
	regs[1] = (value & 0x3) << 6 | rsvd;
	return regmap_bulk_write(s2mpb02_led->regmap, reg1, regs, 2);
}

int s2mpb02_ir_led_current(int value)
{
	if (!s2mpb02_led)
		return -ENODEV;

	value = clamp(value, 1, S2MPB02_IR_CURRENT_MAX);
	return regmap_write(s2mpb02_led->regmap, S2MPB02_REG_FLED_CUR2,
			    (value - 1) << 4 | S2MPB02_IR_CUR_LOW_BITS);
}
EXPORT_SYMBOL_GPL(s2mpb02_ir_led_current);

int s2mpb02_ir_led_pulse_width(int value)
{
	return s2mpb02_ir_write_timing(S2MPB02_REG_FLED_IRON1,
				       S2MPB02_REG_FLED_IRON2,
				       S2MPB02_IR_IRON2_RSVD, value);
}
EXPORT_SYMBOL_GPL(s2mpb02_ir_led_pulse_width);

int s2mpb02_ir_led_pulse_delay(int value)
{
	return s2mpb02_ir_write_timing(S2MPB02_REG_FLED_IRD1,
				       S2MPB02_REG_FLED_IRD2,
				       S2MPB02_IR_IRD2_RSVD, value);
}
EXPORT_SYMBOL_GPL(s2mpb02_ir_led_pulse_delay);

static int s2mpb02_ir_led_init(struct s2mpb02_led *led)
{
	int ret;

	ret = regmap_write(led->regmap, S2MPB02_REG_FLED_CTRL2,
			   S2MPB02_IR_CTRL2_INIT);
	if (ret)
		return ret;
	ret = regmap_write(led->regmap, S2MPB02_REG_FLED_TIME2,
			   S2MPB02_IR_TIME2_INIT);
	if (ret)
		return ret;
	ret = s2mpb02_ir_led_current(S2MPB02_IR_CURRENT_DEFAULT);
	if (ret)
		return ret;
	ret = s2mpb02_ir_led_pulse_width(S2MPB02_IR_PULSE_WIDTH_DEFAULT);
	if (ret)
		return ret;
	return s2mpb02_ir_led_pulse_delay(0);
}

static int s2mpb02_torch_brightness_set(struct led_classdev *cdev,
					enum led_brightness brightness)
{
	struct s2mpb02_led *led = container_of(cdev, struct s2mpb02_led, torch);

	return s2mpb02_led_set(led, S2MPB02_TORCH_LED_1, brightness);
}

static int s2mpb02_led_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct s2mpb02_led *led;
	int ret;

	led = devm_kzalloc(dev, sizeof(*led), GFP_KERNEL);
	if (!led)
		return -ENOMEM;

	led->regmap = dev_get_regmap(dev->parent, NULL);
	if (!led->regmap)
		return -ENODEV;

	mutex_init(&led->lock);

	ret = regmap_update_bits(led->regmap, S2MPB02_REG_FLED_CTRL1,
				 S2MPB02_FLED_MODE_MASK |
				 S2MPB02_FLED_LV_SEL_MASK,
				 S2MPB02_FLED_LV_SEL_3P1V);
	if (ret)
		return ret;

	ret = regmap_write(led->regmap, S2MPB02_REG_FLED_TIME1,
			   S2MPB02_FLASH_TIMEOUT_500MS <<
			   S2MPB02_FLED_FLASH_SHIFT |
			   S2MPB02_TORCH_TIMEOUT_16S);
	if (ret)
		return ret;

	led->torch.name = "torch-sec1";
	led->torch.max_brightness = S2MPB02_TORCH_OUT_I_MAX;
	led->torch.brightness_set_blocking = s2mpb02_torch_brightness_set;
	ret = devm_led_classdev_register(dev, &led->torch);
	if (ret)
		return ret;

	s2mpb02_led = led;

	ret = s2mpb02_ir_led_init(led);
	if (ret)
		dev_err(dev, "IR LED setup failed: %d\n", ret);

	return 0;
}

static const struct of_device_id s2mpb02_led_of_match[] = {
	{ .compatible = "samsung,s2mpb02-led" },
	{ }
};

static struct platform_driver s2mpb02_led_driver = {
	.probe = s2mpb02_led_probe,
	.driver = {
		.name = "s2mpb02-led",
		.of_match_table = s2mpb02_led_of_match,
		.suppress_bind_attrs = true,
	},
};
builtin_platform_driver(s2mpb02_led_driver);
