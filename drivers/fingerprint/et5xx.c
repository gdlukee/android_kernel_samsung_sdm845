// SPDX-License-Identifier: GPL-2.0-only
/*
 * Egis ET5xx fingerprint sensor, driven by a trusted application
 *
 * The SPI controller and its pins belong to the secure world, and touching them
 * from here resets the device. Only power and the interrupt are left for the
 * kernel.
 *
 * Based on Samsung's et5xx-spi.c:
 * Copyright (C) 2016 Samsung Electronics. All rights reserved.
 */

#include <linux/delay.h>
#include <linux/device.h>
#include <linux/gpio/consumer.h>
#include <linux/interrupt.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/msm-bus.h>
#include <linux/msm-bus-board.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/pinctrl/consumer.h>
#include <linux/platform_device.h>
#include <linux/pm_qos.h>
#include <linux/pm_wakeup.h>
#include <linux/poll.h>
#include <linux/uaccess.h>

#define ET5XX_IOC_MAGIC		'k'

/* Opcodes, as used by Samsung's libbauthserver */
#define ET5XX_SENSOR_RESET	0x04
#define ET5XX_POWER_CONTROL	0x05
#define ET5XX_SET_SPI_CLOCK	0x06
#define ET5XX_RESET_SET		0x07
#define ET5XX_DISABLE_SPI_CLOCK	0x10
#define ET5XX_CPU_SPEEDUP	0x11
#define ET5XX_SET_SENSOR_TYPE	0x14
#define ET5XX_SET_LOCKSCREEN	0x16
#define ET5XX_SET_WAKEUP_SIGNAL	0x17
#define ET5XX_POWER_CONTROL_2	0x18
#define ET5XX_SENSOR_ORIENT	0x19
#define ET5XX_SPI_VALUE		0x1a
#define ET5XX_RESERVED_1	0x1b
#define ET5XX_RESERVED_2	0x1c
#define ET5XX_INT_INIT		0xa4
#define ET5XX_INT_CLOSE		0xa5
#define ET5XX_INT_ABORT		0xa8

#define ET5XX_TYPE_OUT_OF_ORDER	-2
#define ET5XX_TYPE_UNKNOWN	-1
#define ET5XX_TYPE_FAILED	0
#define ET5XX_TYPE_MAX		6

#define ET5XX_SIGNAL_WAKE_MS	1000

/* 1296 MHz DDR */
#define ET5XX_BOOST_IB		(1296ULL * 1000 * 1000 * 4)

struct et5xx_ioc_transfer {
	u64 tx_buf;
	u64 rx_buf;
	u32 len;
	u32 speed_hz;
	u16 delay_usecs;
	u8 bits_per_word;
	u8 cs_change;
	u8 opcode;
	u8 pad[3];
};

struct et5xx {
	struct device *dev;
	struct miscdevice misc;
	struct mutex lock;
	wait_queue_head_t wait;

	struct gpio_desc *sleep_gpio;
	struct gpio_desc *ldo_gpio;
	struct gpio_desc *drdy_gpio;
	struct pinctrl *pinctrl;
	struct pinctrl_state *pins_on;
	struct pinctrl_state *pins_off;
	const char *chip_id;
	u32 orient;

	int irq;
	bool irq_requested;
	atomic_t finger_on;

	/* Held while the trusted application uses the SPI bus */
	struct wakeup_source *spi_ws;
	struct wakeup_source *signal_ws;
	struct pm_qos_request pm_qos;
	u32 bus_client;
	bool boosted;

	unsigned int users;
	int type;
};

static struct msm_bus_vectors et5xx_bus_idle[] = {
	{
		.src = MSM_BUS_MASTER_AMPSS_M0,
		.dst = MSM_BUS_SLAVE_EBI_CH0,
	},
};

static struct msm_bus_vectors et5xx_bus_boost[] = {
	{
		.src = MSM_BUS_MASTER_AMPSS_M0,
		.dst = MSM_BUS_SLAVE_EBI_CH0,
		.ib = ET5XX_BOOST_IB,
	},
};

static struct msm_bus_paths et5xx_bus_usecases[] = {
	{ ARRAY_SIZE(et5xx_bus_idle), et5xx_bus_idle },
	{ ARRAY_SIZE(et5xx_bus_boost), et5xx_bus_boost },
};

