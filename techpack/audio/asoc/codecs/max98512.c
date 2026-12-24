// SPDX-License-Identifier: GPL-2.0-only
/*
 * MAX98512 boosted speaker amplifier with V/I sense
 *
 * Copyright (C) 2017 Maxim Integrated Products
 * Copyright (c) 2026 The LineageOS Project
 *
 * Based on the Samsung/Maxim driver, cut down to a single amplifier. The
 * speaker protection (DSM) runs in the ADSP, this driver only feeds it the
 * factory calibration and the operating mode.
 */

#include <linux/delay.h>
#include <linux/fs.h>
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/power_supply.h>
#include <linux/regmap.h>
#include <linux/vmalloc.h>
#include <sound/pcm_params.h>
#include <sound/soc.h>
#include <sound/tlv.h>
#include <dsp/apr_audio-v2.h>
#include <dsp/q6afe-v2.h>

/* Revision A register map, see max98512_reg() for revision B */
#define MAX98512_INT_EN1		0x000a
#define MAX98512_INT_EN2		0x000b
#define MAX98512_IRQ_CTRL		0x0010
#define MAX98512_PCM_RX_EN_A		0x0018
#define MAX98512_PCM_TX_EN_A		0x001a
#define MAX98512_PCM_TX_HIZ_CTRL_A	0x001c
#define MAX98512_PCM_TX_HIZ_CTRL_B	0x001d
#define MAX98512_PCM_TX_CH_SRC_A	0x001e
#define MAX98512_PCM_TX_CH_SRC_B	0x001f
#define MAX98512_PCM_MODE_CFG		0x0020
#define MAX98512_PCM_MASTER_MODE	0x0021
#define MAX98512_PCM_CLK_SETUP		0x0022
#define MAX98512_PCM_SR_SETUP1		0x0023
#define MAX98512_PCM_SR_SETUP2		0x0024
#define MAX98512_PCM_TO_SPK_MONOMIX_A	0x0025
#define MAX98512_PCM_TO_SPK_MONOMIX_B	0x0026
#define MAX98512_PDM_RX_CTRL		0x0034
#define MAX98512_AMP_VOL_CTRL		0x0035
#define MAX98512_AMP_DSP_CFG		0x0036
#define MAX98512_AMP_EN			0x0038
#define MAX98512_SPK_SRC_SEL		0x0039
#define MAX98512_SPK_GAIN		0x003a
#define MAX98512_SSM_CFG		0x003b
#define MAX98512_MEAS_EN		0x003c
#define MAX98512_MEAS_DSP_CFG		0x003d
#define MAX98512_BOOST_CTRL0		0x003e
#define MAX98512_BOOST_CTRL3		0x003f
#define MAX98512_BOOST_CTRL1		0x0040
#define MAX98512_MEAS_ADC_CFG		0x0041
#define MAX98512_MEAS_ADC_BASE_MSB	0x0042
#define MAX98512_MEAS_ADC_BASE_LSB	0x0043
#define MAX98512_ADC_CH0_DIVIDE		0x0044
#define MAX98512_ADC_CH1_DIVIDE		0x0045
#define MAX98512_ADC_CH2_DIVIDE		0x0046
#define MAX98512_ADC_CH0_FILT_CFG	0x0047
#define MAX98512_ADC_CH1_FILT_CFG	0x0048
#define MAX98512_ADC_CH2_FILT_CFG	0x0049
#define MAX98512_SQUELCH		0x004e
#define MAX98512_BROWNOUT_EN		0x0050
#define MAX98512_BROWNOUT_LVL_HOLD	0x0053
#define MAX98512_BROWNOUT_LVL1_THRESH	0x0058
#define MAX98512_BROWNOUT_LVL2_THRESH	0x0059
#define MAX98512_BROWNOUT_LVL3_THRESH	0x005a
#define MAX98512_BROWNOUT_HYSTERESIS	0x005c
#define MAX98512_BROWNOUT_LIM_ATK_REL	0x005d
#define MAX98512_BROWNOUT_GAIN_ATK_REL	0x005e
#define MAX98512_BROWNOUT_LVL1_CUR_LIM	0x0070
#define MAX98512_BROWNOUT_LVL1_CTRL1	0x0071
#define MAX98512_BROWNOUT_LVL1_CTRL2	0x0072
#define MAX98512_BROWNOUT_LVL1_CTRL3	0x0073
#define MAX98512_BROWNOUT_LVL2_CUR_LIM	0x0074
#define MAX98512_BROWNOUT_LVL2_CTRL1	0x0075
#define MAX98512_BROWNOUT_LVL2_CTRL2	0x0076
#define MAX98512_BROWNOUT_LVL2_CTRL3	0x0077
#define MAX98512_BROWNOUT_LVL3_CUR_LIM	0x0078
#define MAX98512_BROWNOUT_LVL3_CTRL1	0x0079
#define MAX98512_BROWNOUT_LVL3_CTRL2	0x007a
#define MAX98512_BROWNOUT_LVL3_CTRL3	0x007b
#define MAX98512_BROWNOUT_LVL4_CUR_LIM	0x007c
#define MAX98512_BROWNOUT_LVL4_CTRL1	0x007d
#define MAX98512_ENV_VOUT_HEADROOM	0x0080
#define MAX98512_ENV_BOOST_VOUT_DELAY	0x0081
#define MAX98512_ENV_REL_RATE		0x0082
#define MAX98512_ENV_HOLD_RATE		0x0083
#define MAX98512_ENV_CTRL		0x0084
#define MAX98512_ENV_BOOST_VOUT_READ	0x0085
#define MAX98512_BOOST_BYPASS_1		0x0086
#define MAX98512_BOOST_BYPASS_2		0x0087
#define MAX98512_BOOST_BYPASS_3		0x0088
#define MAX98512_GLOBAL_SHDN		0x0400
#define MAX98512_SOFT_RESET		0x0401
#define MAX98512_REV_ID			0x0402

