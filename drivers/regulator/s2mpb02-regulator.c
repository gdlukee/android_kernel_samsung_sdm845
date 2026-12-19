// SPDX-License-Identifier: GPL-2.0-only
/*
 * Samsung S2MPB02 PMIC regulator driver
 *
 * The S2MPB02 is a small companion PMIC with 18 LDOs, two bucks and a
 * buck-boost converter, used on Samsung phones to power displays,
 * touchscreens and camera modules.
 */

#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/regmap.h>
#include <linux/regulator/driver.h>

#define S2MPB02_REG_ID		0x00
#define S2MPB02_REG_B1CTRL1	0x0b
#define S2MPB02_REG_B1CTRL2	0x0c
#define S2MPB02_REG_B2CTRL1	0x0d
#define S2MPB02_REG_B2CTRL2	0x0e
#define S2MPB02_REG_BB1CTRL1	0x0f
#define S2MPB02_REG_BB1CTRL2	0x10
#define S2MPB02_REG_L1CTRL	0x1e
#define S2MPB02_REG_MAX		0x32

#define S2MPB02_LDO_ENABLE_MASK		BIT(7)
#define S2MPB02_LDO_VSEL_MASK		GENMASK(6, 0)
#define S2MPB02_LDO_N_VOLTAGES		(S2MPB02_LDO_VSEL_MASK + 1)
#define S2MPB02_LDO_MIN_UV		600000
#define S2MPB02_LDO_STEP1_UV		12500
#define S2MPB02_LDO_STEP2_UV		25000
#define S2MPB02_LDO_ENABLE_TIME_US	180

#define S2MPB02_BUCK_ENABLE_MASK	GENMASK(7, 6)
#define S2MPB02_BUCK_VSEL_MASK		GENMASK(7, 0)
#define S2MPB02_BUCK_N_VOLTAGES		(S2MPB02_BUCK_VSEL_MASK + 1)
#define S2MPB02_BUCK_MIN_UV		400000
#define S2MPB02_BUCK_STEP_UV		6250
#define S2MPB02_BUCK_ENABLE_TIME_US	100

#define S2MPB02_BB_MIN_UV		2600000
#define S2MPB02_BB_STEP_UV		12500
#define S2MPB02_BB_ENABLE_TIME_US	210

#define S2MPB02_RAMP_DELAY		12000	/* uV/us */

enum s2mpb02_regulator_id {
	S2MPB02_LDO1,
	S2MPB02_LDO2,
	S2MPB02_LDO3,
	S2MPB02_LDO4,
	S2MPB02_LDO5,
	S2MPB02_LDO6,
	S2MPB02_LDO7,
	S2MPB02_LDO8,
	S2MPB02_LDO9,
	S2MPB02_LDO10,
	S2MPB02_LDO11,
	S2MPB02_LDO12,
	S2MPB02_LDO13,
	S2MPB02_LDO14,
	S2MPB02_LDO15,
	S2MPB02_LDO16,
	S2MPB02_LDO17,
	S2MPB02_LDO18,
	S2MPB02_BUCK1,
	S2MPB02_BUCK2,
	S2MPB02_BB,
	S2MPB02_NUM_REGULATORS,
};

static const struct regulator_ops s2mpb02_regulator_ops = {
	.list_voltage		= regulator_list_voltage_linear,
	.map_voltage		= regulator_map_voltage_linear,
	.get_voltage_sel	= regulator_get_voltage_sel_regmap,
	.set_voltage_sel	= regulator_set_voltage_sel_regmap,
	.set_voltage_time_sel	= regulator_set_voltage_time_sel,
	.enable			= regulator_enable_regmap,
	.disable		= regulator_disable_regmap,
	.is_enabled		= regulator_is_enabled_regmap,
};

