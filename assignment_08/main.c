// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Louis Solofrizzo <louis@ne02ptzero.me>");
MODULE_DESCRIPTION("String reverser module");

static char str[PAGE_SIZE];

static ssize_t myfd_read(struct file *fp, char __user *user,
			 size_t size, loff_t *offs)
{
	ssize_t ret;
	char *tmp;
	size_t len;
	int i, t;

	len = strlen(str);
	if (len == 0)
		return 0;

	tmp = kmalloc(len + 1, GFP_KERNEL);
	if (!tmp)
		return -ENOMEM;

	/* Reverse the string */
	for (t = len - 1, i = 0; t >= 0; t--, i++)
		tmp[i] = str[t];

	tmp[i] = '\0';

	ret = simple_read_from_buffer(user, size, offs, tmp, len);
	kfree(tmp);

	return ret;
}

static ssize_t myfd_write(struct file *fp, const char __user *user,
			  size_t size, loff_t *offs)
{
	ssize_t res;

	if (size >= PAGE_SIZE)
		return -EINVAL;

	res = simple_write_to_buffer(str, PAGE_SIZE - 1, offs, user, size);
	if (res < 0)
		return res;

	str[res] = '\0';
	return res;
}

static const struct file_operations myfd_fops = {
	.owner = THIS_MODULE,
	.read = myfd_read,
	.write = myfd_write,
};

static struct miscdevice myfd_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "reverse",
	.fops = &myfd_fops,
};

static int __init myfd_init(void)
{
	int retval;

	retval = misc_register(&myfd_device);
	if (retval) {
		pr_err("reverse: Failed to register misc device\n");
		return retval;
	}

	pr_info("reverse: Device registered at /dev/reverse\n");
	return 0;
}

static void __exit myfd_cleanup(void)
{
	misc_deregister(&myfd_device);
	pr_info("reverse: Device unregistered\n");
}

module_init(myfd_init);
module_exit(myfd_cleanup);