#define MAX98512B_GLOBAL_SHDN		0x0500
#define MAX98512B_SOFT_RESET		0x0501
#define MAX98512B_REV_ID		0x0600
#define MAX98512B_MAX_REGISTER		0x0faa

#define MAX98512_REV_ID_MIN		0x40

#define MAX98512_I2C_TRIES		3

#define MAX98512_PCM_CH0_EN		BIT(0)
#define MAX98512_PCM_CH1_EN		BIT(1)
#define MAX98512_PCM_TX_INTERLEAVE	BIT(5)
#define MAX98512_MODE_BCLKEDGE		BIT(2)
#define MAX98512_MODE_FORMAT_MASK	GENMASK(5, 3)
#define MAX98512_MODE_CHANSZ_MASK	GENMASK(7, 6)
#define MAX98512_MODE_CHANSZ_16		(1 << 6)
#define MAX98512_MODE_CHANSZ_32		(3 << 6)
#define MAX98512_CLK_BSEL_MASK		GENMASK(3, 0)
#define MAX98512_CLK_BSEL_32		2
#define MAX98512_CLK_BSEL_64		4
#define MAX98512_SR_MASK		GENMASK(3, 0)
#define MAX98512_SR2_SPK_SHIFT		4
#define MAX98512_SR_16000		3
#define MAX98512_MONOMIX_A_SUM		0x80
#define MAX98512_MONOMIX_B_CH1		0x01
#define MAX98512_PDM_RX_EN		BIT(0)
#define MAX98512_VOL_MASK		GENMASK(6, 0)
#define MAX98512_VOL_0DB		0x40
#define MAX98512_VOL_MAX		0x7e
#define MAX98512_AMP_EN_MASK		BIT(0)
#define MAX98512_DEM_MASK		GENMASK(7, 6)
#define MAX98512_DEM_EN			BIT(7)
#define MAX98512_DEM_OFF_TRIM		BIT(6)
#define MAX98512_SPK_SRC_MASK		GENMASK(1, 0)
#define MAX98512_GAIN_MASK		GENMASK(2, 0)
#define MAX98512_GAIN_15DB		5
#define MAX98512_MEAS_VI_EN		GENMASK(1, 0)
#define MAX98512_GLOBAL_EN		BIT(0)

/* Battery temperature, 0.1 degC, below which brownout kicks in earlier */
#define MAX98512_COLD_BATTERY_TEMP	50

/* Maxim DSM modules of the AFE topologies 0x10001061 (RX) and 0x10001060 (TX) */
#define AFE_MODULE_DSM_RX		0x10001062
#define AFE_MODULE_DSM_TX		0x1ff1020b
#define AFE_PARAM_ID_DSM_SET		0x0001021d
#define AFE_PARAM_ID_DSM_SET_R		0x10001065

/* The DSP only looks at the parameters selected by DSM_WRITE_FLAG */
#define DSM_PARAM_COUNT			64
#define DSM_RDC				5
#define DSM_MODE			9
#define DSM_WRITE_FLAG			13
#define DSM_AMBIENT_TEMP		26
#define DSM_WRITE_RDC			0xca00ca00
#define DSM_WRITE_MODE			0xcba0cba0
#define DSM_AMBIENT_TEMP_SHIFT		19

/* Written by the factory calibration, hex string */
#define DSM_CAL_RDC_PATH		"/mnt/vendor/efs/maxim/rdc_cal"
#define DSM_CAL_TEMP_PATH		"/mnt/vendor/efs/maxim/temp_cal"
#define DSM_CAL_SIZE			12

enum max98512_mode {
	MODE_STEREO,
	MODE_STEREO_2,
	MODE_MONO_L,
	MODE_MONO_R,
	MODE_RCV_L,
	MODE_RCV_R,
	MODE_STEREO_L,
	MODE_STEREO_R,
};

enum max98512_boost {
	BOOST_AUTO_BYPASS,
	BOOST_BYPASS_ON,
	BOOST_BYPASS_OFF,
	BOOST_MANUAL,
	BOOST_DEFAULT,
};

struct max98512_priv {
	struct device *dev;
	struct regmap *regmap;
	struct regmap *sub_regmap;
	bool rev_b;
	bool sub_rev_b;
	bool ready;

	unsigned int mode;
	unsigned int boost;
	unsigned int gain;
	bool gain_muted;
	unsigned int vol;
	unsigned int vol_rcv;

	int rdc;
	int temp;
};

