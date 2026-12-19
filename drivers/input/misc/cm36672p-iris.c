// SPDX-License-Identifier: GPL-2.0-only
/*
 * Capella CM36672P proximity sensor next to the iris camera
 *
 * The iris service uses it as the eye safety interlock of the IR LED, so the
 * sensor runs only while its input device is open, and then reports its state
 * at a fixed rate: ABS_DISTANCE 0 (near) or 1 (far), followed by REL_MISC as a
 * heartbeat. A read error is reported as near.
 */

#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/input.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/of.h>
#include <linux/regulator/consumer.h>
#include <linux/workqueue.h>

#define CM36672P_REG_PS_CONF1		0x03
#define CM36672P_REG_PS_CONF3		0x04
#define CM36672P_REG_PS_CANC		0x05
#define CM36672P_REG_PS_THD_LOW		0x06
#define CM36672P_REG_PS_THD_HIGH	0x07
#define CM36672P_REG_PS_DATA		0x08

/* Stock settings: duty 1/160, persistence 2, 4T integration, interrupt on */
#define CM36672P_PS_CONF1		0x03ac
/* 100 mA LED, smart persistence */
#define CM36672P_PS_CONF3		0x4210
#define CM36672P_PS_SHUTDOWN		0x0001
#define CM36672P_PS_CONF3_OFF		0x0000

#define CM36672P_DEFAULT_THD_HIGH	22
#define CM36672P_DEFAULT_THD_LOW	2
#define CM36672P_DEFAULT_TRIM		20

#define CM36672P_POLL_MS		100
#define CM36672P_POWER_ON_DELAY_MS	10

#define CM36672P_NEAR			0
#define CM36672P_FAR			1

static const char * const cm36672p_supplies[] = { "vio", "vdd", "vled" };

struct cm36672p {
	struct i2c_client *client;
	struct input_dev *input;
	struct regulator_bulk_data supplies[ARRAY_SIZE(cm36672p_supplies)];
	struct delayed_work work;
	struct mutex lock;
	bool running;
	int state;
	u32 thd_high;
	u32 thd_low;
	u32 trim;
};

static int cm36672p_write(struct cm36672p *cm, u8 reg, u16 val)
{
	return i2c_smbus_write_word_data(cm->client, reg, val);
}

static int cm36672p_configure(struct cm36672p *cm)
{
	int ret;

	ret = cm36672p_write(cm, CM36672P_REG_PS_CONF1, CM36672P_PS_CONF1);
	if (!ret)
		ret = cm36672p_write(cm, CM36672P_REG_PS_CONF3,
				     CM36672P_PS_CONF3);
	if (!ret)
		ret = cm36672p_write(cm, CM36672P_REG_PS_THD_LOW, cm->thd_low);
	if (!ret)
		ret = cm36672p_write(cm, CM36672P_REG_PS_THD_HIGH,
				     cm->thd_high);
	if (!ret)
		ret = cm36672p_write(cm, CM36672P_REG_PS_CANC, cm->trim);
	return ret;
}

static void cm36672p_report(struct cm36672p *cm)
{
	int data = i2c_smbus_read_word_data(cm->client, CM36672P_REG_PS_DATA);

	if (data < 0) {
		dev_err_ratelimited(&cm->client->dev, "read failed: %d\n",
				    data);
		cm->state = CM36672P_NEAR;
	} else if (data >= cm->thd_high) {
		cm->state = CM36672P_NEAR;
	} else if (data <= cm->thd_low) {
		cm->state = CM36672P_FAR;
	}

	input_report_abs(cm->input, ABS_DISTANCE, cm->state);
	input_report_rel(cm->input, REL_MISC, 1);
	input_sync(cm->input);
}

static void cm36672p_work(struct work_struct *work)
{
	struct cm36672p *cm = container_of(to_delayed_work(work),
					   struct cm36672p, work);

	mutex_lock(&cm->lock);
	if (cm->running) {
		cm36672p_report(cm);
		schedule_delayed_work(&cm->work,
				      msecs_to_jiffies(CM36672P_POLL_MS));
	}
	mutex_unlock(&cm->lock);
}

static irqreturn_t cm36672p_irq(int irq, void *dev_id)
{
	struct cm36672p *cm = dev_id;

	mod_delayed_work(system_wq, &cm->work, 0);
	return IRQ_HANDLED;
}

