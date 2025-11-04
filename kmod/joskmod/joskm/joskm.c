/*
 * Copyright(C) 2020 Panabit. All rights reserved.
 */
/*
 * joskm.c
 *
 * Jos Linux kernel module provide network interface hook.
 */

#define pr_fmt(fmt) "JOSKM 1.30: " fmt

#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/phy.h>
#include <linux/inetdevice.h>
#include <linux/etherdevice.h>
#include <linux/rtnetlink.h>
#include <asm/io.h>
#include <linux/miscdevice.h>
#include <linux/if_vlan.h>
#include <linux/if_arp.h>
#include <linux/ip.h>
#include <net/ip.h>
#include <linux/tcp.h>
#include <linux/ethtool.h>
#include <linux/highmem.h>
#include <linux/icmp.h>
#include <net/gso.h>

#include <linux/version.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,4,0)
#include <linux/netdevice.h>
#else
#include <linux/skbuff.h>
#endif

#include "jos_netif.h"

#define MAXIFCNT_JOSKM		32
#define JOSKM_QSIZE		300
#define MAXPKTSIZE		1600
#define MCLBYTES		2048

/*
 * NB -- keep jos_netif.h be not tainted by hooks
 * one-on-one with jos_netif_t by net device ifindex
 */
typedef struct {
	const struct net_device_ops *org_netdevops;
	struct net_device_ops *cur_netdevops;
	rx_handler_func_t *org_rxhandler;
	void *org_rxhandler_data;
	netdev_features_t org_features;
} joskm_netif_hooks_t;

static DEFINE_SPINLOCK(_joskm_lock);
#define JOSKM_LOCK() spin_lock_bh(&_joskm_lock)
#define JOSKM_UNLOCK() spin_unlock_bh(&_joskm_lock)

static jos_netif_t *_joskm_netifs = NULL;		/* used for devices operation */
static unsigned long _joskm_netsize = 0;		/* actual buffer length of network interfaces */
static void *_joskm_netkvaddr = NULL;			/* viturl address returned by kmalloc */
static unsigned long _joskm_netmpaddr = 0;		/* physical address */

/* NB: suppose (only support) all network interface in "init_net" net namespace */
#define MAX_PORTCNT		16

typedef struct joskm_port {
#define PORTTYPE_TCP	1
#define PORTTYPE_UDP	2
	int type;
	uint16_t port[MAX_PORTCNT];
	uint16_t low;
	uint16_t high;
} joskm_port_t;

#define JOS_NETIF_PORT_SET _IOWR('N', 10, joskm_port_t)
#define JOS_NETIF_PORT_GET _IOWR('N', 11, joskm_port_t)
static uint16_t _sysport_high = 0;
static uint16_t _sysport_low = 0;
static uint16_t _tcp_ports[MAX_PORTCNT];
static uint16_t _udp_ports[MAX_PORTCNT];

static joskm_netif_hooks_t _joskm_hooks[MAXIFCNT_JOSKM] = {{0}};	/* hooks handlers and data */

static __inline int joskm_ipmatch(struct net_device *osdev, uint32_t ip)
{
	struct in_ifaddr *ifa = ((struct in_device *)rcu_dereference(osdev->ip_ptr))->ifa_list;
	/* TBD: 
	 *     only match the first if exist,
	 *     need to match netdev all ifa list ? 
	 * */
	return (ifa != NULL) ? ifa->ifa_local == ip : 0;
}

static __inline int joskm_portmatch_cust(uint16_t port, uint16_t *array)
{
	int i;

	for (i = 0; i < MAX_PORTCNT; i++) {
		if (array[i] == 0)
			break;

		if (array[i] == port)
			return 1;
	}

	return 0;
}

static __inline int joskm_portmatch(__be16 port, int tcp)
{
	port = ntohs(port);

	return 1;
	return (port >= _sysport_low && port <= _sysport_high)
		|| joskm_portmatch_cust(port, tcp ? _tcp_ports : _udp_ports);
}

static __inline int joskm_invalid_ifidx(int idx)
{
	return (idx < 0 || idx >= MAXIFCNT_JOSKM);
}