static unsigned int max98512_reg(bool rev_b, unsigned int reg)
{
	if (!rev_b)
		return reg;

	switch (reg) {
	case 0x0020 ... 0x0028:
		return reg + 3;
	case 0x002b ... 0x004c:
		return reg + 1;
	case 0x004f ... 0x0053:
		return reg + 2;
	case 0x0058 ... 0x005f:
		return reg - 2;
	case 0x0070 ... 0x007f:
		return reg - 18;
	case 0x0080 ... 0x008d:
		return reg - 13;
	case MAX98512_GLOBAL_SHDN:
		return MAX98512B_GLOBAL_SHDN;
	case MAX98512_SOFT_RESET:
		return MAX98512B_SOFT_RESET;
	default:
		return reg;
	}
}

static int max98512_reg_write(struct max98512_priv *priv, struct regmap *map,
			      bool rev_b, unsigned int reg, unsigned int val)
{
	int i, ret;

	for (i = 0; i < MAX98512_I2C_TRIES; i++) {
		ret = regmap_write(map, max98512_reg(rev_b, reg), val);
		if (!ret)
			break;
	}
	if (ret)
		dev_err(priv->dev, "write 0x%04x failed: %d\n", reg, ret);

	return ret;
}

static int max98512_reg_update(struct max98512_priv *priv, struct regmap *map,
			       bool rev_b, unsigned int reg,
			       unsigned int mask, unsigned int val)
{
	int i, ret;

	for (i = 0; i < MAX98512_I2C_TRIES; i++) {
		ret = regmap_update_bits(map, max98512_reg(rev_b, reg),
					 mask, val);
		if (!ret)
			break;
	}
	if (ret)
		dev_err(priv->dev, "update 0x%04x failed: %d\n", reg, ret);

	return ret;
}

static int max98512_write(struct max98512_priv *priv, unsigned int reg,
			  unsigned int val)
{
	int ret = max98512_reg_write(priv, priv->regmap, priv->rev_b, reg, val);

	if (!ret && priv->sub_regmap)
		ret = max98512_reg_write(priv, priv->sub_regmap,
					 priv->sub_rev_b, reg, val);
	return ret;
}

static int max98512_update(struct max98512_priv *priv, unsigned int reg,
			   unsigned int mask, unsigned int val)
{
	int ret = max98512_reg_update(priv, priv->regmap, priv->rev_b,
				      reg, mask, val);

	if (!ret && priv->sub_regmap)
		ret = max98512_reg_update(priv, priv->sub_regmap,
					  priv->sub_rev_b, reg, mask, val);
	return ret;
}

static bool max98512_mode_is_rcv(unsigned int mode)
{
	return mode == MODE_RCV_L || mode == MODE_RCV_R;
}

static bool max98512_mode_is_mono(unsigned int mode)
{
	return mode == MODE_MONO_L || mode == MODE_MONO_R;
}

static int max98512_dsm_read_cal(struct max98512_priv *priv, const char *path,
				 int *val)
{
	char str[DSM_CAL_SIZE + 1] = { 0 };
	void *buf;
	loff_t size;
	int ret;

	ret = kernel_read_file_from_path(path, &buf, &size, DSM_CAL_SIZE,
					 READING_UNKNOWN);
	if (ret) {
		dev_warn(priv->dev, "can't read %s: %d\n", path, ret);
		return ret;
	}

	memcpy(str, buf, size);
	vfree(buf);

	ret = kstrtoint(str, 16, val);
	if (!ret && *val <= 0)
		ret = -EINVAL;
	if (ret)
		dev_warn(priv->dev, "invalid calibration in %s\n", path);

	return ret;
}

/* Coil resistance and the temperature it was measured at */
static void max98512_dsm_send_cal(struct max98512_priv *priv)
{
	u32 param[DSM_PARAM_COUNT] = { 0 };
	int rdc, temp;

	if (!priv->rdc) {
		if (max98512_dsm_read_cal(priv, DSM_CAL_RDC_PATH, &rdc) ||
		    max98512_dsm_read_cal(priv, DSM_CAL_TEMP_PATH, &temp))
			return;

		priv->rdc = rdc;
		priv->temp = temp;
	}

	param[DSM_WRITE_FLAG] = DSM_WRITE_RDC;
	param[DSM_RDC] = priv->rdc;
	param[DSM_AMBIENT_TEMP] = (priv->temp / 10) << DSM_AMBIENT_TEMP_SHIFT;

	if (afe_port_set_param(AFE_PORT_ID_QUATERNARY_MI2S_TX,
			       AFE_MODULE_DSM_TX, AFE_PARAM_ID_DSM_SET,
			       param, sizeof(param)))
		dev_err(priv->dev, "failed to send the DSM calibration\n");
}

static void max98512_dsm_send_mode(struct max98512_priv *priv)
{
	u32 param[DSM_PARAM_COUNT] = { 0 };
	int ret, ret_r;

	if (max98512_mode_is_rcv(priv->mode))
		return;

	param[DSM_WRITE_FLAG] = DSM_WRITE_MODE;
	param[DSM_MODE] = priv->mode;

	ret = afe_port_set_param(AFE_PORT_ID_QUATERNARY_MI2S_RX,
				 AFE_MODULE_DSM_RX, AFE_PARAM_ID_DSM_SET,
				 param, sizeof(param));
	ret_r = afe_port_set_param(AFE_PORT_ID_QUATERNARY_MI2S_RX,
				   AFE_MODULE_DSM_RX, AFE_PARAM_ID_DSM_SET_R,
				   param, sizeof(param));
	if (ret || ret_r)
		dev_err(priv->dev, "failed to send the DSM mode: %d, %d\n",
			ret, ret_r);
}

