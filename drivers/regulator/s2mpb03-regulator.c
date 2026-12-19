// SPDX-License-Identifier: GPL-2.0-only
/*
 * Samsung S2MPB03 PMIC regulator driver
 *
 * The S2MPB03 is a small companion PMIC with seven LDOs, used on Samsung
 * phones to power camera modules.
 */

#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/regmap.h>
#include <linux/regulator/driver.h>

#define S2MPB03_REG_ID			0x00
#define S2MPB03_REG_LDO1_CTRL		0x03
#define S2MPB03_REG_LDO_SLEW1		0x0a
#define S2MPB03_REG_LDO_SLEW2		0x0b

#define S2MPB03_SLEW1_LDO1		BIT(0)
#define S2MPB03_SLEW2_LDO5_LDO6		GENMASK(7, 4)
#define S2MPB03_SLEW2_LDO2_DISCHARGE	BIT(1)

#define S2MPB03_LDO_ENABLE_MASK		BIT(7)
#define S2MPB03_LDO_VSEL_MASK		GENMASK(5, 0)
#define S2MPB03_LDO_N_VOLTAGES		(S2MPB03_LDO_VSEL_MASK + 1)
#define S2MPB03_LDO_MIN1_UV		700000
#define S2MPB03_LDO_MIN2_UV		1800000
#define S2MPB03_LDO_STEP1_UV		12500
#define S2MPB03_LDO_STEP2_UV		25000
#define S2MPB03_LDO_ENABLE_TIME_US	150
#define S2MPB03_RAMP_DELAY		12000	/* uV/us */

static const struct regulator_ops s2mpb03_regulator_ops = {
	.list_voltage		= regulator_list_voltage_linear,
	.map_voltage		= regulator_map_voltage_linear,
	.get_voltage_sel	= regulator_get_voltage_sel_regmap,
	.set_voltage_sel	= regulator_set_voltage_sel_regmap,
	.set_voltage_time_sel	= regulator_set_voltage_time_sel,
	.enable			= regulator_enable_regmap,
	.disable		= regulator_disable_regmap,
	.is_enabled		= regulator_is_enabled_regmap,
};

#define S2MPB03_LDO(_num, _min, _step)					\
	{								\
		.name		= "ldo" #_num,				\
		.of_match	= of_match_ptr("ldo" #_num),		\
		.regulators_node = of_match_ptr("regulators"),		\
		.id		= (_num) - 1,				\
		.ops		= &s2mpb03_regulator_ops,		\
		.type		= REGULATOR_VOLTAGE,			\
		.owner		= THIS_MODULE,				\
		.min_uV		= _min,					\
		.uV_step	= _step,				\
		.n_voltages	= S2MPB03_LDO_N_VOLTAGES,		\
		.vsel_reg	= S2MPB03_REG_LDO1_CTRL + (_num) - 1,	\
		.vsel_mask	= S2MPB03_LDO_VSEL_MASK,		\
		.enable_reg	= S2MPB03_REG_LDO1_CTRL + (_num) - 1,	\
		.enable_mask	= S2MPB03_LDO_ENABLE_MASK,		\
		.enable_time	= S2MPB03_LDO_ENABLE_TIME_US,		\
		.ramp_delay	= S2MPB03_RAMP_DELAY,			\
	}

static const struct regulator_desc s2mpb03_regulators[] = {
	S2MPB03_LDO(1, S2MPB03_LDO_MIN1_UV, S2MPB03_LDO_STEP1_UV),
	S2MPB03_LDO(2, S2MPB03_LDO_MIN1_UV, S2MPB03_LDO_STEP1_UV),
	S2MPB03_LDO(3, S2MPB03_LDO_MIN1_UV, S2MPB03_LDO_STEP2_UV),
	S2MPB03_LDO(4, S2MPB03_LDO_MIN1_UV, S2MPB03_LDO_STEP1_UV),
	S2MPB03_LDO(5, S2MPB03_LDO_MIN2_UV, S2MPB03_LDO_STEP2_UV),
	S2MPB03_LDO(6, S2MPB03_LDO_MIN2_UV, S2MPB03_LDO_STEP2_UV),
	S2MPB03_LDO(7, S2MPB03_LDO_MIN2_UV, S2MPB03_LDO_STEP2_UV),
};

static const struct regmap_config s2mpb03_regmap_config = {
	.reg_bits	= 8,
	.val_bits	= 8,
	.max_register	= S2MPB03_REG_LDO_SLEW2,
	.cache_type	= REGCACHE_NONE,
};

static int s2mpb03_probe(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	struct regulator_config config = { };
	struct regulator_dev *rdev;
	struct regmap *regmap;
	unsigned int id;
	int i, ret;

	regmap = devm_regmap_init_i2c(client, &s2mpb03_regmap_config);
	if (IS_ERR(regmap))
		return PTR_ERR(regmap);

	ret = regmap_read(regmap, S2MPB03_REG_ID, &id);
	if (ret) {
		dev_err(dev, "failed to read chip id: %d\n", ret);
		return ret;
	}
	dev_info(dev, "chip id 0x%02x\n", id);

	/* Soft start at 10 mV/us, discharge LDO2 when it is off */
	ret = regmap_update_bits(regmap, S2MPB03_REG_LDO_SLEW1,
				 S2MPB03_SLEW1_LDO1, 0);
	if (ret)
		return ret;

	ret = regmap_update_bits(regmap, S2MPB03_REG_LDO_SLEW2,
				 S2MPB03_SLEW2_LDO5_LDO6 |
				 S2MPB03_SLEW2_LDO2_DISCHARGE,
				 S2MPB03_SLEW2_LDO2_DISCHARGE);
	if (ret)
		return ret;

	config.dev = dev;
	config.regmap = regmap;

	for (i = 0; i < ARRAY_SIZE(s2mpb03_regulators); i++) {
		rdev = devm_regulator_register(dev, &s2mpb03_regulators[i],
					       &config);
		if (IS_ERR(rdev)) {
			ret = PTR_ERR(rdev);
			dev_err(dev, "failed to register %s: %d\n",
				s2mpb03_regulators[i].name, ret);
			return ret;
		}
	}

	return 0;
}

static const struct of_device_id s2mpb03_of_match[] = {
	{ .compatible = "samsung,s2mpb03" },
	{ }
};
MODULE_DEVICE_TABLE(of, s2mpb03_of_match);

static struct i2c_driver s2mpb03_driver = {
	.driver = {
		.name = "s2mpb03",
		.of_match_table = s2mpb03_of_match,
	},
	.probe_new = s2mpb03_probe,
};

static int __init s2mpb03_init(void)
{
	return i2c_add_driver(&s2mpb03_driver);
}
subsys_initcall(s2mpb03_init);

static void __exit s2mpb03_exit(void)
{
	i2c_del_driver(&s2mpb03_driver);
}
module_exit(s2mpb03_exit);

MODULE_DESCRIPTION("Samsung S2MPB03 regulator driver");
MODULE_LICENSE("GPL v2");
