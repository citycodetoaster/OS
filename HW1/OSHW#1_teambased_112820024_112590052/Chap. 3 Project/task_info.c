#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/pid.h>

#define PROC_NAME "task_info"
#define BUFFER_SIZE 128

static long target_pid = -1;
static ssize_t proc_write(struct file *file, const char __user *usr_buf, size_t count, loff_t *pos) {
    char *k_mem;
    k_mem = kmalloc(count + 1, GFP_KERNEL);
    if (copy_from_user(k_mem, usr_buf, count)) {
        kfree(k_mem);
        return -EFAULT;
    }
    k_mem[count] = '\0';
    if (kstrtol(k_mem, 10, &target_pid) != 0) {
        printk(KERN_INFO "Invalid PID input\n");
    }

    kfree(k_mem);
    return count;
}

static ssize_t proc_read(struct file *file, char __user *usr_buf, size_t count, loff_t *pos) {
    char buffer[BUFFER_SIZE];
    int rv = 0;
    struct task_struct *task;
    struct pid *pid_struct;
    static int completed = 0;

    if (completed) {
        completed = 0;
        return 0;
    }
    completed = 1;
    pid_struct = find_get_pid(target_pid);
    task = pid_task(pid_struct, PIDTYPE_PID);

    if (task != NULL) {
        rv = sprintf(buffer, "command = [%s] pid = [%ld] state = [%u]\n", 
                     task->comm, target_pid, task->__state);
    } else {
        rv = sprintf(buffer, "PID %ld not found.\n", target_pid);
    }

    if (copy_to_user(usr_buf, buffer, rv)) {
        return -EFAULT;
    }

    return rv;
}

static struct proc_ops proc_fops = {
    .proc_read = proc_read,
    .proc_write = proc_write,
};

static int proc_init(void) {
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