static bool max98512_battery_is_cold(void)
{
	union power_supply_propval val;
	struct power_supply *psy;
	int ret;

	psy = power_supply_get_by_name("battery");
	if (!psy)
		return false;

	ret = power_supply_get_property(psy, POWER_SUPPLY_PROP_TEMP, &val);
	power_supply_put(psy);

	return ret || val.intval <= MAX98512_COLD_BATTERY_TEMP;
}

static unsigned int max98512_active_vol(struct max98512_priv *priv)
{
	return max98512_mode_is_rcv(priv->mode) || priv->mode == MODE_MONO_L ?
		priv->vol_rcv : priv->vol;
}

static void max98512_disable(struct max98512_priv *priv)
{
	max98512_update(priv, MAX98512_GLOBAL_SHDN, MAX98512_GLOBAL_EN, 0);
	max98512_update(priv, MAX98512_AMP_EN, MAX98512_AMP_EN_MASK, 0);
	max98512_update(priv, MAX98512_MEAS_EN, MAX98512_MEAS_VI_EN, 0);
	/* Let the output ramp down before the clocks stop */
	usleep_range(15000, 16000);
}

static int max98512_enable_amp(struct max98512_priv *priv, struct regmap *map,
			       bool rev_b, u8 rx_ch, unsigned int en,
			       bool rcv, bool cold)
{
	int ret;

	ret = max98512_reg_update(priv, map, rev_b, MAX98512_SPK_GAIN,
				  MAX98512_GAIN_MASK, priv->gain);
	ret |= max98512_reg_update(priv, map, rev_b, MAX98512_AMP_VOL_CTRL,
				   MAX98512_VOL_MASK, max98512_active_vol(priv));
	ret |= max98512_reg_update(priv, map, rev_b, MAX98512_MEAS_EN,
				   MAX98512_MEAS_VI_EN,
				   rcv ? 0 : MAX98512_MEAS_VI_EN);

	ret |= max98512_reg_write(priv, map, rev_b,
				  MAX98512_BROWNOUT_LVL2_THRESH,
				  cold ? 0x40 : 0x30);
	ret |= max98512_reg_write(priv, map, rev_b,
				  MAX98512_BROWNOUT_LVL3_THRESH,
				  cold ? 0x20 : 0x10);
	ret |= max98512_reg_write(priv, map, rev_b,
				  MAX98512_BOOST_BYPASS_2, priv->boost);

	ret |= max98512_reg_write(priv, map, rev_b, MAX98512_PCM_RX_EN_A, rx_ch);
	ret |= max98512_reg_write(priv, map, rev_b,
				  MAX98512_PCM_TO_SPK_MONOMIX_A,
				  rcv ? MAX98512_MONOMIX_A_SUM : 0);
	ret |= max98512_reg_write(priv, map, rev_b,
				  MAX98512_PCM_TO_SPK_MONOMIX_B,
				  rcv ? MAX98512_MONOMIX_B_CH1 : 0);

	ret |= max98512_reg_update(priv, map, rev_b, MAX98512_AMP_EN,
				   MAX98512_AMP_EN_MASK | MAX98512_DEM_MASK,
				   en | (rcv ? MAX98512_DEM_OFF_TRIM :
					       MAX98512_DEM_EN));
	if (!ret)
		ret = max98512_reg_update(priv, map, rev_b, MAX98512_GLOBAL_SHDN,
					  MAX98512_GLOBAL_EN, en);
	return ret;
}

static int max98512_enable(struct max98512_priv *priv)
{
	bool rcv = max98512_mode_is_rcv(priv->mode);
	bool mono = max98512_mode_is_mono(priv->mode);
	bool cold = max98512_battery_is_cold();
	unsigned int en_l = 1, en_r = 1;
	u8 rx_l, rx_r;
	int ret;

	if (priv->mode == MODE_MONO_R || priv->mode == MODE_RCV_R ||
	    priv->mode == MODE_STEREO_R)
		en_l = 0;
	if (priv->mode == MODE_MONO_L || priv->mode == MODE_RCV_L ||
	    priv->mode == MODE_STEREO_L)
		en_r = 0;

	rx_l = (rcv || mono) ? (MAX98512_PCM_CH0_EN | MAX98512_PCM_CH1_EN) :
		MAX98512_PCM_CH0_EN;
	rx_r = (rcv || mono) ? (MAX98512_PCM_CH0_EN | MAX98512_PCM_CH1_EN) :
		MAX98512_PCM_CH1_EN;

	priv->gain_muted = false;
	ret = max98512_enable_amp(priv, priv->regmap, priv->rev_b,
				  rx_l, en_l, rcv, cold);
	if (!ret && priv->sub_regmap)
		ret = max98512_enable_amp(priv, priv->sub_regmap,
					  priv->sub_rev_b, rx_r, en_r,
					  rcv, cold);

	/* Without V/I sense the DSP can't protect the speaker */
	if (ret) {
		dev_err(priv->dev, "setup failed, keeping the speaker off\n");
		max98512_disable(priv);
		return -EIO;
	}

	return 0;
}

