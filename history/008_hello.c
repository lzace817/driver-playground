/**
    add a char device to the system using the struct preppared earlier
    it seems straight foward, but we musk keep in mind that this is
    when we are open to the public. After cdev_add returns, our callbacks
    will be requested at any moment. Should keep aware about race conditions.

    # tests
    ``` bash
    sudo insmod hello.ko
    cat /proc/devices | grep hello
    sudo mknod bashful c $major 0
    sudo cat ./bashful
    ```

    switch EINVAL -> EPERM on hello_open and test again
    ``` bash
    sudo rmmod hello
    sudo insmod hello.ko
    sudo cat ./bashful
    sudo rmmod hello
    ```
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/cdev.h> // cdev_add cdev_del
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
    return -EINVAL; // experiment with -EPERM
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

    cdev_init(&hello_dev, &hello_ops);
    hello_dev.owner = THIS_MODULE;

    /*
    int cdev_add(
        struct cdev *p,
        dev_t dev,
        unsigned count
    );
    */

    res = cdev_add(&hello_dev, device, 1);
    if(res < 0) {
        printk(KERN_DEBUG DEVICE_NAME ": could not add cdev\n");
        return res;
    }
    return  0;
}

static void __exit my_exit(void)
{
    /*
    void cdev_del(
        struct cdev *p
    );
    */
    cdev_del(&hello_dev);
    unregister_chrdev_region(device, 4);
    printk(KERN_DEBUG DEVICE_NAME ": free chrdev number\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
