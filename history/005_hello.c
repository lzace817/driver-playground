/**
    now we hot to do character devices...
    the entry point is getting a major number with `alloc_chrdev_region`
    we preemptivelly prepared file operation stubs.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h> // struct file_operations

#define DEVICE_NAME "hello"

static ssize_t  hello_read(struct file *filp,       char *buffer, size_t length, loff_t * offset)
{
    return -EINVAL;
}

static ssize_t hello_write(struct file *filp, const char *buffer, size_t length, loff_t * offset)
{
    return -EINVAL;
}

static int hello_open(struct inode *inode, struct file *file)
{
    return -EINVAL;
}

static int hello_release(struct inode *inode, struct file *file)
{
    return -EINVAL;
}

static struct file_operations hello_ops = {
    .owner   = THIS_MODULE,
    .read    = hello_read,
    .write   = hello_write,
    .open    = hello_open,
    .release = hello_release,
};

static int __init my_init(void)
{
    // alloc_chrdev_region
    // int alloc_chrdev_region(dev_t *, unsigned, unsigned, const char *);

    // register_chrdev_region
    // int register_chrdev_region(dev_t, unsigned, const char *);

    printk(KERN_DEBUG DEVICE_NAME ": hello world from module\n");
    return  0;
}

static void __exit my_exit(void)
{
    printk(KERN_DEBUG DEVICE_NAME ": goodbye from module\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