/* Indexed by the register value */
static const unsigned int max98512_rates[] = {
	8000, 11025, 12000, 16000, 22050, 24000, 32000, 44100, 48000,
};

static int max98512_hw_params(struct snd_pcm_substream *substream,
			      struct snd_pcm_hw_params *params,
			      struct snd_soc_dai *dai)
{
	struct max98512_priv *priv =
		snd_soc_component_get_drvdata(dai->component);
	/* The CPU side always clocks two slots, 32 bits wide above S16 */
	bool wide = params_width(params) > 16;
	unsigned int sr, sr_vi;

	if (!priv->ready)
		return 0;

	for (sr = 0; sr < ARRAY_SIZE(max98512_rates); sr++)
		if (max98512_rates[sr] == params_rate(params))
			break;
	if (sr == ARRAY_SIZE(max98512_rates)) {
		dev_err(priv->dev, "unsupported rate %u\n",
			params_rate(params));
		return -EINVAL;
	}

	/* Interleaved V/I sense runs at half the rate */
	sr_vi = sr > MAX98512_SR_16000 ? sr - 3 : sr;

	max98512_update(priv, MAX98512_PCM_MODE_CFG, MAX98512_MODE_CHANSZ_MASK,
			wide ? MAX98512_MODE_CHANSZ_32 :
			MAX98512_MODE_CHANSZ_16);
	max98512_update(priv, MAX98512_PCM_CLK_SETUP, MAX98512_CLK_BSEL_MASK,
			wide ? MAX98512_CLK_BSEL_64 : MAX98512_CLK_BSEL_32);
	max98512_update(priv, MAX98512_PCM_SR_SETUP1, MAX98512_SR_MASK,
			sr);

	return max98512_write(priv, MAX98512_PCM_SR_SETUP2,
			      sr << MAX98512_SR2_SPK_SHIFT | sr_vi);
}

static int max98512_mute_stream(struct snd_soc_dai *dai, int mute, int stream)
{
	struct max98512_priv *priv =
		snd_soc_component_get_drvdata(dai->component);

	if (!priv->ready)
		return 0;

	/* The AFE port of the stream is running when this gets called */
	if (stream == SNDRV_PCM_STREAM_CAPTURE) {
		if (!mute)
			max98512_dsm_send_cal(priv);
		return 0;
	}

	if (mute)
		max98512_disable(priv);
	else if (!max98512_enable(priv))
		max98512_dsm_send_mode(priv);

	return 0;
}

static const struct snd_soc_dai_ops max98512_dai_ops = {
	.hw_params = max98512_hw_params,
	.mute_stream = max98512_mute_stream,
};

#define MAX98512_FORMATS (SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE | \
			  SNDRV_PCM_FMTBIT_S32_LE)

static struct snd_soc_dai_driver max98512_dai = {
	.name = "max98512-aif1",
	.playback = {
		.stream_name = "HiFi Playback",
		.channels_min = 1,
		.channels_max = 2,
		.rates = SNDRV_PCM_RATE_8000_48000,
		.formats = MAX98512_FORMATS,
	},
	.capture = {
		.stream_name = "HiFi Capture",
		.channels_min = 1,
		.channels_max = 2,
		.rates = SNDRV_PCM_RATE_8000_48000,
		.formats = MAX98512_FORMATS,
	},
	.ops = &max98512_dai_ops,
};

static const char * const max98512_mode_text[] = {
	"Stereo", "Stereo II", "Mono Left", "Mono Right",
	"Receiver Left", "Receiver Right", "Stereo Left", "Stereo Right",
};

static const char * const max98512_boost_text[] = {
	"Automatic Bypass", "Bypass On", "Bypass Off", "Automatic Manual",
	"Default",
};

static const char * const max98512_gain_text[] = {
	"mute", "3dB", "6dB", "9dB", "12dB", "15dB", "18dB",
};

static const char * const max98512_mute_text[] = { "On", "Off" };

static SOC_ENUM_SINGLE_EXT_DECL(max98512_mode_enum, max98512_mode_text);
static SOC_ENUM_SINGLE_EXT_DECL(max98512_mute_enum, max98512_mute_text);
static SOC_ENUM_SINGLE_EXT_DECL(max98512_boost_enum, max98512_boost_text);
static SOC_ENUM_SINGLE_EXT_DECL(max98512_gain_enum, max98512_gain_text);

static DECLARE_TLV_DB_SCALE(max98512_vol_tlv, -1600, 25, 0);

static struct max98512_priv *max98512_kcontrol_priv(struct snd_kcontrol *kctl)
{
	return snd_soc_component_get_drvdata(snd_soc_kcontrol_component(kctl));
}

/* Applied when the stream gets unmuted */
static int max98512_mode_get(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.enumerated.item[0] = max98512_kcontrol_priv(kctl)->mode;

	return 0;
}

static int max98512_mode_put(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	unsigned int val = ucontrol->value.enumerated.item[0];

	if (val >= ARRAY_SIZE(max98512_mode_text))
		return -EINVAL;

	max98512_kcontrol_priv(kctl)->mode = val;

	return 0;
}

static unsigned int max98512_default_boost(struct max98512_priv *priv)
{
	return priv->rev_b ? BOOST_AUTO_BYPASS : BOOST_BYPASS_OFF;
}

