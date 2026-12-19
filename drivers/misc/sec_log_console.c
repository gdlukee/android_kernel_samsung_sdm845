// SPDX-License-Identifier: GPL-2.0-only
/*
 * Mirror the kernel log into the Samsung bootloader log ring ("sec_log=").
 *
 * The bootloader appends its own log to the same ring on every boot, so the
 * log of a kernel that dies before pstore is up survives the reset and shows
 * up right before the next bootloader log.
 *
 * Ring layout: u32 magic at +0x4, u32 write counter at +0x8, data from +0xC;
 * a byte goes to data[counter % data size].
 */

#include <linux/console.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/workqueue.h>

#define SEC_LOG_MAGIC		0x4d474f4c	/* "LOGM" */
#define SEC_LOG_MAGIC_OFF	0x4
#define SEC_LOG_IDX_OFF		0x8
#define SEC_LOG_DATA_OFF	0xc

static phys_addr_t sec_log_paddr;
static unsigned long sec_log_size;

static void __iomem *sec_log_base;
static u32 sec_log_data_size;
static u32 sec_log_idx;

/* Seconds after late init to stop mirroring, 0 to never stop */
static uint stop_after_sec = 20;
module_param(stop_after_sec, uint, 0444);

static void sec_log_console_write(struct console *con, const char *s,
				  unsigned int count)
{
	void __iomem *data = sec_log_base + SEC_LOG_DATA_OFF;

	while (count--)
		writeb_relaxed(*s++, data + sec_log_idx++ % sec_log_data_size);

	writel(sec_log_idx, sec_log_base + SEC_LOG_IDX_OFF);
}

static struct console sec_log_console = {
	.name	= "sec_log",
	.write	= sec_log_console_write,
	.flags	= CON_PRINTBUFFER | CON_ENABLED | CON_ANYTIME,
	.index	= -1,
};

static int __init sec_log_setup(char *str)
{
	unsigned long size;
	char *end;

	size = memparse(str, &end);
	if (*end != '@' || size <= SEC_LOG_DATA_OFF)
		return 0;

	sec_log_paddr = memparse(end + 1, NULL);
	sec_log_size = size;
	return 0;
}
early_param("sec_log", sec_log_setup);

static int __init sec_log_console_init(void)
{
	if (!sec_log_size)
		return 0;

	sec_log_base = ioremap_wc(sec_log_paddr, sec_log_size);
	if (!sec_log_base)
		return -ENOMEM;

	sec_log_data_size = sec_log_size - SEC_LOG_DATA_OFF;
	if (readl(sec_log_base + SEC_LOG_MAGIC_OFF) == SEC_LOG_MAGIC) {
		sec_log_idx = readl(sec_log_base + SEC_LOG_IDX_OFF);
	} else {
		writel(SEC_LOG_MAGIC, sec_log_base + SEC_LOG_MAGIC_OFF);
		sec_log_idx = 0;
	}

	register_console(&sec_log_console);
	return 0;
}
console_initcall(sec_log_console_init);

static void sec_log_console_stop(struct work_struct *work)
{
	unregister_console(&sec_log_console);
}
static DECLARE_DELAYED_WORK(sec_log_console_stop_work, sec_log_console_stop);

static int __init sec_log_console_late_init(void)
{
	if (sec_log_base && stop_after_sec)
		schedule_delayed_work(&sec_log_console_stop_work,
				      stop_after_sec * HZ);
	return 0;
}
late_initcall(sec_log_console_late_init);
