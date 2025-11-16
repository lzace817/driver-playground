/**
    I wish there is some kind of man pages
    for `MODULE_LICENSE`, `module_init` and `printk`.
 */

#include <linux/module.h> // MODULE_LICENSE module_init module_exit
#include <linux/kernel.h> // printk KERN_DEBUG

static int my_init(void)
{
    printk(KERN_DEBUG "hello: hello world from module\n");
    return  0;
}

static void my_exit(void)
{
    printk(KERN_DEBUG "hello: goodbye from module\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