static int max98512_boost_get(struct snd_kcontrol *kctl,
			      struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.enumerated.item[0] =
		max98512_kcontrol_priv(kctl)->boost;

	return 0;
}

static int max98512_boost_put(struct snd_kcontrol *kctl,
			      struct snd_ctl_elem_value *ucontrol)
{
	struct max98512_priv *priv = max98512_kcontrol_priv(kctl);
	unsigned int val = ucontrol->value.enumerated.item[0];

	if (val >= ARRAY_SIZE(max98512_boost_text))
		return -EINVAL;

	priv->boost = val == BOOST_DEFAULT ? max98512_default_boost(priv) : val;
	if (!priv->ready)
		return 0;

	return max98512_write(priv, MAX98512_BOOST_BYPASS_2, priv->boost);
}

static int max98512_gain_get(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.enumerated.item[0] = max98512_kcontrol_priv(kctl)->gain;

	return 0;
}

static int max98512_gain_put(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	struct max98512_priv *priv = max98512_kcontrol_priv(kctl);
	unsigned int val = ucontrol->value.enumerated.item[0];

	if (val >= ARRAY_SIZE(max98512_gain_text))
		return -EINVAL;

	priv->gain = val;
	if (!priv->ready)
		return 0;

	return max98512_update(priv, MAX98512_SPK_GAIN, MAX98512_GAIN_MASK,
			       val);
}

/* Until the next unmute, the HAL uses it while rerouting calls */
static int max98512_mute_get(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.enumerated.item[0] =
		!max98512_kcontrol_priv(kctl)->gain_muted;

	return 0;
}

static int max98512_mute_put(struct snd_kcontrol *kctl,
			     struct snd_ctl_elem_value *ucontrol)
{
	struct max98512_priv *priv = max98512_kcontrol_priv(kctl);

	priv->gain_muted = !ucontrol->value.enumerated.item[0];
	if (!priv->ready)
		return 0;

	return max98512_update(priv, MAX98512_SPK_GAIN, MAX98512_GAIN_MASK,
			       priv->gain_muted ? 0 : priv->gain);
}

static unsigned int *max98512_vol_ptr(struct snd_kcontrol *kctl)
{
	struct max98512_priv *priv = max98512_kcontrol_priv(kctl);
	struct soc_mixer_control *mc =
		(struct soc_mixer_control *)kctl->private_value;

	return mc->shift ? &priv->vol_rcv : &priv->vol;
}

static int max98512_vol_get(struct snd_kcontrol *kctl,
			    struct snd_ctl_elem_value *ucontrol)
{
	ucontrol->value.integer.value[0] = *max98512_vol_ptr(kctl);

	return 0;
}

static int max98512_vol_put(struct snd_kcontrol *kctl,
			    struct snd_ctl_elem_value *ucontrol)
{
	struct max98512_priv *priv = max98512_kcontrol_priv(kctl);
	long val = ucontrol->value.integer.value[0];

	if (val < 0 || val > MAX98512_VOL_MAX)
		return -EINVAL;

	*max98512_vol_ptr(kctl) = val;
	if (!priv->ready)
		return 0;

	return max98512_update(priv, MAX98512_AMP_VOL_CTRL, MAX98512_VOL_MASK,
			       max98512_active_vol(priv));
}

static const struct snd_kcontrol_new max98512_controls[] = {
	SOC_ENUM_EXT("One Stop Mode", max98512_mode_enum,
		     max98512_mode_get, max98512_mode_put),
	SOC_ENUM_EXT("Boost Bypass Mode", max98512_boost_enum,
		     max98512_boost_get, max98512_boost_put),
	SOC_ENUM_EXT("SPK Analog Left Gain", max98512_gain_enum,
		     max98512_gain_get, max98512_gain_put),
	SOC_ENUM_EXT("SPK Analog Mute", max98512_mute_enum,
		     max98512_mute_get, max98512_mute_put),
	SOC_SINGLE_EXT_TLV("Left Digital Gain", SND_SOC_NOPM, 0,
			   MAX98512_VOL_MAX, 0, max98512_vol_get,
			   max98512_vol_put, max98512_vol_tlv),
	SOC_SINGLE_EXT_TLV("Rcv Digital Gain", SND_SOC_NOPM, 1,
			   MAX98512_VOL_MAX, 0, max98512_vol_get,
			   max98512_vol_put, max98512_vol_tlv),
};

static const struct snd_soc_component_driver max98512_component = {
	.name = "max98512",
	.controls = max98512_controls,
	.num_controls = ARRAY_SIZE(max98512_controls),
	.use_pmdown_time = 1,
	.endianness = 1,
	.non_legacy_dai_naming = 1,
};

