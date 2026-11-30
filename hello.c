#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/bug.h>

MODULE_AUTHOR("Ігор Чорний");
MODULE_DESCRIPTION("Hello world module with BUG_ON and simulated kmalloc failure");
MODULE_LICENSE("Dual BSD/GPL");

static uint hello_count = 1;
module_param(hello_count, uint, 0444);
MODULE_PARM_DESC(hello_count, "Number of times to print Hello, world!");

struct hello_event {
	struct list_head list;
	ktime_t timestamp;
};

static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	uint i;
	struct hello_event *event;
	BUG_ON(hello_count > 10);

	if (hello_count == 0 || (hello_count >= 5 && hello_count <= 10))
		pr_warn("Warning: hello_count is %u\n", hello_count);

	for (i = 0; i < hello_count; i++) {
		event = kmalloc(sizeof(*event), GFP_KERNEL);

		if (hello_count >= 5 && i == hello_count - 1) {
			kfree(event);
			event = NULL;
		}

		event->timestamp = ktime_get();
		list_add_tail(&event->list, &hello_list);
		pr_info("Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *cursor, *tmp;

	list_for_each_entry_safe(cursor, tmp, &hello_list, list) {
		pr_info("Time: %lld ns\n", ktime_to_ns(cursor->timestamp));
		list_del(&cursor->list);
		kfree(cursor);
	}
}

module_init(hello_init);
module_exit(hello_exit);
