// SPDX-License-Identifier: GPL-2.0-only

#include <linux/device.h>
#include <linux/err.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static struct class *sensors_class;
static struct device *ssc_core_dev;
static unsigned int ssc_hw_rev;

static int __init ssc_hw_rev_setup(char *str)
{
	if (kstrtouint(str, 0, &ssc_hw_rev) < 0) {
		pr_warn("ssc_core: malformed androidboot.revision (%s)\n", str);
		return -EINVAL;
	}

	return 0;
}
early_param("androidboot.revision", ssc_hw_rev_setup);

static ssize_t ssc_hw_rev_show(struct device *dev,
			       struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "%u\n", ssc_hw_rev);
}
static DEVICE_ATTR_RO(ssc_hw_rev);

static struct attribute *ssc_core_attrs[] = {
	&dev_attr_ssc_hw_rev.attr,
	NULL,
};
ATTRIBUTE_GROUPS(ssc_core);

static int __init ssc_core_init(void)
{
	sensors_class = class_create(THIS_MODULE, "sensors");
	if (IS_ERR(sensors_class))
		return PTR_ERR(sensors_class);

	ssc_core_dev = device_create_with_groups(sensors_class, NULL, 0, NULL,
						 ssc_core_groups, "ssc_core");
	if (IS_ERR(ssc_core_dev)) {
		class_destroy(sensors_class);
		return PTR_ERR(ssc_core_dev);
	}

	return 0;
}
device_initcall(ssc_core_init);

MODULE_DESCRIPTION("Samsung SSC hardware revision sysfs node");
MODULE_LICENSE("GPL v2");