static __inline int joskm_isvalid_fromkernel(struct net_device *osdev, __be16 proto, char *network)
{
	struct iphdr *ip;
	struct tcphdr *th;
	struct udphdr *uh;

	switch (ntohs(proto)) {
	case ETH_P_IP:
		ip = (struct iphdr *)network;
		if (ip->protocol == IPPROTO_TCP) {
			th = (struct tcphdr*)(network + (ip->ihl * 4));
			return joskm_portmatch(th->source, 1) && joskm_ipmatch(osdev, ip->saddr);
		}

		if (ip->protocol == IPPROTO_UDP) {
			uh = (struct udphdr *)(network + (ip->ihl * 4));
			return joskm_portmatch(uh->source, 0) && joskm_ipmatch(osdev, ip->saddr);
		}

		if (ip->protocol == IPPROTO_ICMP) return 1;
		return 0;

	case ETH_P_ARP:
		return 1;

	default:
		return 0;
	}
}

/**
 * called with __netif_tx_lock spin lock
 * NOTE: net device driver has pull ETH_HLEN before _netif_receive_skb
 * @return
 *    NETDEV_TX_OK : driver took care of packet --- everything OK
 *    NETDEV_TX_BUSY: tx path was busy --- can not transmit packet, try later
 *    NETDEV_TX_LOCKED: is deprecated
 */
static netdev_tx_t joskm_start_xmit(struct sk_buff *skb, struct net_device *osdev)
{
	jos_netif_t *ifp;
	joskm_netif_hooks_t *hook;
	struct vlan_ethhdr *eth;
	char *network;
	__be16 real_proto;
	int ifidx = osdev->ifindex;

	if (unlikely(joskm_invalid_ifidx(ifidx))) {
		pr_err("netif start xmit interface %s invalid index %d\n", osdev->name, osdev->ifindex);
		dev_kfree_skb(skb);
		return NETDEV_TX_OK;
	}

	ifp = &_joskm_netifs[ifidx];
	hook = &_joskm_hooks[ifidx];
	if (unlikely(ifp->dev != osdev)) {
		pr_err("jos netif start xmit interface %s not match %s\n", osdev->name, ifp->name);
		dev_kfree_skb(skb);
		return NETDEV_TX_OK;
	}

	eth = (struct vlan_ethhdr *)skb->data;
	if (eth->h_vlan_proto == htons(ETH_P_8021Q)) {
		real_proto = eth->h_vlan_encapsulated_proto;
		network = skb->data + VLAN_ETH_HLEN;
	} else {
		real_proto = eth->h_vlan_proto;
		network = skb->data + ETH_HLEN;
	}

	/* Permit all tcp/udp port <= 1024 and kenrel socket port in range and ARP packets out. */
	if (joskm_isvalid_fromkernel(osdev, real_proto, network)) {
		return hook->org_netdevops->ndo_start_xmit(skb, osdev);
	}

	dev_kfree_skb(skb);
	return NETDEV_TX_OK;
}

static __inline int
joskm_isvalid_tokernel(struct net_device *osdev, __be16 proto, char *network, int *copy)
{
	struct iphdr *ip;
	struct tcphdr *th;
	struct udphdr *uh;
	struct icmphdr *icmp;
	char *p;

	switch (ntohs(proto)) {
	case ETH_P_IP:
		ip = (struct iphdr *)network;
		if (ip->protocol == IPPROTO_TCP) {
			th = (struct tcphdr*)(network + (ip->ihl * 4));
			return joskm_portmatch(th->dest, 1) && joskm_ipmatch(osdev, ip->daddr);
		}
		else
		if (ip->protocol == IPPROTO_UDP) {
			uh = (struct udphdr*)(network + (ip->ihl * 4));
			return joskm_portmatch(uh->dest, 0) && joskm_ipmatch(osdev, ip->daddr);
		}
		else
		/* permit non-PANAOS ICMP */
		if (ip->protocol == IPPROTO_ICMP) {
			icmp = (struct icmphdr*)(network + (ip->ihl * 4));
			p = (char *)icmp + sizeof(struct icmphdr);
			if (icmp->type == ICMP_ECHO)
				return joskm_ipmatch(osdev, ip->daddr);
			else
			if ((icmp->type == ICMP_ECHOREPLY && joskm_ipmatch(osdev, ip->daddr))
				&& (p[0] != 'P' || p[1] != 'N' || p[2] != 'P')) {
				*copy = 1;
				return 1;
			}
		}

		return 0;

	case ETH_P_ARP:
		*copy = 1;
		return 1;

	default:
		return 0;
	}
}

