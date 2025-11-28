// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("cduffaut");
MODULE_DESCRIPTION("Misc device /dev/fortytwo");

#define DEVICE_NAME "fortytwo"
#define LOGIN "cduffaut"
#define LOGIN_LEN 8

static ssize_t fortytwo_read(struct file *file, char __user *buf,
			      size_t count, loff_t *ppos)
{
	const char *login = LOGIN;
	size_t len = LOGIN_LEN;

	/* Si on a déjà lu, retourner EOF */
	if (*ppos >= len)
		return 0;

	/* Ajuster la taille si nécessaire */
	if (*ppos + count > len)
		count = len - *ppos;

	/* Copier vers l'espace utilisateur */
	if (copy_to_user(buf, login + *ppos, count))
		return -EFAULT;

	*ppos += count;
	return count;
}

static ssize_t fortytwo_write(struct file *file, const char __user *buf,
			       size_t count, loff_t *ppos)
{
	char input[LOGIN_LEN + 1];
	size_t len = count;

	/* Limiter la taille */
	if (len > LOGIN_LEN)
		len = LOGIN_LEN;

	/* Copier depuis l'espace utilisateur */
	if (copy_from_user(input, buf, len))
		return -EFAULT;

	input[len] = '\0';

	/* Retirer le '\n' si présent */
	if (len > 0 && input[len - 1] == '\n')
		input[len - 1] = '\0';

	/* Comparer avec le login */
	if (strcmp(input, LOGIN) == 0) {
		pr_info("fortytwo: Correct login!\n");
		return count;
	}

	pr_info("fortytwo: Invalid login!\n");
	return -EINVAL;
}

static const struct file_operations fortytwo_fops = {
	.owner = THIS_MODULE,
	.read = fortytwo_read,
	.write = fortytwo_write,
};

static struct miscdevice fortytwo_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = DEVICE_NAME,
	.fops = &fortytwo_fops,
	.mode = 0666, /* rw-rw-rw- */
};

static int __init fortytwo_init(void)
{
	int ret;

	ret = misc_register(&fortytwo_device);
	if (ret) {
		pr_err("fortytwo: Failed to register misc device\n");
		return ret;
	}

	pr_info("fortytwo: Device registered at /dev/%s\n", DEVICE_NAME);
	return 0;
}

static void __exit fortytwo_exit(void)
{
	misc_deregister(&fortytwo_device);
	pr_info("fortytwo: Device unregistered\n");
}

module_init(fortytwo_init);
module_exit(fortytwo_exit);