static struct msm_bus_scale_pdata et5xx_bus_pdata = {
	.usecase = et5xx_bus_usecases,
	.num_usecases = ARRAY_SIZE(et5xx_bus_usecases),
	.name = "et5xx",
};

static irqreturn_t et5xx_irq(int irq, void *data)
{
	struct et5xx *et = data;

	/* Level triggered; userspace sets the interrupt up again */
	disable_irq_nosync(irq);
	atomic_set(&et->finger_on, 1);
	__pm_wakeup_event(et->signal_ws, ET5XX_SIGNAL_WAKE_MS);
	wake_up_interruptible(&et->wait);

	return IRQ_HANDLED;
}

static int et5xx_irq_init(struct et5xx *et, unsigned long flags)
{
	int ret;

	if (et->irq_requested)
		return 0;

	atomic_set(&et->finger_on, 0);
	ret = request_irq(et->irq, et5xx_irq, flags & IRQF_TRIGGER_MASK,
			  "et5xx", et);
	if (ret) {
		dev_err(et->dev, "failed to request the interrupt: %d\n", ret);
		return ret;
	}
	enable_irq_wake(et->irq);
	et->irq_requested = true;

	return 0;
}

static void et5xx_irq_free(struct et5xx *et)
{
	if (et->irq_requested) {
		disable_irq_wake(et->irq);
		free_irq(et->irq, et);
		et->irq_requested = false;
	}
	atomic_set(&et->finger_on, 0);
}

static void et5xx_power(struct et5xx *et, bool on)
{
	if (on) {
		gpiod_set_value_cansleep(et->ldo_gpio, 1);
		usleep_range(1100, 1150);
		gpiod_set_value_cansleep(et->sleep_gpio, 1);
		pinctrl_select_state(et->pinctrl, et->pins_on);
		usleep_range(10000, 10050);
	} else {
		pinctrl_select_state(et->pinctrl, et->pins_off);
		gpiod_set_value_cansleep(et->sleep_gpio, 0);
		gpiod_set_value_cansleep(et->ldo_gpio, 0);
	}
}

static void et5xx_reset(struct et5xx *et)
{
	gpiod_set_value_cansleep(et->sleep_gpio, 0);
	usleep_range(1050, 1100);
	gpiod_set_value_cansleep(et->sleep_gpio, 1);
}

static void et5xx_boost(struct et5xx *et, bool on)
{
	if (et->boosted == on)
		return;

	pm_qos_update_request(&et->pm_qos, on ? 0 : PM_QOS_DEFAULT_VALUE);
	if (et->bus_client)
		msm_bus_scale_client_update_request(et->bus_client, on);
	et->boosted = on;
}

static int et5xx_set_type(struct et5xx *et, int type)
{
	if (type < ET5XX_TYPE_OUT_OF_ORDER || type > ET5XX_TYPE_MAX) {
		et->type = ET5XX_TYPE_UNKNOWN;
		return 0;
	}

	if (type != ET5XX_TYPE_OUT_OF_ORDER || et->type != ET5XX_TYPE_FAILED)
		et->type = type;
	dev_info(et->dev, "sensor type %d\n", et->type);

	return 0;
}