/**
 * called with rcu_read_lock
 * @return
 *    RX_HANDLER_CONSUMED: stop kernel process
 *    RX_HANDLER_ANOTHER: do another round in receive path
 *    RX_HANDLER_EXACT: force excat delivery
 *    RX_HANDLER_PASS: normal kernel process
 */
static rx_handler_result_t 
joskm_do_recv(struct sk_buff **pskb)
{
	struct vlan_hdr *vhdr;
	struct sk_buff *skb;
	jos_netif_t *ifp;
	__be16 real_proto;
	u8 *network;
	struct sk_buff *newskb = NULL;
	int inserttag = 0;
	int copy = 0;
	int fragmap = 0;
	int off;
	int ret = RX_HANDLER_CONSUMED;

	skb = *pskb;
	ifp = rcu_dereference(skb->dev->rx_handler_data);
	if (unlikely(ifp == NULL || ifp->dev != skb->dev)) {
		dev_kfree_skb(skb);
		return RX_HANDLER_CONSUMED;
	}

	skb = *pskb = skb_share_check(skb, GFP_ATOMIC);
	if (!skb) return RX_HANDLER_CONSUMED;

	/* AWS ENA liner only store L2 */
	if (((int)(skb_tail_pointer(skb) - skb->data)) <= VLAN_HLEN)
		fragmap = 1;

	if (likely(skb->protocol != htons(ETH_P_8021Q))) {
		real_proto = skb->protocol;
		off = 0;
	} else {
		vhdr = (struct vlan_hdr *)skb->data;
		real_proto = vhdr->h_vlan_encapsulated_proto;
		off = VLAN_HLEN;
	}

	if (fragmap)
		network = kmap_atomic(skb_frag_page(&skb_shinfo(skb)->frags[0]));
	else
		network = skb->data + off;

	if (skb_vlan_tag_present(skb) && (skb->mac_len < VLAN_ETH_HLEN)) {
		/* vlan_untag but does not insert back */
		inserttag = 1;
	}

	if (joskm_isvalid_tokernel(ifp->dev, real_proto, network, &copy)) {
		if (fragmap) {
			kunmap_atomic(network);
			fragmap = 0;
		}

		if (!copy) return RX_HANDLER_PASS;

		if ((newskb = skb_copy(skb, GFP_ATOMIC)) == NULL)
			return RX_HANDLER_PASS;

		/* Copy one to kernel */
		*pskb = newskb;
		ret = RX_HANDLER_PASS;
	}

	if (fragmap)
		kunmap_atomic(network);

	/* skb->data point to mac header (panaos and tag inserting both need) */
	skb_push(skb, skb->data - skb_mac_header(skb));
	if (inserttag) {
		skb = vlan_insert_tag(skb, skb->vlan_proto, skb->vlan_tci);
		/* vlan insert tag freed skb when failed */
		if (unlikely(skb == NULL)) return ret;
	}

	/* set mac len anyway */
	skb_reset_mac_len(skb);

	/* enqueue */
	if (ifp->count < JOSKM_QSIZE) {
		skb->next = NULL;
		JOSKM_LOCK();
		if (ifp->tail != NULL) 
			ifp->tail->next = skb;
		else
			ifp->head = skb;
		ifp->tail = skb;
		ifp->count++;
		JOSKM_UNLOCK();
	}
	else {
		ifp->dropped++;
		dev_kfree_skb(skb);
	}
	return ret;
}

static __inline struct net_device *
joskm_ifmatch(const char *name)
{
	struct net_device *osdev;

	osdev = dev_get_by_name(&init_net, name);
	if (osdev) {
		/* release reference here to make hold/put outside clearly */
		dev_put(osdev);
	}

	return osdev;
}

