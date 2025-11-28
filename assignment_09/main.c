// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/nsproxy.h>
#include <linux/mount.h>
#include <linux/fs.h>
#include <linux/path.h>
#include <linux/dcache.h>
#include <linux/slab.h>
#include <linux/rbtree.h>
#include "mount.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("cduffaut");
MODULE_DESCRIPTION("Display mount points in /proc/mymounts");

#define PROC_NAME "mymounts"

static int mymounts_show(struct seq_file *m, void *v)
{
	struct mnt_namespace *ns;
	struct mount *mnt;
	struct rb_node *node;
	char *buf, *path_str;
	struct path mnt_path;

	/* Allouer un buffer pour les chemins */
	buf = (char *)__get_free_page(GFP_KERNEL);
	if (!buf)
		return -ENOMEM;

	/* Obtenir le namespace de mounts courant */
	ns = current->nsproxy->mnt_ns;
	if (!ns)
		goto out_free;

	/* Parcourir le rbtree des mounts */
	for (node = rb_first(&ns->mounts); node; node = rb_next(node)) {
		mnt = rb_entry(node, struct mount, mnt_node);

		mnt_path.mnt = &mnt->mnt;
		mnt_path.dentry = mnt->mnt.mnt_root;

		path_str = d_path(&mnt_path, buf, PAGE_SIZE);
		if (!IS_ERR(path_str)) {
			seq_printf(m, "%-10s %s\n",
				   mnt->mnt.mnt_sb->s_type->name,
				   path_str);
		}
	}

out_free:
	free_page((unsigned long)buf);
	return 0;
}

static int mymounts_open(struct inode *inode, struct file *file)
{
	return single_open(file, mymounts_show, NULL);
}

static const struct proc_ops mymounts_fops = {
	.proc_open = mymounts_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init mymounts_init(void)
{
	struct proc_dir_entry *entry;

	entry = proc_create(PROC_NAME, 0444, NULL, &mymounts_fops);
	if (!entry) {
		pr_err("mymounts: Failed to create /proc/%s\n", PROC_NAME);
		return -ENOMEM;
	}

	pr_info("mymounts: /proc/%s created\n", PROC_NAME);
	return 0;
}

static void __exit mymounts_exit(void)
{
	remove_proc_entry(PROC_NAME, NULL);
	pr_info("mymounts: /proc/%s removed\n", PROC_NAME);
}

module_init(mymounts_init);
module_exit(mymounts_exit);