#define S2MPB02_LDO(_num, _step)					\
	[S2MPB02_LDO##_num] = {						\
		.name		= "ldo" #_num,				\
		.of_match	= of_match_ptr("ldo" #_num),		\
		.regulators_node = of_match_ptr("regulators"),		\
		.id		= S2MPB02_LDO##_num,			\
		.ops		= &s2mpb02_regulator_ops,		\
		.type		= REGULATOR_VOLTAGE,			\
		.owner		= THIS_MODULE,				\
		.min_uV		= S2MPB02_LDO_MIN_UV,			\
		.uV_step	= _step,				\
		.n_voltages	= S2MPB02_LDO_N_VOLTAGES,		\
		.vsel_reg	= S2MPB02_REG_L1CTRL + (_num) - 1,	\
		.vsel_mask	= S2MPB02_LDO_VSEL_MASK,		\
		.enable_reg	= S2MPB02_REG_L1CTRL + (_num) - 1,	\
		.enable_mask	= S2MPB02_LDO_ENABLE_MASK,		\
		.enable_time	= S2MPB02_LDO_ENABLE_TIME_US,		\
		.ramp_delay	= S2MPB02_RAMP_DELAY,			\
	}

#define S2MPB02_BUCK(_id, _name, _min, _step, _ctrl1, _ctrl2, _time)	\
	[_id] = {							\
		.name		= _name,				\
		.of_match	= of_match_ptr(_name),			\
		.regulators_node = of_match_ptr("regulators"),		\
		.id		= _id,					\
		.ops		= &s2mpb02_regulator_ops,		\
		.type		= REGULATOR_VOLTAGE,			\
		.owner		= THIS_MODULE,				\
		.min_uV		= _min,					\
		.uV_step	= _step,				\
		.n_voltages	= S2MPB02_BUCK_N_VOLTAGES,		\
		.vsel_reg	= _ctrl2,				\
		.vsel_mask	= S2MPB02_BUCK_VSEL_MASK,		\
		.enable_reg	= _ctrl1,				\
		.enable_mask	= S2MPB02_BUCK_ENABLE_MASK,		\
		.enable_time	= _time,				\
		.ramp_delay	= S2MPB02_RAMP_DELAY,			\
	}

static const struct regulator_desc s2mpb02_regulators[] = {
	S2MPB02_LDO(1, S2MPB02_LDO_STEP1_UV),
	S2MPB02_LDO(2, S2MPB02_LDO_STEP1_UV),
	S2MPB02_LDO(3, S2MPB02_LDO_STEP1_UV),
	S2MPB02_LDO(4, S2MPB02_LDO_STEP1_UV),
	S2MPB02_LDO(5, S2MPB02_LDO_STEP1_UV),
	S2MPB02_LDO(6, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(7, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(8, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(9, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(10, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(11, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(12, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(13, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(14, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(15, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(16, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(17, S2MPB02_LDO_STEP2_UV),
	S2MPB02_LDO(18, S2MPB02_LDO_STEP2_UV),
	S2MPB02_BUCK(S2MPB02_BUCK1, "buck1", S2MPB02_BUCK_MIN_UV,
		     S2MPB02_BUCK_STEP_UV, S2MPB02_REG_B1CTRL1,
		     S2MPB02_REG_B1CTRL2, S2MPB02_BUCK_ENABLE_TIME_US),
	S2MPB02_BUCK(S2MPB02_BUCK2, "buck2", S2MPB02_BUCK_MIN_UV,
		     S2MPB02_BUCK_STEP_UV, S2MPB02_REG_B2CTRL1,
		     S2MPB02_REG_B2CTRL2, S2MPB02_BUCK_ENABLE_TIME_US),
	S2MPB02_BUCK(S2MPB02_BB, "buck-boost", S2MPB02_BB_MIN_UV,
		     S2MPB02_BB_STEP_UV, S2MPB02_REG_BB1CTRL1,
		     S2MPB02_REG_BB1CTRL2, S2MPB02_BB_ENABLE_TIME_US),
};

static const struct regmap_config s2mpb02_regmap_config = {
	.reg_bits	= 8,
	.val_bits	= 8,
	.max_register	= S2MPB02_REG_MAX,
	.cache_type	= REGCACHE_NONE,
};

static int s2mpb02_probe(struct i2c_client *client)
{
	struct device *dev = &client->dev;
	struct regulator_config config = { };
	struct device_node *regulators_np, *np;
	struct regulator_dev *rdev;
	struct regmap *regmap;
	unsigned int id;
	int i, ret = 0;

	regmap = devm_regmap_init_i2c(client, &s2mpb02_regmap_config);
	if (IS_ERR(regmap))
		return PTR_ERR(regmap);

	ret = regmap_read(regmap, S2MPB02_REG_ID, &id);
	if (ret) {
		dev_err(dev, "failed to read chip id: %d\n", ret);
		return ret;
	}
	dev_info(dev, "chip id 0x%02x\n", id);

	regulators_np = of_get_child_by_name(dev->of_node, "regulators");
	if (!regulators_np) {
		dev_err(dev, "missing regulators node\n");
		return -EINVAL;
	}

	config.dev = dev;
	config.regmap = regmap;

	/* Leave outputs that are not described in DT untouched. */
	for (i = 0; i < ARRAY_SIZE(s2mpb02_regulators); i++) {
		np = of_get_child_by_name(regulators_np,
					  s2mpb02_regulators[i].of_match);
		if (!np)
			continue;
		of_node_put(np);

		rdev = devm_regulator_register(dev, &s2mpb02_regulators[i],
					       &config);
		if (IS_ERR(rdev)) {
			ret = PTR_ERR(rdev);
			dev_err(dev, "failed to register %s: %d\n",
				s2mpb02_regulators[i].name, ret);
			break;
		}
	}

	of_node_put(regulators_np);
	if (ret)
		return ret;

	/* The flash LED driver */
	return devm_of_platform_populate(dev);
}

static const struct of_device_id s2mpb02_of_match[] = {
	{ .compatible = "samsung,s2mpb02" },
	{ }
};
MODULE_DEVICE_TABLE(of, s2mpb02_of_match);

static struct i2c_driver s2mpb02_driver = {
	.driver = {
		.name = "s2mpb02",
		.of_match_table = s2mpb02_of_match,
	},
	.probe_new = s2mpb02_probe,
};

static int __init s2mpb02_init(void)
{
	return i2c_add_driver(&s2mpb02_driver);
}
subsys_initcall(s2mpb02_init);

static void __exit s2mpb02_exit(void)
{
	i2c_del_driver(&s2mpb02_driver);
}
module_exit(s2mpb02_exit);

MODULE_DESCRIPTION("Samsung S2MPB02 regulator driver");
MODULE_LICENSE("GPL v2");
