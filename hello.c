/**
    # testing
    ```
    echo "foo bar" | sudo tee -a ./hello
    sudo cat ./hello
    ```

    # known issue:
    write a big message and then write a small message
    I guess this is why trunc is necessary
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>

#define DEVICE_NAME "hello"
#define BUFFER_CAP 128

typedef struct {
    dev_t       device_no;
    int         major_no;
    struct cdev cdev;
    int         buffer_size;
    char buffer[BUFFER_CAP];

} Hello_Dev;

Hello_Dev dev0;

static ssize_t  hello_read(struct file *filp,       char *buffer, size_t length, loff_t * offset)
{
    if (*offset >= dev0.buffer_size) return 0;
    if (*offset + length > dev0.buffer_size) length = dev0.buffer_size - *offset;

    /*
    unsigned long copy_to_user(
        void __user *to,
        const void *from,
        unsigned long n
    );
    */

    unsigned long unc = copy_to_user(buffer, dev0.buffer + *offset, length);
    ssize_t result = length - unc;
    *offset += result;

    if(!result)
        printk(KERN_DEBUG DEVICE_NAME ": nothing to read now\n");

    if(!result && (filp->f_flags & O_NONBLOCK)) {
        return -EAGAIN;
    }

    return result;
}

static ssize_t hello_write(struct file *filp, const char *buffer, size_t length, loff_t * offset)
{
    if(*offset >= BUFFER_CAP) return 0;

    if(*offset + length > BUFFER_CAP) length = BUFFER_CAP - *offset;

    /*
    unsigned long copy_from_user(
        void *to,
        const void __user *from,
        unsigned long n
    );
    */
    unsigned long unc = copy_from_user(dev0.buffer + *offset, buffer, length);

    ssize_t result = length - unc;

    if (result == 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could copy_from_user\n");
        return -EFAULT;
    }

    *offset += result;
    dev0.buffer_size += result;

    return result;
}

static int hello_open(struct inode *inode, struct file *file)
{
    printk(KERN_DEBUG DEVICE_NAME ": open 1 more time\n");
    try_module_get(THIS_MODULE);
    return 0;
}

static int hello_release(struct inode *inode, struct file *file)
{
    printk(KERN_DEBUG DEVICE_NAME ": close 1 more time\n");
    module_put(THIS_MODULE);
    return 0;
}

static const struct file_operations hello_ops = {
    .owner   = THIS_MODULE,
    .read    = hello_read,
    .write   = hello_write,
    .open    = hello_open,
    .release = hello_release,
};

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

    dev0.buffer_size = 0;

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
