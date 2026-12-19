// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Bluetooth Broadcom GPIO and Low Power Mode control
 *
 *  Copyright (C) 2011 Samsung Electronics Co., Ltd.
 *  Copyright (C) 2011 Google, Inc.
 */

#include <linux/kernel.h>
#include <linux/gpio.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/of_gpio.h>
#include <linux/platform_device.h>
#include <linux/rfkill.h>

struct bcm4359_bt {
	struct rfkill *rfkill;
	int gpio_bt_en;
};

static int bcm4359_bt_rfkill_set_power(void *data, bool blocked)
{
	struct bcm4359_bt *bt = data;

	pr_info("[BT] Bluetooth Power %s\n", blocked ? "Off" : "On");
	gpio_set_value_cansleep(bt->gpio_bt_en, !blocked);

	return 0;
}

static const struct rfkill_ops bcm4359_bt_rfkill_ops = {
	.set_block = bcm4359_bt_rfkill_set_power,
};

static int bcm4359_bluetooth_probe(struct platform_device *pdev)
{
	struct bcm4359_bt *bt;
	int rc;

	bt = devm_kzalloc(&pdev->dev, sizeof(*bt), GFP_KERNEL);
	if (!bt)
		return -ENOMEM;

	bt->gpio_bt_en = of_get_named_gpio(pdev->dev.of_node,
					   "bcm,bt-reset-gpio", 0);
	if (bt->gpio_bt_en < 0) {
		dev_err(&pdev->dev, "bt-reset-gpio not provided in device tree\n");
		return bt->gpio_bt_en;
	}

	rc = devm_gpio_request_one(&pdev->dev, bt->gpio_bt_en,
				   GPIOF_OUT_INIT_LOW, "bcm4359_bten_gpio");
	if (rc) {
		dev_err(&pdev->dev, "failed to request BT_EN gpio %d: %d\n",
			bt->gpio_bt_en, rc);
		return rc;
	}

	bt->rfkill = rfkill_alloc("bcm4359 Bluetooth", &pdev->dev,
				  RFKILL_TYPE_BLUETOOTH,
				  &bcm4359_bt_rfkill_ops, bt);
	if (!bt->rfkill)
		return -ENOMEM;

	rfkill_init_sw_state(bt->rfkill, true);

	rc = rfkill_register(bt->rfkill);
	if (rc) {
		dev_err(&pdev->dev, "rfkill register failed: %d\n", rc);
		rfkill_destroy(bt->rfkill);
		return rc;
	}

	platform_set_drvdata(pdev, bt);

	return 0;
}

static int bcm4359_bluetooth_remove(struct platform_device *pdev)
{
	struct bcm4359_bt *bt = platform_get_drvdata(pdev);

	rfkill_unregister(bt->rfkill);
	rfkill_destroy(bt->rfkill);

	return 0;
}

static const struct of_device_id bt_dt_match_table[] = {
	{ .compatible = "bcm,btdriver" },
	{}
};

static struct platform_driver bcm4359_bluetooth_platform_driver = {
	.probe = bcm4359_bluetooth_probe,
	.remove = bcm4359_bluetooth_remove,
	.driver = {
		.name = "bcm4359_bluetooth",
		.of_match_table = bt_dt_match_table,
	},
};
module_platform_driver(bcm4359_bluetooth_platform_driver);

MODULE_ALIAS("platform:bcm4359");
MODULE_DESCRIPTION("bcm4359_bluetooth");
MODULE_LICENSE("GPL");
