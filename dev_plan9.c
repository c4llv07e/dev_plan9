#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>

#define LEN(x) (sizeof (x) / sizeof (*x))
#define multiline_str(...) #__VA_ARGS__

static int major;

/* Ascii art from http://shithub.us/smj/rc/HEAD/info.html */
static const char send_msg[] = "                 __\n"
"                /  )\n"
"               /' /    __ \n"
"        _.----'-./  _-\"  )\n"
"      -\"         \"v\"  _-'\n"
"    .\"             'Y\"\n"
"   |                |\n"
"   | o     o        |\n"
"   |  .><.          |\n"
"   |  \"Ll\"         /\n"
"   '.             |\n"
"    |             |\n"
"    \\             )\n"
"    / .          /'\\\n"
"    '-(_/,__.--^--\\\n";

static int cool_init(void);
static void cool_exit(void);
static ssize_t c4_read(struct file *file, char __user *buffer, size_t size, loff_t *off);

static inline size_t min_sz(size_t a, size_t b) {
	return a <= b ? a : b;
}

static ssize_t c4_read(struct file *file, char __user *buffer, size_t size, loff_t *off) {
	size_t copy_size;
	int err;
	if (*off >= LEN(send_msg))
		return 0;
	copy_size = min_sz(size, LEN(send_msg));
	err = copy_to_user(buffer, send_msg, copy_size);
	if (err != 0) {
		printk("error, can't copy to user's memory: %d", err);
		return -EFAULT;
	}
	*off += copy_size;
	return copy_size;
}

static const struct file_operations fsops = {
	.read = c4_read,
};

static char *plan9_devnode(const struct device *dev, umode_t *mode) {
	*mode = 0666;
	return NULL;
}

static const struct class plan9_class = {
	.name = "plan9",
	.devnode = plan9_devnode,
};

static int __init cool_init(void) {
	int ret;
	major = register_chrdev(0, "plan9", &fsops);
	if (major < 0) {
		printk("error, can't register chrdev");
		return major;
	}
	printk("Registered device %d\n", major);
	ret = class_register(&plan9_class);
	if (ret) {
		printk("error, can't register class");
		return ret;
	}
	device_create(&plan9_class, NULL, MKDEV(major, 2), NULL, "plan9");
	printk("Plan9 installed successfully.\n");
	return 0;
}

static void __exit cool_exit(void) {
	device_destroy(&plan9_class, MKDEV(major, 2));
	class_unregister(&plan9_class);
	unregister_chrdev(major, "plan9");
	printk("Plan9 uninstalled.\n");
	return;
}

module_init(cool_init);
module_exit(cool_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("c4llv07e <igor@c4llv07e.xyz>");
MODULE_DESCRIPTION("Plan9 kernelspace");
