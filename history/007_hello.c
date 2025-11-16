/**
    # initializing character device

    So annoying that the source code often have no parameter names.
    Example:

    source:
    ``` C
    void cdev_init(struct cdev *, const struct file_operations *);
    ```

    online doc at https://www.kernel.org/doc/html/latest/core-api/kernel-api.html#c.unregister_chrdev_region
    ``` C
    void cdev_init(struct cdev *cdev, const struct file_operations *fops);
    ```

    ## fops
    this is the actual point where we discover about fops and its dependencies.

 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cdev.h> // cdev_init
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


dev_t device;
int major_no;
struct cdev hello_dev;
static int __init my_init(void)
{
    int res = alloc_chrdev_region(&device, 0, 4, DEVICE_NAME);
    if(res < 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could not alloc chrdev\n");
        return res;
    }

    major_no = MAJOR(device);
    printk(KERN_DEBUG DEVICE_NAME ": allocated major number: %d\n", major_no);

    /*
    void cdev_init(
        struct cdev *cdev,
        const struct file_operations *fops
    );
    */
    cdev_init(&hello_dev, &hello_ops);
    hello_dev.owner = THIS_MODULE;

    /*
    # question
    cdev_ini is not initializing fops fild of cdev?

    # probe
    ``` C
    const void * a1 = hello_dev.ops;
    const void * a2 = &hello_ops;
    printk(KERN_DEBUG DEVICE_NAME ": cdev.ops = %p\n", a1);
    printk(KERN_DEBUG DEVICE_NAME ": hello_ops = %p\n", a2);
    ```

    aswer: yes it is
    we don't need this:
    ``` C
    hello_dev.ops = &hello_ops;
    ```
    */
    return  0;
}

static void __exit my_exit(void)
{
    unregister_chrdev_region(device, 4);
    printk(KERN_DEBUG DEVICE_NAME ": free chrdev number\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
