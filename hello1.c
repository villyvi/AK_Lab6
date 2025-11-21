#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include "hello1.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Viktoriia Pylypchuk");
MODULE_DESCRIPTION("Lab5 - Module hello1");
MODULE_VERSION("1.0");

struct hello_entry {
    struct list_head list;
    ktime_t start_time;
    ktime_t end_time;
};

static LIST_HEAD(hello_list);

void print_hello(void) {
    struct hello_entry *entry;

    entry = kmalloc(sizeof(*entry), GFP_KERNEL);
    if (!entry) {
        pr_err("hello1: cannot allocate memory for entry\n");
        return;
    }

    entry->start_time = ktime_get();
    pr_info("Hello, world!\n");
    entry->end_time = ktime_get();

    list_add_tail(&entry->list, &hello_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void) {
    pr_info("hello1: module loaded\n");
    return 0;
}

static void __exit hello1_exit(void) {
    struct hello_entry *entry, *tmp;
    pr_info("hello1: module unloading...\n");

    list_for_each_entry_safe(entry, tmp, &hello_list, list) {
        s64 delta = ktime_to_ns(ktime_sub(entry->end_time, entry->start_time));
        pr_info("hello1: print took %lld ns\n", delta);
        list_del(&entry->list);
        kfree(entry);
    }

    pr_info("hello1: module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
