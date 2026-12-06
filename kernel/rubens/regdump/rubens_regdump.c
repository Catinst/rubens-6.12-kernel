// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/io.h>

static struct proc_dir_entry *proc_ent;
static u64 cur_base = 0x14015000;
static u32 cur_len = 0x240;

static bool addr_allowed(u64 addr, u32 len)
{
	if (len == 0 || len > 0x2000 || (addr & 3))
		return false;
	if (addr >= 0x14000000ULL && addr + len <= 0x14500000ULL)
		return true;
	if (addr >= 0x11c80000ULL && addr + len <= 0x11ca0000ULL)
		return true;
	return false;
}

static int regdump_show(struct seq_file *m, void *v)
{
	void __iomem *va;
	u32 off;

	if (!addr_allowed(cur_base, cur_len)) {
		seq_printf(m, "ERR invalid range 0x%llx len 0x%x\n", cur_base, cur_len);
		return 0;
	}
	va = ioremap(cur_base, cur_len);
	if (!va) {
		seq_printf(m, "ERR ioremap 0x%llx\n", cur_base);
		return 0;
	}
	seq_printf(m, "== BASE 0x%08llx LEN 0x%x ==\n", cur_base, cur_len);
	for (off = 0; off + 16 <= cur_len; off += 16) {
		u32 v0 = readl(va + off);
		u32 v1 = readl(va + off + 4);
		u32 v2 = readl(va + off + 8);
		u32 v3 = readl(va + off + 12);
		seq_printf(m, "0x%04x: 0x%08x 0x%08x 0x%08x 0x%08x\n",
			   off, v0, v1, v2, v3);
	}
	iounmap(va);
	return 0;
}

static int regdump_open(struct inode *inode, struct file *file)
{
	return single_open(file, regdump_show, NULL);
}

static ssize_t regdump_write(struct file *file, const char __user *ubuf,
			     size_t count, loff_t *ppos)
{
	char buf[128];
	char cmd;
	unsigned long long a = 0, b = 0;

	if (count >= sizeof(buf))
		return -EINVAL;
	if (copy_from_user(buf, ubuf, count))
		return -EFAULT;
	buf[count] = '\0';

	if (sscanf(buf, " %c %llx %llx", &cmd, &a, &b) == 3) {
		if (cmd == 'r' && addr_allowed(a, (u32)b)) {
			cur_base = a;
			cur_len = (u32)b;
			return count;
		}
		if (cmd == 'w' && addr_allowed(a, 4)) {
			void __iomem *va = ioremap(a, 4);
			if (!va)
				return -ENOMEM;
			writel((u32)b, va);
			iounmap(va);
			pr_info("[RUBENS-REG] write 0x%08llx = 0x%08x\n", a, (u32)b);
			return count;
		}
	}
	return -EINVAL;
}

static const struct proc_ops regdump_ops = {
	.proc_open = regdump_open,
	.proc_read = seq_read,
	.proc_write = regdump_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init regdump_init(void)
{
	proc_ent = proc_create("rubens_reg", 0600, NULL, &regdump_ops);
	if (!proc_ent)
		return -ENOMEM;
	pr_info("[RUBENS-REG] loaded\n");
	return 0;
}

static void __exit regdump_exit(void)
{
	proc_remove(proc_ent);
	pr_info("[RUBENS-REG] unloaded\n");
}

module_init(regdump_init);
module_exit(regdump_exit);
MODULE_LICENSE("GPL");