static long et5xx_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	struct et5xx *et = container_of(file->private_data, struct et5xx, misc);
	struct et5xx_ioc_transfer xfer;
	int ret = 0;

	if (_IOC_TYPE(cmd) != ET5XX_IOC_MAGIC || _IOC_NR(cmd) != 0 ||
	    _IOC_DIR(cmd) != _IOC_WRITE)
		return -ENOTTY;
	if (!_IOC_SIZE(cmd) || _IOC_SIZE(cmd) % sizeof(xfer))
		return -EINVAL;
	if (copy_from_user(&xfer, (void __user *)arg, sizeof(xfer)))
		return -EFAULT;

	mutex_lock(&et->lock);

	switch (xfer.opcode) {
	case ET5XX_SENSOR_RESET:
		et5xx_reset(et);
		break;
	case ET5XX_POWER_CONTROL:
	case ET5XX_POWER_CONTROL_2:
		if (xfer.len <= 1)
			et5xx_power(et, xfer.len);
		break;
	case ET5XX_SET_SPI_CLOCK:
		__pm_stay_awake(et->spi_ws);
		break;
	case ET5XX_DISABLE_SPI_CLOCK:
		__pm_relax(et->spi_ws);
		break;
	case ET5XX_CPU_SPEEDUP:
		et5xx_boost(et, xfer.len);
		break;
	case ET5XX_SET_SENSOR_TYPE:
		ret = et5xx_set_type(et, xfer.len);
		break;
	case ET5XX_SENSOR_ORIENT:
		ret = put_user((u8)et->orient, (u8 __user *)xfer.rx_buf);
		break;
	case ET5XX_INT_INIT:
		ret = et5xx_irq_init(et, xfer.pad[0]);
		break;
	case ET5XX_INT_CLOSE:
		et5xx_irq_free(et);
		break;
	case ET5XX_INT_ABORT:
		wake_up_interruptible(&et->wait);
		break;
	case ET5XX_RESET_SET:
	case ET5XX_SET_LOCKSCREEN:
	case ET5XX_SET_WAKEUP_SIGNAL:
	case ET5XX_SPI_VALUE:
	case ET5XX_RESERVED_1:
	case ET5XX_RESERVED_2:
		break;
	default:
		dev_warn(et->dev, "unsupported opcode 0x%x\n", xfer.opcode);
		ret = -EINVAL;
		break;
	}

	mutex_unlock(&et->lock);

	return ret;
}

static __poll_t et5xx_poll(struct file *file, struct poll_table_struct *wait)
{
	struct et5xx *et = container_of(file->private_data, struct et5xx, misc);

	poll_wait(file, &et->wait, wait);

	return atomic_xchg(&et->finger_on, 0) ? EPOLLIN | EPOLLRDNORM : 0;
}

static int et5xx_open(struct inode *inode, struct file *file)
{
	struct et5xx *et = container_of(file->private_data, struct et5xx, misc);

	mutex_lock(&et->lock);
	et->users++;
	mutex_unlock(&et->lock);

	return nonseekable_open(inode, file);
}

static int et5xx_release(struct inode *inode, struct file *file)
{
	struct et5xx *et = container_of(file->private_data, struct et5xx, misc);

	mutex_lock(&et->lock);
	if (!--et->users) {
		et5xx_irq_free(et);
		et5xx_boost(et, false);
		__pm_relax(et->spi_ws);
	}
	mutex_unlock(&et->lock);

	return 0;
}

static const struct file_operations et5xx_fops = {
	.owner = THIS_MODULE,
	.open = et5xx_open,
	.release = et5xx_release,
	.unlocked_ioctl = et5xx_ioctl,
	.poll = et5xx_poll,
	.llseek = no_llseek,
};

static ssize_t name_show(struct device *dev, struct device_attribute *attr,
			 char *buf)
{
	struct et5xx *et = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%s\n", et->chip_id);
}
static DEVICE_ATTR_RO(name);

static ssize_t vendor_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "EGISTEC\n");
}
static DEVICE_ATTR_RO(vendor);

static ssize_t type_check_show(struct device *dev,
			       struct device_attribute *attr, char *buf)
{
	struct et5xx *et = dev_get_drvdata(dev);

	return scnprintf(buf, PAGE_SIZE, "%d\n", et->type);
}
static DEVICE_ATTR_RO(type_check);

/* The sensor detects fingers on its own */
static ssize_t adm_show(struct device *dev, struct device_attribute *attr,
			char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "1\n");
}
static DEVICE_ATTR_RO(adm);

static struct attribute *et5xx_attrs[] = {
	&dev_attr_name.attr,
	&dev_attr_vendor.attr,
	&dev_attr_type_check.attr,
	&dev_attr_adm.attr,
	NULL,
};
ATTRIBUTE_GROUPS(et5xx);

static struct class *et5xx_class;

