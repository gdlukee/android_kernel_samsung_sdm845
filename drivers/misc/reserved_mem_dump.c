// SPDX-License-Identifier: GPL-2.0-only
/*
 * Read-only sysfs files for reserved memory regions kept across resets,
 * such as bootloader logs.
 */

#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/of_reserved_mem.h>
#include <linux/platform_device.h>
#include <linux/sysfs.h>

struct reserved_mem_dump_region {
	struct bin_attribute attr;
	void __iomem *base;
};

static ssize_t reserved_mem_dump_read(struct file *filp, struct kobject *kobj,
				      struct bin_attribute *attr, char *buf,
				      loff_t off, size_t count)
{
	struct reserved_mem_dump_region *region =
		container_of(attr, struct reserved_mem_dump_region, attr);

	if (off >= attr->size)
		return 0;

	count = min_t(size_t, count, attr->size - off);
	memcpy_fromio(buf, region->base + off, count);

	return count;
}

static int reserved_mem_dump_add(struct device *dev, int index)
{
	struct reserved_mem_dump_region *region;
	struct reserved_mem *rmem;
	struct device_node *np;
	const char *name;

	if (of_property_read_string_index(dev->of_node, "memory-region-names",
					  index, &name))
		return -EINVAL;

	np = of_parse_phandle(dev->of_node, "memory-region", index);
	if (!np)
		return -EINVAL;
	rmem = of_reserved_mem_lookup(np);
	of_node_put(np);
	if (!rmem)
		return -EINVAL;

	region = devm_kzalloc(dev, sizeof(*region), GFP_KERNEL);
	if (!region)
		return -ENOMEM;

	region->base = devm_ioremap_wc(dev, rmem->base, rmem->size);
	if (!region->base)
		return -ENOMEM;

	sysfs_bin_attr_init(&region->attr);
	region->attr.attr.name = name;
	region->attr.attr.mode = 0400;
	region->attr.size = rmem->size;
	region->attr.read = reserved_mem_dump_read;

	return device_create_bin_file(dev, &region->attr);
}

static int reserved_mem_dump_probe(struct platform_device *pdev)
{
	int count, i, ret;

	count = of_count_phandle_with_args(pdev->dev.of_node, "memory-region",
					   NULL);
	if (count <= 0)
		return -EINVAL;

	for (i = 0; i < count; i++) {
		ret = reserved_mem_dump_add(&pdev->dev, i);
		if (ret) {
			dev_err(&pdev->dev, "region %d: %d\n", i, ret);
			return ret;
		}
	}

	return 0;
}

static const struct of_device_id reserved_mem_dump_match[] = {
	{ .compatible = "lineage,reserved-mem-dump" },
	{}
};

static struct platform_driver reserved_mem_dump_driver = {
	.probe = reserved_mem_dump_probe,
	.driver = {
		.name = "reserved-mem-dump",
		.of_match_table = reserved_mem_dump_match,
		.suppress_bind_attrs = true,
	},
};
builtin_platform_driver(reserved_mem_dump_driver);
