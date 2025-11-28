// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/usb.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Cecile Duffaut");
MODULE_DESCRIPTION("USB Keyboard Hotplug Module");

/* USB HID Keyboard: Class=3, SubClass=1, Protocol=1 */
static const struct usb_device_id usb_kbd_id_table[] = {
	{
		.match_flags = USB_DEVICE_ID_MATCH_INT_CLASS |
			       USB_DEVICE_ID_MATCH_INT_SUBCLASS |
			       USB_DEVICE_ID_MATCH_INT_PROTOCOL,
		.bInterfaceClass = 3,    /* HID */
		.bInterfaceSubClass = 1, /* Boot Interface */
		.bInterfaceProtocol = 1, /* Keyboard */
	},
	{ } /* Terminating entry */
};

MODULE_DEVICE_TABLE(usb, usb_kbd_id_table);

static int usb_kbd_probe(struct usb_interface *interface,
			 const struct usb_device_id *id)
{
	pr_info("Hello world! USB keyboard detected\n");
	return 0;
}

static void usb_kbd_disconnect(struct usb_interface *interface)
{
	pr_info("Cleaning up module. USB keyboard disconnected\n");
}

static struct usb_driver usb_kbd_driver = {
	.name = "usb_keyboard_hello",
	.id_table = usb_kbd_id_table,
	.probe = usb_kbd_probe,
	.disconnect = usb_kbd_disconnect,
};

static int __init usb_kbd_init(void)
{
	int ret;

	ret = usb_register(&usb_kbd_driver);
	if (ret)
		pr_err("Failed to register USB driver\n");
	else
		pr_info("USB keyboard driver registered\n");

	return ret;
}

static void __exit usb_kbd_exit(void)
{
	usb_deregister(&usb_kbd_driver);
	pr_info("USB keyboard driver unregistered\n");
}

module_init(usb_kbd_init);
module_exit(usb_kbd_exit);
