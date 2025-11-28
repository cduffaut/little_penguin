// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/debugfs.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/jiffies.h>
#include <linux/mutex.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("cduffaut");
MODULE_DESCRIPTION("debugfs interface for fortytwo");

#define LOGIN "cduffaut"
#define LOGIN_LEN 8
#define FOO_SIZE PAGE_SIZE

static struct dentry *fortytwo_dir;
static struct dentry *id_file;
static struct dentry *jiffies_file;
static struct dentry *foo_file;

/* Données pour le fichier foo */
static char *foo_data;
static DEFINE_MUTEX(foo_mutex);

/* ========== Fichier ID ========== */
static ssize_t id_read(struct file *file, char __user *buf,
		       size_t count, loff_t *ppos)
{
	const char *login = LOGIN;
	size_t len = LOGIN_LEN;

	if (*ppos >= len)
		return 0;

	if (*ppos + count > len)
		count = len - *ppos;

	if (copy_to_user(buf, login + *ppos, count))
		return -EFAULT;

	*ppos += count;
	return count;
}

static ssize_t id_write(struct file *file, const char __user *buf,
			size_t count, loff_t *ppos)
{
	char input[LOGIN_LEN + 1];
	size_t len = count;

	if (len > LOGIN_LEN)
		len = LOGIN_LEN;

	if (copy_from_user(input, buf, len))
		return -EFAULT;

	input[len] = '\0';

	if (len > 0 && input[len - 1] == '\n')
		input[len - 1] = '\0';

	if (strcmp(input, LOGIN) == 0)
		return count;

	return -EINVAL;
}

static const struct file_operations id_fops = {
	.owner = THIS_MODULE,
	.read = id_read,
	.write = id_write,
};

/* ========== Fichier JIFFIES ========== */
static ssize_t jiffies_read(struct file *file, char __user *buf,
			    size_t count, loff_t *ppos)
{
	char tmp[32];
	int len;

	if (*ppos > 0)
		return 0;

	len = snprintf(tmp, sizeof(tmp), "%lu\n", jiffies);

	if (count > len)
		count = len;

	if (copy_to_user(buf, tmp, count))
		return -EFAULT;

	*ppos += count;
	return count;
}

static const struct file_operations jiffies_fops = {
	.owner = THIS_MODULE,
	.read = jiffies_read,
};

/* ========== Fichier FOO ========== */
static ssize_t foo_read(struct file *file, char __user *buf,
			size_t count, loff_t *ppos)
{
	ssize_t ret;

	mutex_lock(&foo_mutex);

	if (*ppos >= FOO_SIZE) {
		ret = 0;
		goto out;
	}

	if (*ppos + count > FOO_SIZE)
		count = FOO_SIZE - *ppos;

	if (copy_to_user(buf, foo_data + *ppos, count)) {
		ret = -EFAULT;
		goto out;
	}

	*ppos += count;
	ret = count;

out:
	mutex_unlock(&foo_mutex);
	return ret;
}

static ssize_t foo_write(struct file *file, const char __user *buf,
			 size_t count, loff_t *ppos)
{
	ssize_t ret;

	mutex_lock(&foo_mutex);

	if (*ppos >= FOO_SIZE) {
		ret = -ENOSPC;
		goto out;
	}

	if (*ppos + count > FOO_SIZE)
		count = FOO_SIZE - *ppos;

	if (copy_from_user(foo_data + *ppos, buf, count)) {
		ret = -EFAULT;
		goto out;
	}

	*ppos += count;
	ret = count;

out:
	mutex_unlock(&foo_mutex);
	return ret;
}

static const struct file_operations foo_fops = {
	.owner = THIS_MODULE,
	.read = foo_read,
	.write = foo_write,
};

/* ========== Init/Exit ========== */
static int __init fortytwo_debugfs_init(void)
{
	/* Allouer la mémoire pour foo */
	foo_data = kzalloc(FOO_SIZE, GFP_KERNEL);
	if (!foo_data)
		return -ENOMEM;

	/* Créer le répertoire */
	fortytwo_dir = debugfs_create_dir("fortytwo", NULL);
	if (!fortytwo_dir) {
		kfree(foo_data);
		return -ENOMEM;
	}

	/* Créer les fichiers */
	id_file = debugfs_create_file("id", 0666, fortytwo_dir,
				      NULL, &id_fops);
	jiffies_file = debugfs_create_file("jiffies", 0444, fortytwo_dir,
					   NULL, &jiffies_fops);
	foo_file = debugfs_create_file("foo", 0644, fortytwo_dir,
				       NULL, &foo_fops);

	pr_info("fortytwo: debugfs interface created\n");
	return 0;
}

static void __exit fortytwo_debugfs_exit(void)
{
	debugfs_remove_recursive(fortytwo_dir);
	kfree(foo_data);
	pr_info("fortytwo: debugfs interface removed\n");
}

module_init(fortytwo_debugfs_init);
module_exit(fortytwo_debugfs_exit);
