/**
    some refactoring
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>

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

static const struct file_operations hello_ops = {
    .owner   = THIS_MODULE,
    .read    = hello_read,
    .write   = hello_write,
    .open    = hello_open,
    .release = hello_release,
};

typedef struct {
    dev_t       device_no;
    int         major_no;
    struct cdev cdev;
} Hello_Dev;

Hello_Dev dev0;

static int __init my_init(void)
{
    int res = alloc_chrdev_region(&dev0.device_no, 0, 4, DEVICE_NAME);
    if(res < 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could not alloc chrdev\n");
        return res;
    }

    dev0.major_no = MAJOR(dev0.device_no);
    printk(KERN_DEBUG DEVICE_NAME ": allocated major number: %d\n", dev0.major_no);

    cdev_init(&dev0.cdev, &hello_ops);
    dev0.cdev.owner = THIS_MODULE;

    res = cdev_add(&dev0.cdev, dev0.device_no, 1);
    if(res < 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could not add cdev\n");
        return res;
    }
    return  0;
}

static void __exit my_exit(void)
{
    cdev_del(&dev0.cdev);
    unregister_chrdev_region(dev0.device_no, 4);
    printk(KERN_DEBUG DEVICE_NAME ": free chrdev number\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