static int 
joskm_netif_add(jos_netif_t *jifp)
{
	jos_netif_t *ifp;
	joskm_netif_hooks_t *hook;
	struct net_device *osdev;
	struct net_device_ops *netdevops;

	if ((osdev = joskm_ifmatch(jifp->name)) == NULL) {
		pr_err("interface %s not exist\n", jifp->name);
		return -ENODEV;
	}

	if (joskm_invalid_ifidx(osdev->ifindex)) {
		pr_err("interface %s invalid interface index %d\n", osdev->name, osdev->ifindex);
		return -EINVAL;
	}

	ifp = &_joskm_netifs[osdev->ifindex];
	hook = &_joskm_hooks[osdev->ifindex];
	if (ifp->dev != NULL) {
		if (ifp->dev == osdev)
			goto _done;
		pr_err("ERR:interface %s [%s] conflicted\n", osdev->name, ifp->name);
		return -EINVAL;
	}

	if ((netdevops = kmalloc(sizeof(struct net_device_ops), GFP_ATOMIC)) == NULL) {
		pr_err("attach %s alloc memory failed\n", jifp->name);
		return -ENOMEM;
	}

	JOSKM_LOCK();
	strcpy(ifp->name, jifp->name);
	ifp->dev = osdev;
	ifp->index = osdev->ifindex;
	ifp->cur = NULL;
	ifp->head = NULL;
	ifp->tail = NULL;
	ifp->count = 0;
	ifp->dropped = 0;
	ifp->rxfail = 0;
	ifp->txfail = 0;
	hook->cur_netdevops = netdevops;
	JOSKM_UNLOCK();

	rtnl_lock();

	/* hook rx */
	hook->org_rxhandler = rcu_dereference(osdev->rx_handler);
	hook->org_rxhandler_data = rcu_dereference(osdev->rx_handler_data);
	netdev_rx_handler_unregister(osdev);
	/* TBD -- synchronized, ignore the only busy bad case */
	netdev_rx_handler_register(osdev, joskm_do_recv, ifp);

	/* hook tx */
	hook->org_netdevops = osdev->netdev_ops;
	memcpy(hook->cur_netdevops, hook->org_netdevops, sizeof(struct net_device_ops));
	hook->cur_netdevops->ndo_start_xmit = joskm_start_xmit;
	osdev->netdev_ops = hook->cur_netdevops;

	/* currently active device features */
	hook->org_features = osdev->features;
	/* disable gro */
	osdev->wanted_features &= ~(NETIF_F_GRO & osdev->hw_features);
	netdev_update_features(osdev);

	dev_set_promiscuity(osdev, 1);
	dev_hold(osdev);
	rtnl_unlock();

_done:
	*jifp = *ifp;
	return 0;
}

static int 
joskm_netif_remove(jos_netif_t *jifp)
{
	jos_netif_t *ifp;
	struct sk_buff *head, *cur, *skb;
	struct net_device *osdev;
	struct net_device_ops *netdevops; 
	joskm_netif_hooks_t *hook;

	if ((osdev = joskm_ifmatch(jifp->name)) == NULL) {
		pr_err("interface %s not exist\n", jifp->name);
		return -ENODEV;
	}

	if (joskm_invalid_ifidx(osdev->ifindex)) {
		pr_err("interface %s invalid interface index %d\n", osdev->name, osdev->ifindex);
		return -EINVAL;
	}

	ifp = &_joskm_netifs[osdev->ifindex];
	hook = &_joskm_hooks[osdev->ifindex];
	if (ifp->dev != osdev) {
		pr_err("ERR:interface not same\n");
		return -EINVAL;
	}

	rtnl_lock();
	dev_set_promiscuity(osdev, -1);

	/* tx */
	osdev->netdev_ops = hook->org_netdevops;
	hook->org_netdevops = NULL;

	/* rx */
	netdev_rx_handler_unregister(osdev);
	netdev_rx_handler_register(osdev, hook->org_rxhandler, hook->org_rxhandler_data);
	hook->org_rxhandler = NULL;
	hook->org_rxhandler_data = NULL;

	/* features */
	osdev->wanted_features = hook->org_features;
	netdev_update_features(osdev);

	dev_put(osdev);
	rtnl_unlock();

	JOSKM_LOCK();
	ifp->dev = NULL;
	ifp->name[0] = '\0';
	ifp->count = 0;
	ifp->dropped = 0;
	ifp->rxfail = 0;
	ifp->txfail = 0;
	head = ifp->head;
	ifp->head = ifp->tail = NULL;
	cur = ifp->cur;
	ifp->cur = NULL;
	netdevops = hook->cur_netdevops;
	hook->cur_netdevops = NULL;
	JOSKM_UNLOCK();

	while ((skb = head) != NULL) {
		head = skb->next;
		dev_kfree_skb(skb);
	}

	while ((skb = cur) != NULL) {
		cur = skb->next;
		dev_kfree_skb(skb);
	}

	if (netdevops) {
		kfree(netdevops);
	}

	*jifp = *ifp;
	return 0;
}

