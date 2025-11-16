/**
    optimization with `__init` and `__exit`
 */
#include <linux/module.h>
#include <linux/kernel.h>

static int __init my_init(void)
{
    printk(KERN_DEBUG "hello: hello world from module\n");
    return  0;
}

static void __exit my_exit(void)
{
    printk(KERN_DEBUG "hello: goodbye from module\n");
    return;
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
