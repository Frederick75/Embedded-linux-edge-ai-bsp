// SPDX-License-Identifier: GPL-2.0
#include <linux/etherdevice.h>
#include <linux/module.h>
#include <linux/netdevice.h>
#include <linux/platform_device.h>
static int myeth_open(struct net_device *ndev){ netif_start_queue(ndev); return 0; }
static int myeth_stop(struct net_device *ndev){ netif_stop_queue(ndev); return 0; }
static netdev_tx_t myeth_xmit(struct sk_buff *skb, struct net_device *ndev){ dev_kfree_skb(skb); ndev->stats.tx_packets++; return NETDEV_TX_OK; }
static const struct net_device_ops myeth_ops = { .ndo_open=myeth_open, .ndo_stop=myeth_stop, .ndo_start_xmit=myeth_xmit, };
static int myeth_probe(struct platform_device *pdev){ struct net_device *ndev; ndev=devm_alloc_etherdev(&pdev->dev,0); if(!ndev) return -ENOMEM; ndev->netdev_ops=&myeth_ops; eth_hw_addr_random(ndev); platform_set_drvdata(pdev,ndev); return register_netdev(ndev); }
static int myeth_remove(struct platform_device *pdev){ unregister_netdev(platform_get_drvdata(pdev)); return 0; }
static const struct of_device_id myeth_of_match[] = { { .compatible="mycompany,myeth" }, {} }; MODULE_DEVICE_TABLE(of, myeth_of_match);
static struct platform_driver myeth_driver = { .probe=myeth_probe, .remove=myeth_remove, .driver={ .name="myeth", .of_match_table=myeth_of_match, }, };
module_platform_driver(myeth_driver);
MODULE_LICENSE("GPL");