/* misc device */
static long joskm_ioctl(struct file *filp, unsigned int cmd, unsigned long arg);
static int joskm_mmap(struct file *filep, struct vm_area_struct *vma);
static ssize_t joskm_read(struct file *file, char __user *buf, size_t count, loff_t *ppos);
static ssize_t joskm_write(struct file *filp, const char __user *buf, size_t count, loff_t *offp);
static loff_t joskm_llseek(struct file *file, loff_t offset, int whence);


static const struct file_operations _joskm_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = joskm_ioctl,
	.mmap = joskm_mmap,
	.read = joskm_read,
	.write = joskm_write,
	.llseek = joskm_llseek,
};

#define TOSHDEV_MINOR	181
static struct miscdevice _joskm_miscdev = {
	TOSHDEV_MINOR,
	"jos",
	&_joskm_fops,
};

static int joskm_mmap(struct file *filep, struct vm_area_struct *vma)
{
	int ret = 0;
	unsigned long pfn_start = (virt_to_phys(_joskm_netkvaddr) >> PAGE_SHIFT) + vma->vm_pgoff;
	unsigned long size = vma->vm_end - vma->vm_start;

	//vma->vm_flags |= VM_IO;
	vm_flags_set(vma, VM_READ | VM_WRITE | VM_IO);
	ret = remap_pfn_range(vma, vma->vm_start, pfn_start, size, vma->vm_page_prot);
	if (ret) {
		pr_err("netif mmap : remap pfn ragnge failed [%lx -- %lx]\n", vma->vm_start, vma->vm_end);
	}

	return ret;
}

/*
 * Copy SKB data to user space
 * @return: number of bytes copied(SUCCESS) or -1(FAILED) .
 */
static __inline int 
joskm_skb_copy(struct sk_buff *skb, char __user *dst, int len)
{
	int err;
	int i, off, left;
	int fragsize, fragcnt;
	u8 *vaddr;
	skb_frag_t *frag;

	/* Copy liner data */
	off = skb_tail_pointer(skb) - skb->data;
	off = off < len ? off : len;
	if (copy_to_user(dst, skb->data, off)) {
		pr_err("copy skb to user failed\n");
		return -1;
	}

	/* Copy nonliner data if exist. */
	if ((fragcnt = skb_shinfo(skb)->nr_frags) > 0) {
		left = len - off;
		for (i = 0; i < fragcnt && left > 0; i++) {
			frag = &skb_shinfo(skb)->frags[i];
			fragsize = skb_frag_size(frag);
			if (fragsize > left) fragsize = left;
			vaddr = kmap_atomic(skb_frag_page(frag));
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,4,55)
			err = copy_to_user(dst + off, vaddr + frag->bv_offset, fragsize);
#else
			err = copy_to_user(dst + off, vaddr + frag->page_offset, fragsize);
#endif
			kunmap_atomic(vaddr);
			if (err) {
				pr_err("Copy nonlinear to user failed\n");
				return -1;
			}
			off  += fragsize;
			left -= fragsize;
		}
	}

	return off;
}

static loff_t joskm_llseek(struct file *file, loff_t offset, int whence)
{
	loff_t newpos;

	switch (whence) {
	case SEEK_SET:
		newpos = offset;
		break;
	case SEEK_CUR:
		newpos = file->f_pos + offset;
		break;
	case SEEK_END:
		return -EINVAL;
	default:
		return -EINVAL;
	}

	if (newpos < 0 || newpos >= MAXIFCNT_JOSKM) {
		return -EINVAL;
	}

	file->f_pos = newpos;
	return newpos;
}

