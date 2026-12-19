/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Samsung PARAM partition accessors. There is no PARAM backend on this
 * kernel, so every access reports failure.
 */

#ifndef __SEC_PARAM_H__
#define __SEC_PARAM_H__

#include <linux/types.h>

enum sec_param_index {
	param_index_wireless_charging_mode,
	param_index_afc_disable,
	param_index_pd_hv_disable,
	param_index_max_sec_param_data,
};

static inline bool sec_get_param(enum sec_param_index index, void *value)
{
	return false;
}

static inline bool sec_set_param(enum sec_param_index index, void *value)
{
	return false;
}

#endif /* __SEC_PARAM_H__ */
