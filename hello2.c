#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Viktoriia Pylypchuk");
MODULE_DESCRIPTION("Lab5 - Module hello2");
MODULE_VERSION("1.0");

static uint count = 1;
module_param(count, uint, 0660);
MODULE_PARM_DESC(count, "Number of times to print hello");

static int __init hello2_init(void) {
    uint i;

    if (count == 0) {
        pr_warn("hello2: count is 0, nothing to print\n");
        return 0;
    }

    if (count > 10) {
        pr_err("hello2: count too big! (max = 10)\n");
        return -EINVAL;
    }

    pr_info("hello2: loading, will call print_hello %u times\n", count);
    for (i = 0; i < count; i++)
        print_hello();

    return 0;
}

static void __exit hello2_exit(void) {
    pr_info("hello2: module unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