static ssize_t 
joskm_read(struct file *filep, char __user *buf, size_t count, loff_t *ppos)
{
	jos_netif_t *ifp;
	struct sk_buff *skb, *segs, *tail;
	int len, ifidx;
	struct skb_shared_info *sinfo;

	ifidx = *ppos;
	if (joskm_invalid_ifidx(ifidx)) {
		pr_err("%s:invalid incoming interface index %d\n", __func__, ifidx);
		return -EINVAL;
	}

	ifp = &_joskm_netifs[ifidx];
	if (ifp->cur == NULL && ifp->head != NULL) {
		JOSKM_LOCK();
		ifp->cur = ifp->head;
		ifp->head = NULL;
		ifp->tail = NULL;
		ifp->count = 0;
		JOSKM_UNLOCK();
	}

	if ((skb = ifp->cur) != NULL) {
		ifp->cur = skb->next;
		skb->next = NULL;
		if (unlikely(skb->len > count)) {
			/* check segment size first */
			sinfo = skb_shinfo(skb);
			if (unlikely(sinfo->gso_size > count)) {
				/* nothing can be done */
				dev_kfree_skb(skb);
				ifp->rxfail++;
				return 0;
			}

			/* do segment */
			segs = skb_gso_segment(skb, 0);
			dev_kfree_skb(skb);
			if (unlikely(IS_ERR(segs))) {
				ifp->rxfail++;
				return -EFAULT;
			}

			/* link new segment skbs */
			skb = segs;
			do {
				tail = segs;
				segs = segs->next;
			} while(segs);
			tail->next = ifp->cur;
			ifp->cur = skb->next;
			skb->next = NULL;
		}

		len = joskm_skb_copy(skb, buf, count);
		dev_kfree_skb(skb);
		if (len < 0) {
			ifp->rxfail++;
			return -EFAULT;
		}

		return len;
	}

	return 0;
}

/* default txq fallback */
static u16 
joskm_pick_tx(struct net_device *dev, struct sk_buff *skb)
{
	return 0;
}

static ssize_t 
joskm_write(struct file *filp, const char __user *buf, size_t count, loff_t *offp)
{
	u16 txqid;
	struct netdev_queue *txq;
	struct net_device *osdev;
	struct sk_buff *skb;
	jos_netif_t *ifp;
	int ifidx = *offp;

	if (joskm_invalid_ifidx(ifidx)) {
		pr_err("invalid incoming interface index %d\n", ifidx);
		return -EINVAL;
	}

	ifp = &_joskm_netifs[ifidx];
	if (ifp->dev == NULL) {
		pr_err("interface %d not added\n", ifidx);
		return -EINVAL;
	}

	if (count > MAXPKTSIZE) {
		pr_err("TX data size too large %lu\n", count);
		return -EINVAL;
	}

	skb = netdev_alloc_skb_ip_align(ifp->dev, MCLBYTES);
	if (unlikely(skb == NULL)) {
		ifp->dropped++;
		pr_info("netdev_alloc_skb_ip_align fail");
		return -EFAULT;
	}

	if (copy_from_user(skb->data, buf, count)) {
		ifp->txfail++;
		pr_info("copy_from_user in joskm_write fail\n");
		dev_kfree_skb(skb);
		return -EFAULT;
	}

	/* NB: it's safe */
	__skb_put(skb, count);

	/* L2 device */
	skb_reset_mac_header(skb);

	rcu_read_lock_bh();
	osdev = ifp->dev;

	/* pick txq */
	if (osdev->netdev_ops->ndo_select_queue) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,4,55)
		txqid = osdev->netdev_ops->ndo_select_queue(osdev, skb, NULL);
#else
		txqid = osdev->netdev_ops->ndo_select_queue(osdev, skb, NULL, joskm_pick_tx);
#endif
	} else {
		txqid = joskm_pick_tx(osdev, skb);
	}

	skb_set_queue_mapping(skb, txqid);
	txq = netdev_get_tx_queue(osdev, txqid);

	HARD_TX_LOCK(osdev, txq, smp_processor_id());	/* because BHs are off */

	_joskm_hooks[ifidx].org_netdevops->ndo_start_xmit(skb, osdev);

	HARD_TX_UNLOCK(osdev, txq);

	rcu_read_unlock_bh();

	return count;
}

