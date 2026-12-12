// SPDX-License-Identifier: GPL-2.0
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/string.h>
#include "internal.h"

static int cmdline_proc_show(struct seq_file *m, void *v)
{
	seq_puts(m, saved_command_line);
	seq_putc(m, '\n');
	return 0;
}

static int __init proc_cmdline_init(void)
{
	struct proc_dir_entry *pde;
	char *flag;

	/*
	 * violet's bootloader still appends skip_initramfs. The ramdisk boots
	 * regardless, but Magisk reads it here as legacy system-as-root and
	 * mounts the system partition itself, which now holds retrofit
	 * dynamic partitions instead of a filesystem.
	 *
	 * The flag is matched in two pieces: AnyKernel3 rewrites every whole
	 * skip_initramfs in a kernel it flashes over Magisk, which would turn
	 * the search string itself into want_initramfs.
	 */
	flag = strstr(saved_command_line, "_initramfs");
	if (flag && flag - saved_command_line >= 4 &&
	    !memcmp(flag - 4, "skip", 4))
		memcpy(flag - 4, "want", 4);

	pde = proc_create_single("cmdline", 0, NULL, cmdline_proc_show);
	pde_make_permanent(pde);
	pde->size = saved_command_line_len + 1;
	return 0;
}
fs_initcall(proc_cmdline_init);
