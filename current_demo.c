#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/preempt.h>
#include <linux/cred.h>
#include <linux/uidgid.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Demo");
MODULE_DESCRIPTION("Demonstrate current and process context");

static void show_ctx(const char *where)
{
    uid_t uid  = from_kuid(&init_user_ns, current_uid());
    uid_t euid = from_kuid(&init_user_ns, current_euid());

    pr_info("---- %s ----\n", where);

    if (!in_task()) {
        pr_alert("Running in interrupt context (unexpected!)\n");
        return;
    }

    pr_info("Process name : %s\n", current->comm);
    pr_info("PID          : %d\n", task_pid_nr(current));
    pr_info("TGID         : %d\n", task_tgid_nr(current));
    pr_info("UID          : %u\n", uid);
    pr_info("EUID         : %u\n", euid);
    pr_info("State        : %c\n", task_state_to_char(current));
    pr_info("task_struct  : %pK\n", current);
    pr_info("kernel stack : %pK\n", current->stack);
}

static int __init current_demo_init(void)
{
    show_ctx("module init");
    return 0;
}

static void __exit current_demo_exit(void)
{
    show_ctx("module exit");
}

module_init(current_demo_init);
module_exit(current_demo_exit);