static long 
joskm_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int ret;
	jos_netif_t ifp;
	jos_ifmac_t ifmac;
	jos_ifstatus_t ifstatus;
	struct net_device *osdev;
	struct ethtool_link_ksettings link_ksettings;
#if LINUX_VERSION_CODE < KERNEL_VERSION(5,4,55)
	struct ethtool_cmd ecmd;
#endif
	joskm_port_t ports;
	switch (cmd) {
	case JOS_NETIF_ADD:
		if (copy_from_user(&ifp, (void __user *)arg, sizeof(jos_netif_t))) {
			pr_err("copy JOS_NETIF_ADD args from user failed\n");
			return -EFAULT;
		}

		ret = joskm_netif_add(&ifp);
		if (copy_to_user((void __user *)arg, &ifp, sizeof(jos_netif_t))) {
			pr_err("copy JOS_NETIF_ADD args to user failed\n");
			return -EFAULT;
		}

		return ret;

	case JOS_NETIF_RMV:
		if (copy_from_user(&ifp, (void __user *)arg, sizeof(jos_netif_t))) {
			pr_err("copy JOS_NETIF_RMV args from user failed\n");
			return -EFAULT;
		}

		ret = joskm_netif_remove(&ifp);
		if (copy_to_user((void __user *)arg, &ifp, sizeof(jos_netif_t))) {
			pr_err("copy JOS_NETIF_RMV args to user failed\n");
			return -EFAULT;
		}

		return ret;

	case JOS_NETIF_ADDR:
		if (copy_to_user((void __user *)arg, &_joskm_netmpaddr, sizeof(unsigned long))) {
			pr_err("copy JOS_NETIF_ADDR args to user failed\n");
			return -EFAULT;
		}

		return 0;

	case JOS_NETIF_SIZE:
		if (copy_to_user((void __user *)arg, &_joskm_netsize, sizeof(unsigned long))) {
			pr_err("copy JOS_NETIF_SIZE args to user failed\n");
				return -EFAULT;
		}

		return 0;

	case JOS_NETIF_MAC:
		if (copy_from_user(&ifmac, (void __user *)arg, sizeof(jos_ifmac_t))) {
			pr_err("copy JOS_NETIF_MAC args from user failed\n");
			return -EFAULT;
		}

		osdev = joskm_ifmatch(ifmac.ifname);
		if (osdev == NULL) {
			pr_err("JOS_NETIF_MAC interface %s not found\n", ifmac.ifname);
			return -EINVAL;
		}

		memcpy(ifmac.mac, osdev->dev_addr, sizeof(ifmac.mac));
		if (copy_to_user((void __user *)arg, &ifmac, sizeof(jos_ifmac_t))) {
			pr_err("copy JOS_NETIF_MAC args to user failed\n");
			return -EFAULT;
		}

		return 0;

	case JOS_NETIF_STATUS:
		if (copy_from_user(&ifstatus, (void __user *)arg, sizeof(jos_ifstatus_t))) {
			pr_err("copy JOS_NETIF_STATUS args from user failed\n");
			return -EFAULT;
		}

		osdev = joskm_ifmatch(ifstatus.ifname);
		if (osdev == NULL) {
			pr_err("JOS_NETIF_STATUS interface %s not found\n", ifstatus.ifname);
			return -EINVAL;
		}

		/* fix interface link state */
		ifstatus.linkactive = netif_running(osdev) && (netif_oper_up(osdev) || netif_carrier_ok(osdev));

		/* try to find a valid link speed */
		if (osdev->ethtool_ops && osdev->ethtool_ops->get_link_ksettings
				&& (!osdev->ethtool_ops->get_link_ksettings(osdev, &link_ksettings))) {
			ifstatus.baudrate = link_ksettings.base.speed;
#if LINUX_VERSION_CODE < KERNEL_VERSION(5,4,55)
		} else if (osdev->ethtool_ops && osdev->ethtool_ops->get_settings 
				&& (!osdev->ethtool_ops->get_settings(osdev, &ecmd))) {
			ifstatus.baudrate = ethtool_cmd_speed(&ecmd);
#endif
		} else if (osdev->phydev) {
			ifstatus.baudrate = osdev->phydev->speed;
		} else {
			ifstatus.baudrate = 0;
		}

		if (copy_to_user((void __user *)arg, &ifstatus, sizeof(jos_ifstatus_t))) {
			pr_err("copy JOS_NETIF_STATUS to user failed\n");
			return -EFAULT;
		}

		return 0;

	case JOS_NETIF_PORT_GET:
		if (copy_from_user(&ports, (void __user *)arg, sizeof(joskm_port_t))) {
			pr_err("copy JOS_NETIF_PORT_GET args from user failed\n");
			return -EFAULT;
		}

		memcpy(ports.port, ports.type == PORTTYPE_TCP ? _tcp_ports : _udp_ports,
			sizeof(_tcp_ports));
		ports.low = _sysport_low;
		ports.high = _sysport_high;

		if (copy_to_user((void __user *)arg, &ports, sizeof(ports))) {
			pr_err("copy JOS_NETIF_PORT_GET to user failed\n");
			return -EFAULT;
		}

		return 0;

	case JOS_NETIF_PORT_SET:
		if (copy_from_user(&ports, (void __user *)arg, sizeof(joskm_port_t))) {
			pr_err("copy JOS_NETIF_PORT_SET args from user failed\n");
			return -EFAULT;
		}

		memcpy(ports.type == PORTTYPE_TCP ? _tcp_ports : _udp_ports, ports.port,
			sizeof(_tcp_ports));

		return 0;
	}

	return -EINVAL;
}

