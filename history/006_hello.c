/**
    I wish somethig like a manpage for `alloc_chrdev_region`
    but this will do: https://www.kernel.org/doc/html/latest/core-api/kernel-api.html#c.alloc_chrdev_region

    dont need register_chrdev_region when it is dinamically allocated.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h> // alloc_chrdev_region unregister_chrdev_region register_chrdev_region MAJOR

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


dev_t device;
int major_no;
static int __init my_init(void)
{
    /**
    # alloc_chrdev_region

    int alloc_chrdev_region(
        dev_t *dev,
        unsigned baseminor,
        unsigned count,
        const char *name
    );
    */
    int res = alloc_chrdev_region(&device, 0, 4, DEVICE_NAME);
    if(res < 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could not alloc chrdev\n");
        return res;
    }

    major_no = MAJOR(device);
    printk(KERN_DEBUG DEVICE_NAME ": allocated major number: %d\n", major_no);

    // register_chrdev_region
    // int register_chrdev_region(dev_t, unsigned, const char *);

    return  0;
}

static void __exit my_exit(void)
{
    /*
    void unregister_chrdev_region(
        dev_t from,
        unsigned count
    );
    */
    unregister_chrdev_region(device, 4);
    printk(KERN_DEBUG DEVICE_NAME ": free chrdev number\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
