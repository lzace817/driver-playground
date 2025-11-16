#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>

#include <asm/uaccess.h>

#define MESSAGE_LENGTH 80
static char Message[MESSAGE_LENGTH];

#define PROC_ENTRY_FILENAME "sleep"

// ssize_t	(*proc_read)(struct file *, char __user *, size_t, loff_t *);
static ssize_t module_output(struct file *file, char *buf, size_t len, loff_t * offset)
{
    static int finished = 0;
    int i;
    char message[MESSAGE_LENGTH + 30];

    if (finished) {
        finished = 0;
        return 0;
    }

    sprintf(message, "Last input:%s\n", Message);
    for (i = 0; i < len && message[i]; i++)
        put_user(message[i], buf + i);

    finished = 1;
    return i;
}

// ssize_t	(*proc_write)(struct file *, const char __user *, size_t, loff_t *);
static ssize_t module_input(struct file *file, const char *buf, size_t length, loff_t * offset)
{
    int i;

    for (i = 0; i < MESSAGE_LENGTH - 1 && i < length; i++)
        get_user(Message[i], buf + i);

    Message[i] = '\0';

    return i;
}

int Already_Open = 0;
DECLARE_WAIT_QUEUE_HEAD(WaitQ);

// int	(*proc_open)(struct inode *, struct file *);
static int module_open(struct inode *inode, struct file *file)
{
    if ((file->f_flags & O_NONBLOCK) && Already_Open)
        return -EAGAIN;

    try_module_get(THIS_MODULE);

    while (Already_Open) {
        int i, is_sig = 0;

        wait_event_interruptible(WaitQ, !Already_Open);

        for (i = 0; i < _NSIG_WORDS && !is_sig; i++)
            is_sig =
                current->pending.signal.sig[i] & ~current->
                blocked.sig[i];

        if (is_sig) {
            module_put(THIS_MODULE);
            return -EINTR;
        }
    }

    Already_Open = 1;
    return 0;
}

// int	(*proc_release)(struct inode *, struct file *);
int module_close(struct inode *inode, struct file *file)
{
    Already_Open = 0;

    wake_up(&WaitQ);

    module_put(THIS_MODULE);

    return 0;
}


static struct proc_ops File_Ops_4_Our_Proc_File = {
    .proc_read  = module_output,
    .proc_write = module_input,
    .proc_open  = module_open,
    .proc_release = module_close,
};

// static int module_permission(struct inode *inode, int op, struct nameidata *nd)
static int module_permission(struct user_namespace * usern, struct inode *inode, int op)
{
    // struct task_struct kuid_t current
    if (op == 4 || (op == 2 && current->real_cred->uid.val == 0))
        return 0;

    return -EACCES;
}

static struct inode_operations Inode_Ops_4_Our_Proc_File = {
    .permission = module_permission,
};

static struct proc_dir_entry *Our_Proc_File;

int init_module()
{
    // remove_proc_entry proc_root
    Our_Proc_File = proc_create(PROC_ENTRY_FILENAME, 0644, NULL, &File_Ops_4_Our_Proc_File);
    if (Our_Proc_File == NULL) {
        remove_proc_entry(PROC_ENTRY_FILENAME, NULL);
        printk(KERN_ALERT PROC_ENTRY_FILENAME ": Error: Could not initialize /proc/sleep\n");
        return -ENOMEM;
    }

    // Our_Proc_File->owner = THIS_MODULE;
    // Our_Proc_File->proc_iops = &Inode_Ops_4_Our_Proc_File;
    // Our_Proc_File->mode = S_IFREG | S_IRUGO | S_IWUSR;
    // Our_Proc_File->uid = 0;
    // Our_Proc_File->gid = 0;
    // Our_Proc_File->size = 80;
    proc_set_size(Our_Proc_File, MESSAGE_LENGTH);

    printk(KERN_INFO PROC_ENTRY_FILENAME ": /proc/sleep created\n");

    return 0;
}

void cleanup_module()
{
    remove_proc_entry(PROC_ENTRY_FILENAME, NULL);

    printk(KERN_INFO PROC_ENTRY_FILENAME ": /proc/sleep removed\n");
}

MODULE_LICENSE("GPL");