static int __init 
joskm_minit(void)
{
	int err;
	int high, low;

	/* fix up interface length */
	_joskm_netsize = sizeof(jos_netif_t) * MAXIFCNT_JOSKM;
	if (_joskm_netsize < 4096) {
		_joskm_netsize = 4096;
	} else if (_joskm_netsize < 8192) {
		_joskm_netsize = 8192;
	} else {
		pr_err("Invalid netif size %lu\n", _joskm_netsize);
		return -EINVAL;
	}

	_joskm_netkvaddr = kzalloc(_joskm_netsize, GFP_USER);
	if (_joskm_netkvaddr == NULL) {
		pr_err("Alloc netif memory(%lu) failed\n", _joskm_netsize);
		return -ENOMEM;
	}

	_joskm_netmpaddr = virt_to_phys(_joskm_netkvaddr);
	_joskm_netifs = _joskm_netkvaddr;
	pr_info("netifs %p ====> %p\n", _joskm_netkvaddr, (void *)_joskm_netmpaddr);

	/* register devfs */
	err = misc_register(&_joskm_miscdev);
	if (err) {
		kfree(_joskm_netkvaddr);
		pr_err("register misc failed [%d]\n", err);
		return err;
	}

	/* port init */
	inet_get_local_port_range(&init_net, &low, &high);
	_sysport_high = (uint16_t)high;
	_sysport_low = (uint16_t)low;
	memset(_tcp_ports, 0, sizeof(_tcp_ports));
	memset(_udp_ports, 0, sizeof(_udp_ports));
	_tcp_ports[0] = 22;
	_tcp_ports[1] = 443;
	_tcp_ports[2] = 80;

	pr_info("Network Interface Start\n");

	return 0;
}

static void __exit 
joskm_fini(void)
{
	int i;

	for (i = 0; i < MAXIFCNT_JOSKM; i++) {
		if (_joskm_netifs[i].dev != NULL) {
			joskm_netif_remove(&_joskm_netifs[i]);
		}
	}

	if (_joskm_netkvaddr) {
		kfree(_joskm_netkvaddr);
		_joskm_netkvaddr = NULL;
	}

	misc_deregister(&_joskm_miscdev);

	pr_info("Network interfaces Stop\n");
}

module_init(joskm_minit);
module_exit(joskm_fini);
MODULE_AUTHOR("www.panabit.com");
MODULE_DESCRIPTION("Panabit Linux Kernel Module");
MODULE_LICENSE("GPL");

