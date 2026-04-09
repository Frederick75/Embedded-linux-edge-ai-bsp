// SPDX-License-Identifier: GPL-2.0
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/platform_device.h>
static struct miscdevice mynpu_misc = { .minor = MISC_DYNAMIC_MINOR, .name = "mynpu", };
static int mynpu_probe(struct platform_device *pdev){ return misc_register(&mynpu_misc); }
static int mynpu_remove(struct platform_device *pdev){ misc_deregister(&mynpu_misc); return 0; }
static const struct of_device_id mynpu_of_match[] = { { .compatible="mycompany,mynpu" }, {} }; MODULE_DEVICE_TABLE(of, mynpu_of_match);
static struct platform_driver mynpu_driver = { .probe=mynpu_probe, .remove=mynpu_remove, .driver={ .name="mynpu", .of_match_table=mynpu_of_match, }, };
module_platform_driver(mynpu_driver);
MODULE_LICENSE("GPL");