static int et5xx_get_resources(struct et5xx *et)
{
	struct device *dev = et->dev;

	et->ldo_gpio = devm_gpiod_get_optional(dev, "ldo", GPIOD_OUT_LOW);
	if (IS_ERR(et->ldo_gpio))
		return PTR_ERR(et->ldo_gpio);

	et->sleep_gpio = devm_gpiod_get(dev, "sleep", GPIOD_OUT_LOW);
	if (IS_ERR(et->sleep_gpio))
		return PTR_ERR(et->sleep_gpio);

	et->drdy_gpio = devm_gpiod_get(dev, "drdy", GPIOD_IN);
	if (IS_ERR(et->drdy_gpio))
		return PTR_ERR(et->drdy_gpio);

	et->irq = gpiod_to_irq(et->drdy_gpio);
	if (et->irq < 0)
		return et->irq;

	et->pinctrl = devm_pinctrl_get(dev);
	if (IS_ERR(et->pinctrl))
		return PTR_ERR(et->pinctrl);

	et->pins_off = pinctrl_lookup_state(et->pinctrl, PINCTRL_STATE_DEFAULT);
	if (IS_ERR(et->pins_off))
		return PTR_ERR(et->pins_off);

	et->pins_on = pinctrl_lookup_state(et->pinctrl, "active");
	if (IS_ERR(et->pins_on))
		return PTR_ERR(et->pins_on);

	if (of_property_read_string(dev->of_node, "egis,chip-id", &et->chip_id))
		et->chip_id = "ET5XX";
	of_property_read_u32(dev->of_node, "egis,orientation", &et->orient);

	return 0;
}

static int et5xx_probe(struct platform_device *pdev)
{
	struct device *sysfs_dev;
	struct et5xx *et;
	int ret;

	et = devm_kzalloc(&pdev->dev, sizeof(*et), GFP_KERNEL);
	if (!et)
		return -ENOMEM;

	et->dev = &pdev->dev;
	et->type = ET5XX_TYPE_UNKNOWN;
	mutex_init(&et->lock);
	init_waitqueue_head(&et->wait);
	platform_set_drvdata(pdev, et);

	ret = et5xx_get_resources(et);
	if (ret) {
		if (ret != -EPROBE_DEFER)
			dev_err(&pdev->dev, "failed to get resources: %d\n", ret);
		return ret;
	}

	et->spi_ws = wakeup_source_register(&pdev->dev, "et5xx_spi");
	et->signal_ws = wakeup_source_register(&pdev->dev, "et5xx_signal");
	if (!et->spi_ws || !et->signal_ws) {
		ret = -ENOMEM;
		goto err_ws;
	}

	sysfs_dev = device_create_with_groups(et5xx_class, &pdev->dev,
					      MKDEV(0, 0), et, et5xx_groups,
					      "fingerprint");
	if (IS_ERR(sysfs_dev)) {
		ret = PTR_ERR(sysfs_dev);
		goto err_ws;
	}

	pm_qos_add_request(&et->pm_qos, PM_QOS_CPU_DMA_LATENCY,
			   PM_QOS_DEFAULT_VALUE);
	et->bus_client = msm_bus_scale_register_client(&et5xx_bus_pdata);

	et->misc.minor = MISC_DYNAMIC_MINOR;
	et->misc.name = "esfp0";
	et->misc.fops = &et5xx_fops;
	et->misc.parent = &pdev->dev;
	ret = misc_register(&et->misc);
	if (ret)
		goto err_boost;

	return 0;

err_boost:
	if (et->bus_client)
		msm_bus_scale_unregister_client(et->bus_client);
	pm_qos_remove_request(&et->pm_qos);
	device_unregister(sysfs_dev);
err_ws:
	wakeup_source_unregister(et->signal_ws);
	wakeup_source_unregister(et->spi_ws);

	return ret;
}

static const struct of_device_id et5xx_of_match[] = {
	{ .compatible = "egis,et5xx" },
	{ }
};
MODULE_DEVICE_TABLE(of, et5xx_of_match);

static struct platform_driver et5xx_driver = {
	.probe = et5xx_probe,
	.driver = {
		.name = "et5xx",
		.of_match_table = et5xx_of_match,
		.suppress_bind_attrs = true,
	},
};

static int __init et5xx_init(void)
{
	int ret;

	et5xx_class = class_create(THIS_MODULE, "fingerprint");
	if (IS_ERR(et5xx_class))
		return PTR_ERR(et5xx_class);

	ret = platform_driver_register(&et5xx_driver);
	if (ret)
		class_destroy(et5xx_class);

	return ret;
}
device_initcall(et5xx_init);

MODULE_DESCRIPTION("Egis ET5xx fingerprint sensor");
MODULE_LICENSE("GPL v2");
