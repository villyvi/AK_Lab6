#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/bug.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vicky Pylypchuk");
MODULE_DESCRIPTION("Helloworld module with list and time tracking (unique version)");
MODULE_VERSION("1.0");

static uint times = 1;
module_param(times, uint, 0444);
MODULE_PARM_DESC(times, "Number of 'Helloworld!' messages (uint)");

struct helloworld_event {
    struct list_head list;
    ktime_t timestamp;
};

static LIST_HEAD(helloworld_list);

static int __init helloworld_init(void)
{
    int i;
    struct helloworld_event *record;

    if (times == 0 || (times >= 5 && times <= 10)) {
        pr_warn("helloworld: Увага! times=%u — граничне значення, продовжуємо...\n", times);
    }

    BUG_ON(times > 10);  // Не дозволяємо більше 10

    for (i = 0; i < times; i++) {
        // Симуляція помилки для кожного 5-го елементу
        if (i % 5 == 4) {
            pr_warn("helloworld: Симуляція відмови kmalloc() для події %d\n", i);
            record = NULL;
        } else {
            record = kmalloc(sizeof(*record), GFP_KERNEL);
        }

        BUG_ON(!record);

        record->timestamp = ktime_get();
        list_add_tail(&record->list, &helloworld_list);

        pr_info("Helloworld завантажено, подія №%d, час(ns): %lld\n", i + 1, ktime_to_ns(record->timestamp));
    }

    return 0;
}

static void __exit helloworld_exit(void)
{
    struct helloworld_event *record, *tmp;

    pr_info("Helloworld модуль вивантажується. Вивід часу всіх подій:\n");

    list_for_each_entry_safe(record, tmp, &helloworld_list, list) {
        pr_info("  Подія: час(ns) = %lld\n", ktime_to_ns(record->timestamp));
        list_del(&record->list);
        kfree(record);
    }

    pr_info("=== Модуль успішно завершив роботу ===\n");
}

module_init(helloworld_init);
module_exit(helloworld_exit);
