#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <asm/uaccess.h>
#include <linux/jiffies.h>

#define PROC_NAME "seconds"

static unsigned long start_jiffies;

static ssize_t proc_read(struct file *file, char __user *usr_buf, size_t count, loff_t *pos) {
    int rv = 0;
    char buffer[100];
    static int completed = 0;

    if (completed) {
        completed = 0;
        return 0;
    }
    completed = 1;


    unsigned long elapsed_seconds = (jiffies - start_jiffies) / HZ;

    rv = sprintf(buffer, "自模組載入後經過秒數: %lu\n", elapsed_seconds);

    copy_to_user(usr_buf, buffer, rv);

    return rv;
}

static struct proc_ops proc_fops = {
    .proc_read = proc_read,
};

static int proc_init(void) {
    start_jiffies = jiffies;
    proc_create(PROC_NAME, 0666, NULL, &proc_fops);
    printk(KERN_INFO "/proc/%s 已建立\n", PROC_NAME);
    return 0;
}

static void proc_exit(void) {
    remove_proc_entry(PROC_NAME, NULL);
    printk(KERN_INFO "/proc/%s 已移除\n", PROC_NAME);
}

module_init(proc_init);
module_exit(proc_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Seconds Elapsed Kernel Module");