static const struct reg_sequence max98512_init_seq[] = {
	{ MAX98512_MEAS_EN, 0x00 },
	/* V/I sense on slot 0, the other slots are high impedance */
	{ MAX98512_PCM_TX_HIZ_CTRL_A, 0xfe },
	{ MAX98512_PCM_TX_HIZ_CTRL_B, 0xff },
	{ MAX98512_PCM_TX_EN_A, 0x01 },
	{ MAX98512_PCM_TX_CH_SRC_A, 0x00 },
	{ MAX98512_PCM_TX_CH_SRC_B, MAX98512_PCM_TX_INTERLEAVE },
	{ MAX98512_PCM_MASTER_MODE, 0x00 },
	{ MAX98512_AMP_VOL_CTRL, MAX98512_VOL_0DB },
	{ MAX98512_SPK_GAIN, MAX98512_GAIN_15DB },
	/* DC blockers */
	{ MAX98512_AMP_DSP_CFG, 0x01 },
	{ MAX98512_MEAS_DSP_CFG, 0xf7 },
	/* 10 V, 4.1 A */
	{ MAX98512_BOOST_CTRL0, 0x1c },
	{ MAX98512_BOOST_CTRL1, 0x3e },
	{ MAX98512_BOOST_CTRL3, 0x01 },
	{ MAX98512_MEAS_ADC_CFG, 0x07 },
	{ MAX98512_MEAS_ADC_BASE_MSB, 0x00 },
	{ MAX98512_MEAS_ADC_BASE_LSB, 0x0b },
	{ MAX98512_ADC_CH0_DIVIDE, 0x02 },
	{ MAX98512_ADC_CH1_DIVIDE, 0x02 },
	{ MAX98512_ADC_CH2_DIVIDE, 0x02 },
	{ MAX98512_ADC_CH0_FILT_CFG, 0x0c },
	{ MAX98512_ADC_CH1_FILT_CFG, 0x0c },
	{ MAX98512_ADC_CH2_FILT_CFG, 0x0c },
	{ MAX98512_SQUELCH, 0x10 },
	{ MAX98512_BROWNOUT_EN, 0x07 },
	{ MAX98512_BROWNOUT_LVL_HOLD, 0xff },
	{ MAX98512_BROWNOUT_LVL1_THRESH, 0xa0 },
	{ MAX98512_BROWNOUT_LVL2_THRESH, 0x30 },
	{ MAX98512_BROWNOUT_LVL3_THRESH, 0x10 },
	{ MAX98512_BROWNOUT_HYSTERESIS, 0x0f },
	{ MAX98512_BROWNOUT_LIM_ATK_REL, 0x76 },
	{ MAX98512_BROWNOUT_LVL1_CUR_LIM, 0x3e },
	{ MAX98512_BROWNOUT_LVL1_CTRL1, 0x06 },
	{ MAX98512_BROWNOUT_LVL1_CTRL2, 0x00 },
	{ MAX98512_BROWNOUT_LVL1_CTRL3, 0x00 },
	{ MAX98512_BROWNOUT_LVL2_CUR_LIM, 0x3e },
	{ MAX98512_BROWNOUT_LVL2_CTRL1, 0x09 },
	{ MAX98512_BROWNOUT_LVL2_CTRL2, 0x00 },
	{ MAX98512_BROWNOUT_LVL2_CTRL3, 0x00 },
	{ MAX98512_BROWNOUT_LVL3_CUR_LIM, 0x3e },
	{ MAX98512_BROWNOUT_LVL3_CTRL1, 0x0c },
	{ MAX98512_BROWNOUT_LVL3_CTRL2, 0x00 },
	{ MAX98512_BROWNOUT_LVL3_CTRL3, 0x00 },
	{ MAX98512_BROWNOUT_LVL4_CUR_LIM, 0x00 },
	{ MAX98512_BROWNOUT_LVL4_CTRL1, 0x00 },
	{ MAX98512_ENV_VOUT_HEADROOM, 0x0a },
	{ MAX98512_ENV_CTRL, 0x01 },
	{ MAX98512_ENV_BOOST_VOUT_READ, 0x10 },
	{ MAX98512_BOOST_BYPASS_1, 0x05 },
	{ MAX98512_BOOST_BYPASS_3, 0x01 },
};

static const struct reg_sequence max98512b_init_seq[] = {
	{ MAX98512_INT_EN1, 0x00 },
	{ MAX98512_INT_EN2, 0x00 },
	{ MAX98512_IRQ_CTRL, 0x00 },
	{ MAX98512_PCM_CLK_SETUP, 0x22 },
	{ MAX98512_PCM_TX_CH_SRC_A, 0x40 },
	{ MAX98512_PCM_TX_CH_SRC_B, 0x03 },
	{ MAX98512_SSM_CFG, 0x05 },
	{ MAX98512_BROWNOUT_GAIN_ATK_REL, 0x00 },
	{ MAX98512_ENV_BOOST_VOUT_DELAY, 0x00 },
	{ MAX98512_ENV_REL_RATE, 0x00 },
	{ MAX98512_ENV_HOLD_RATE, 0x00 },
};

static int max98512_write_seq(struct max98512_priv *priv, struct regmap *map,
			      bool rev_b, const struct reg_sequence *seq,
			      int count)
{
	int i, ret;

	for (i = 0; i < count; i++) {
		ret = max98512_reg_write(priv, map, rev_b,
					 seq[i].reg, seq[i].def);
		if (ret)
			return ret;
	}

	return 0;
}

