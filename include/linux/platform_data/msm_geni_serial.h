/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __LINUX_PLATFORM_DATA_MSM_GENI_SERIAL_H
#define __LINUX_PLATFORM_DATA_MSM_GENI_SERIAL_H

#include <linux/serial_core.h>

/* HS UART port by line (ttyHS<line>), NULL if it is not probed */
struct uart_port *msm_geni_serial_get_uart_port(int line);
/* Number of clock votes held through TIOCPMGET */
int msm_geni_serial_get_clock_count(struct uart_port *uport);

#endif