static int cm36672p_open(struct input_dev *input)
{
	struct cm36672p *cm = input_get_drvdata(input);
	int ret;

	ret = regulator_bulk_enable(ARRAY_SIZE(cm->supplies), cm->supplies);
	if (ret)
		return ret;
	msleep(CM36672P_POWER_ON_DELAY_MS);

	ret = cm36672p_configure(cm);
	if (ret) {
		dev_err(&cm->client->dev, "setup failed: %d\n", ret);
		regulator_bulk_disable(ARRAY_SIZE(cm->supplies), cm->supplies);
		return ret;
	}

	mutex_lock(&cm->lock);
	cm->state = CM36672P_NEAR;
	cm->running = true;
	mutex_unlock(&cm->lock);
	enable_irq(cm->client->irq);
	/* The first sample needs one integration cycle */
	schedule_delayed_work(&cm->work, msecs_to_jiffies(CM36672P_POLL_MS));
	return 0;
}

static void cm36672p_close(struct input_dev *input)
{
	struct cm36672p *cm = input_get_drvdata(input);

	disable_irq(cm->client->irq);
	mutex_lock(&cm->lock);
	cm->running = false;
	mutex_unlock(&cm->lock);
	cancel_delayed_work_sync(&cm->work);

	cm36672p_write(cm, CM36672P_REG_PS_CONF1, CM36672P_PS_SHUTDOWN);
	cm36672p_write(cm, CM36672P_REG_PS_CONF3, CM36672P_PS_CONF3_OFF);
	regulator_bulk_disable(ARRAY_SIZE(cm->supplies), cm->supplies);
}

static int cm36672p_probe(struct i2c_client *client,
			  const struct i2c_device_id *id)
{
	struct device *dev = &client->dev;
	struct cm36672p *cm;
	int i, ret;

	if (!client->irq)
		return -EINVAL;

	cm = devm_kzalloc(dev, sizeof(*cm), GFP_KERNEL);
	if (!cm)
		return -ENOMEM;

	cm->client = client;
	mutex_init(&cm->lock);
	INIT_DELAYED_WORK(&cm->work, cm36672p_work);

	cm->thd_high = CM36672P_DEFAULT_THD_HIGH;
	cm->thd_low = CM36672P_DEFAULT_THD_LOW;
	cm->trim = CM36672P_DEFAULT_TRIM;
	of_property_read_u32(dev->of_node, "capella,thd-high", &cm->thd_high);
	of_property_read_u32(dev->of_node, "capella,thd-low", &cm->thd_low);
	of_property_read_u32(dev->of_node, "capella,trim", &cm->trim);

	for (i = 0; i < ARRAY_SIZE(cm->supplies); i++)
		cm->supplies[i].supply = cm36672p_supplies[i];
	ret = devm_regulator_bulk_get(dev, ARRAY_SIZE(cm->supplies),
				      cm->supplies);
	if (ret)
		return ret;

	/* Check that the sensor answers */
	ret = regulator_bulk_enable(ARRAY_SIZE(cm->supplies), cm->supplies);
	if (ret)
		return ret;
	msleep(CM36672P_POWER_ON_DELAY_MS);
	ret = cm36672p_write(cm, CM36672P_REG_PS_CONF1, CM36672P_PS_SHUTDOWN);
	regulator_bulk_disable(ARRAY_SIZE(cm->supplies), cm->supplies);
	if (ret) {
		dev_err(dev, "no sensor: %d\n", ret);
		return ret;
	}

	cm->input = devm_input_allocate_device(dev);
	if (!cm->input)
		return -ENOMEM;
	cm->input->name = "iris_proximity";
	cm->input->id.bustype = BUS_I2C;
	cm->input->open = cm36672p_open;
	cm->input->close = cm36672p_close;
	input_set_capability(cm->input, EV_REL, REL_MISC);
	input_set_abs_params(cm->input, ABS_DISTANCE, CM36672P_NEAR,
			     CM36672P_FAR, 0, 0);
	input_set_drvdata(cm->input, cm);

	irq_set_status_flags(client->irq, IRQ_NOAUTOEN);
	ret = devm_request_threaded_irq(dev, client->irq, NULL, cm36672p_irq,
					IRQF_ONESHOT, "cm36672p-iris", cm);
	if (ret)
		return ret;

	return input_register_device(cm->input);
}

static const struct of_device_id cm36672p_of_match[] = {
	{ .compatible = "capella,cm36672p-iris" },
	{ }
};
MODULE_DEVICE_TABLE(of, cm36672p_of_match);

static struct i2c_driver cm36672p_driver = {
	.driver = {
		.name = "cm36672p-iris",
		.of_match_table = cm36672p_of_match,
	},
	.probe = cm36672p_probe,
};
module_i2c_driver(cm36672p_driver);

MODULE_DESCRIPTION("CM36672P iris proximity sensor");
MODULE_LICENSE("GPL v2");