static int max98512_hw_init_amp(struct max98512_priv *priv, struct regmap *map,
				bool rev_b)
{
	int ret;

	ret = max98512_reg_write(priv, map, rev_b, MAX98512_SOFT_RESET, 1);
	if (ret)
		return ret;
	usleep_range(1000, 2000);

	ret = max98512_write_seq(priv, map, rev_b, max98512_init_seq,
				 ARRAY_SIZE(max98512_init_seq));
	if (!ret && rev_b)
		ret = max98512_write_seq(priv, map, rev_b, max98512b_init_seq,
					 ARRAY_SIZE(max98512b_init_seq));
	if (ret)
		return ret;

	/* I2S, data from the PCM interface */
	ret = max98512_reg_update(priv, map, rev_b, MAX98512_PCM_MODE_CFG,
				  MAX98512_MODE_FORMAT_MASK |
				  MAX98512_MODE_BCLKEDGE, 0);
	if (!ret)
		ret = max98512_reg_update(priv, map, rev_b, MAX98512_SPK_SRC_SEL,
					  MAX98512_SPK_SRC_MASK, 0);
	if (!ret)
		ret = max98512_reg_update(priv, map, rev_b, MAX98512_PDM_RX_CTRL,
					  MAX98512_PDM_RX_EN, 0);
	if (!ret)
		ret = max98512_reg_write(priv, map, rev_b,
					 MAX98512_BOOST_BYPASS_2, priv->boost);

	return ret;
}

static int max98512_hw_init(struct max98512_priv *priv)
{
	int ret = max98512_hw_init_amp(priv, priv->regmap, priv->rev_b);

	if (!ret && priv->sub_regmap)
		ret = max98512_hw_init_amp(priv, priv->sub_regmap,
					   priv->sub_rev_b);
	return ret;
}

static int max98512_detect_amp(struct max98512_priv *priv, struct regmap *map,
			       bool *rev_b)
{
	unsigned int id;
	int ret;

	ret = regmap_read(map, MAX98512_REV_ID, &id);
	if (ret)
		return ret;

	if (id < MAX98512_REV_ID_MIN) {
		ret = regmap_read(map, MAX98512B_REV_ID, &id);
		if (ret)
			return ret;
		if (id < MAX98512_REV_ID_MIN)
			return -ENODEV;
		*rev_b = true;
	}

	dev_info(priv->dev, "revision %s, id 0x%02x\n",
		 *rev_b ? "B" : "A", id);

	return 0;
}

static int max98512_detect(struct max98512_priv *priv)
{
	int ret = max98512_detect_amp(priv, priv->regmap, &priv->rev_b);

	if (!ret && priv->sub_regmap)
		ret = max98512_detect_amp(priv, priv->sub_regmap,
					  &priv->sub_rev_b);
	return ret;
}

static const struct regmap_config max98512_regmap_config = {
	.reg_bits = 16,
	.val_bits = 8,
	.max_register = MAX98512B_MAX_REGISTER,
	.cache_type = REGCACHE_NONE,
};

static int max98512_i2c_probe(struct i2c_client *i2c,
			      const struct i2c_device_id *id)
{
	struct device *dev = &i2c->dev;
	struct max98512_priv *priv;
	u32 sub_reg = 0;
	int ret;

	priv = devm_kzalloc(dev, sizeof(*priv), GFP_KERNEL);
	if (!priv)
		return -ENOMEM;

	priv->dev = dev;
	priv->mode = MODE_MONO_L;
	priv->gain = MAX98512_GAIN_15DB;
	priv->vol = MAX98512_VOL_0DB;
	priv->vol_rcv = MAX98512_VOL_0DB;
	i2c_set_clientdata(i2c, priv);

	priv->regmap = devm_regmap_init_i2c(i2c, &max98512_regmap_config);
	if (IS_ERR(priv->regmap))
		return PTR_ERR(priv->regmap);

	if (!of_property_read_u32(dev->of_node, "maxim,sub_reg", &sub_reg) &&
	    sub_reg) {
		struct i2c_client *sub_i2c = i2c_new_dummy(i2c->adapter,
							   sub_reg);
		if (IS_ERR_OR_NULL(sub_i2c))
			return sub_i2c ? PTR_ERR(sub_i2c) : -ENODEV;
		priv->sub_regmap = devm_regmap_init_i2c(sub_i2c,
							&max98512_regmap_config);
		if (IS_ERR(priv->sub_regmap))
			return PTR_ERR(priv->sub_regmap);
	}

	/*
	 * Register in any case: the sound card waits for this component, a
	 * broken amplifier must not take the earpiece and the mics down.
	 */
	ret = max98512_detect(priv);
	priv->boost = max98512_default_boost(priv);
	if (!ret)
		ret = max98512_hw_init(priv);
	if (ret)
		dev_err(dev, "amplifier setup failed, no speaker: %d\n", ret);
	else
		priv->ready = true;

	return devm_snd_soc_register_component(dev, &max98512_component,
					       &max98512_dai, 1);
}

static const struct i2c_device_id max98512_i2c_id[] = {
	{ "max98512" },
	{ }
};
MODULE_DEVICE_TABLE(i2c, max98512_i2c_id);

static const struct of_device_id max98512_of_match[] = {
	{ .compatible = "maxim,max98512" },
	{ }
};
MODULE_DEVICE_TABLE(of, max98512_of_match);

static struct i2c_driver max98512_i2c_driver = {
	.driver = {
		.name = "max98512",
		.of_match_table = max98512_of_match,
		.suppress_bind_attrs = true,
	},
	.probe = max98512_i2c_probe,
	.id_table = max98512_i2c_id,
};
module_i2c_driver(max98512_i2c_driver);

MODULE_DESCRIPTION("ASoC MAX98512 speaker amplifier driver");
MODULE_LICENSE("GPL v2");
