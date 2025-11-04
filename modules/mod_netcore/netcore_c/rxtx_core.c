#define _GNU_SOURCE
#include "modules.h"
#include "rsn_def.h"
#include "rsn_xml.h"
#include "rsn_log.h"
#include "rsn_cmd.h"
#include "rsn_hooker.h"
#include "rsn_mempool.h"
#include "rsn_ether.h"
#include "mqueue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <arpa/inet.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <pthread.h>
#include <errno.h>

// 确保与驱动中的定义一致
typedef struct jos_netif
{
	char		name[16];
	void		*dev;
	int		index;
	void		*cur;
	void		*head;
	void		*tail;
	int		count;
	int		dropped;
	int		rxfail;
	int		txfail;
} jos_netif_t;

typedef struct iflinux
{
	/*
	* XXX: should be first field.
	*/
	struct ifnet	ifnet;
	jos_netif_t	*netif;
	tRsnMutex 	mtx;
	int		jifidx;
	int		maxlen;
	struct iflinux* next;
} iflinux_t;

typedef struct rxtx_stat_s
{
	rsn_u8		recv_pkts;
	rsn_u8		recv_fail;
	rsn_u8		recv_bytes;
	rsn_u8		xmit_pkts;
	rsn_u8		xmit_fail;
	rsn_u8		xmit_bytes;
} rxtx_stat_t;

typedef struct
{
	char 		ifname[128];
	int		ifindex;
	rsn_u1		portid;
	rsn_u1		rxtx_mode;
#define	RX_MODE		0x01
#define	TX_MODE		0x02
#define	RXTX_MODE	0x03
	rsn_u1		cpunum;
	rxtx_stat_t	rxtx_stat;
	struct mqueuebatch *rxtx_quen;
} ifnet_t;

typedef struct
{
	rsn_u1 eth_num;
#define MAX_ETH_NUM 4
	ifnet_t eth[MAX_ETH_NUM];
} suna_eth_t;

typedef struct suna_mgr_s
{
	rsn_u4	pkt_sz;
	char	pkts[2048];
}suna_mgr_t;

// 从内核模块头文件中提取的结构定义
#define MAXIFCNT_JOSKM 32
#define JOS_NETIF_ADD 		_IOWR('N', 1, jos_netif_t)
#define JOS_NETIF_RMV		_IOWR('N', 2, jos_netif_t)
#define JOS_NETIF_ADDR		_IOWR('N', 3, unsigned long)
#define JOS_NETIF_SIZE		_IOWR('N', 4, int)
#define JOS_NETIF_LINKSTATE	_IOWR('N', 5, int)
#define JOS_NETIF_MAC		_IOWR('N', 6, jos_ifmac_t)
#define JOS_NETIF_STATUS	_IOWR('N', 7, jos_ifstatus_t)

static int	_suna_ifnet_fd			= -1;
static rsn_u8	_suna_netif_size 		= 0;
static rsn_u8	_suna_netif_addr		= 0;

static jos_netif_t *_suna_netif_map		= NULL;
static suna_eth_t *_suna_eth			= NULL;
#define SUNA_QUEN_SIZE	1024
static struct mqueuebatch* _suna_rxtx_quen	= NULL;

jos_netif_t *_suna_netifs	= NULL;

struct ifnet*
rsn_ifalloc(char *ifname, int size)
{
	int total;
	struct ifnet *ifp;

	total = size + sizeof(struct ifextdata);
	if ((ifp = malloc(total)) != NULL) {
		ifp->if_softc = ifp;
		ifp->if_extdata = (struct ifextdata*)(((char*)ifp) + size);
	}
	return ifp;
}

static int
rxtx_add_interface()
{
#define JOS_DEV_PATH		"/dev/jos"
	_suna_ifnet_fd = open(JOS_DEV_PATH, O_RDWR);
	if (_suna_ifnet_fd < 0) {
		rsn_log_warn("Failed to open device fd [%s]", JOS_DEV_PATH);
		return -1;
	}


	if (ioctl(_suna_ifnet_fd, JOS_NETIF_ADDR, &_suna_netif_addr) < 0) {
		rsn_log_warn("Failed to get netif address!");
		close(_suna_ifnet_fd);
		return -1;
	}

	if (ioctl(_suna_ifnet_fd, JOS_NETIF_SIZE, &_suna_netif_size) < 0) {
		rsn_log_warn("Failed to get netif size!");
		close(_suna_ifnet_fd);
		return -1;
	}

	_suna_netifs = rsn_mmapro(_suna_netif_addr, _suna_netif_size);
	if (_suna_netifs != NULL) {
		printf("/dev/mem: _jos_netif_addr=%p, size=%d ->%p\n",
			(void*)_suna_netif_addr, _suna_netif_size, _suna_netifs);
	}
	else {
		_suna_netifs = rsn_linux_mmap(_suna_ifnet_fd, _suna_netif_size);
		if (_suna_netifs == NULL) {
			printf("\t%s: fail to mmap control block\n", __func__);
			return -1;
		}
	}

	int idx = 0;
	iflinux_t *iflinux;
	jos_netif_t jif;
	struct ifnet *ifp;
	
	for (idx = 0; idx < _suna_eth.eth_num; idx++) {
		iflinux = (iflinux_t*)rsn_ifalloc(sizeof(*iflinux));
		if (iflinux == NULL) {
			printf("%s: no memory\n", __func__);
			return -1;
		}
		bzero(&jif, sizeof(jif));
		strcpy(jif.name, _suna_eth.eth[idx].ifname);
		if (ioctl(_suna_ifnet_fd, JOS_NETIF_ADD, &jif, sizeof(jif)) != 0) {
			printf("\tfail to activate interface %s\n", _suna_eth.eth[idx].ifname);
			return -1;
		}
				/* initialize the interface. */
		iflinux->jifidx = jif.index;
		mutex_init(&iflinux->mtx);
		ifp = &iflinux->ifnet;
		ifp->if_flags = IFF_IFSOFT;
		strcpy(ifp->if_name, dev->pci_name);
		ifp->if_mtu = 1500;
		ifp->if_quota = 8;
		ifp->if_poll = linux_poll;
		ifp->if_xmit = linux_xmit;
		ifp->if_stat = linux_stat;
		ifp->if_syncstat = linux_syncstat;
		ifp->if_recycle = linux_recycle;
		iflinux->netif = &_jos_netifs[iflinux->jifidx];
		ifp->if_softc = iflinux;
		ifp->if_numqs = 1;
		ifp->if_physpeed = IF_SPEED_1000M;

		if (memcmp(ifp->if_name, "wlan", 4) == 0)
			ifp->if_zone = IFZ_INNER; /* WLAN */
		else
		if (memcmp(ifp->if_name, "wwan", 4) == 0)
			ifp->if_zone = IFZ_OUTER; /* 4G&5G */
	}

	return 0;
}

static int
rxtx_module_stat(__rsn_unused char *indata, __rsn_unused char *rsponse,
                 __rsn_unused int rsponse_size)
{
	int idx = 0;
	int offset = 0;

	offset += snprintf(rsponse + offset, rsponse_size - offset, "%-6s%-15s%-15s%-15s%-15s%-15s\n",
				"PORT", "RX(pkts)", "RX(bytes)", "TX(pkts)", "TX(bytes)", "TX-Fail(pkts)");
	for (idx = 0; idx < _suna_eth->eth_num; idx++) {
		if (_suna_eth->eth[idx].ifname[0] == '\0') {
			continue;
		}
		char port_str[16];
		snprintf(port_str, sizeof(port_str), "PORT%u", idx);
		offset += snprintf(rsponse + offset, rsponse_size - offset, "%-6s%-15lu%-15lu%-15lu%-15lu%-15lu\n",
						port_str,
						_suna_eth->eth[idx].rxtx_stat.recv_pkts,
						_suna_eth->eth[idx].rxtx_stat.recv_bytes,
						_suna_eth->eth[idx].rxtx_stat.xmit_pkts,
						_suna_eth->eth[idx].rxtx_stat.xmit_bytes,
						_suna_eth->eth[idx].rxtx_stat.xmit_fail);
	}

	return offset;
}

static int
rxtx_module_reset(__rsn_unused char *indata, __rsn_unused char *rsponse,
                 __rsn_unused int rsponse_size)
{
	int idx = 0;

	for (idx = 0; idx < MAX_ETH_NUM; idx++) {
		if (_suna_eth->eth[idx].ifname[0] == '\0') {
			continue;
		}
		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.recv_bytes);
		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.recv_fail);
		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.recv_pkts);

		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.xmit_bytes);
		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.xmit_fail);
		rsn_atomic_release(&_suna_eth->eth[idx].rxtx_stat.xmit_pkts);
	}
	return 0;
}

static int
rxtx_attach_iface(char *ifname)
{
	jos_netif_t ifp;
	memset(&ifp, 0, sizeof(ifp));
	strncpy(ifp.name, ifname, sizeof(ifp.name) - 1);

	if (ioctl(_suna_dev_fd, JOS_NETIF_ADD, &ifp) < 0) {
		rsn_log_warn("Failed to add network interface [%s]!\n",
				ifname);
		exit(-1);
	}

	rsn_log_info("Added interface %s with index %d\n", ifp.name, ifp.index);
	return ifp.index;
}

static int
rxtx_pkts_send(__rsn_unused int dev_fd, const unsigned char *packet, int length)
{
	ssize_t bytes_written = write(dev_fd, packet, length);
	if (bytes_written < 0) {
		return -1;
	}
	return 0;
}

static void
rxtx_tx_monitor_interface(int txfd, rxtx_stat_t *stat)
{
	suna_mgr_t *msg = NULL;
	struct mqueuebatch_reader reader;
	mqueuebatch_reader_init(&reader, (struct mqueuebatch*)_suna_rxtx_quen);
	while (1) {
		struct reader_result result;
		size_t count = mqueuebatch_reader_parpare(&reader, &result);
		if (count == 0) {
			rsn_log_info("the quen is null\n");
			usleep(1000); // 等待1ms
			continue;
		}
		while ((msg = (suna_mgr_t *)mqueuebatch_reader_next(&result)) != NULL) {
			if (rxtx_pkts_send(txfd, (const unsigned char *)msg->pkts, msg->pkt_sz) < 0) {
				stat->xmit_fail++;
				perror("txerror");
				continue;
			}
			stat->xmit_pkts++;
			stat->xmit_bytes += msg->pkt_sz;
		}
		mqueuebatch_reader_commit(&reader, &result);
	}
	return;
}

static void *
rxtx_pkts_xmit(void *arg)
{
	rsn_u1 portid = *(rsn_u1 *)arg;
	if (portid >= MAX_ETH_NUM) {
		pthread_exit(NULL);
		return NULL;
	}
	rxtx_stat_t *stat = &_suna_eth->eth[portid].rxtx_stat;

	pthread_detach(pthread_self());
	int txfd = open(JOS_DEV_PATH, O_RDWR);
	if (txfd < 0) {
		rsn_log_warn("Open device error");
		close(txfd);
		pthread_exit(NULL);
	}

	if (lseek(txfd, _suna_eth->eth[portid].ifindex, SEEK_SET) < 0) {
		rsn_log_warn("Failed to lseek device");
		close(txfd);
		pthread_exit(NULL);
	}
	rxtx_tx_monitor_interface(txfd, stat);
	pthread_exit(NULL);
}

static void
rxtx_monitor_interface(jos_netif_t *netif, int rxfd, rxtx_stat_t *stat)
{
	ssize_t bytes_read;
	suna_mgr_t *msg = NULL;
	unsigned char buffer[2048];
	struct mqueuebatch_writer writer;
	mqueuebatch_writer_init(&writer, (struct mqueuebatch*)_suna_rxtx_quen);

	while (1) {
		if (netif->count <= 0) {
			usleep(10);
			continue;
		}
		bytes_read = read(rxfd, buffer, sizeof(buffer));
		if (bytes_read > 0) {
			stat->recv_pkts++;
			stat->recv_bytes += bytes_read;

			msg = (suna_mgr_t *)mqueuebatch_writer_parpare(&writer);
			if (!msg) {
				rsn_log_info("the rxtx quen is full\n");
				usleep(50);
				continue;
			}
			msg->pkt_sz = bytes_read;
			memcpy(msg->pkts, buffer, 2048);
			mqueuebatch_writer_commit(&writer, msg);
		}
		else if (bytes_read <= 0) {
			stat->recv_fail++;
		}
	}
}

static void *
rxtx_pkts_recv(void *arg)
{
	rsn_u1 portid = *(rsn_u1 *)arg;
	if (portid >= MAX_ETH_NUM) {
		pthread_exit(NULL);
		return NULL;
	}
	rxtx_stat_t *stat = &_suna_eth->eth[portid].rxtx_stat;

	pthread_detach(pthread_self());
	int rxfd = open(JOS_DEV_PATH, O_RDWR);
	if (rxfd < 0) {
		rsn_log_warn("Open device error");
		close(rxfd);
		pthread_exit(NULL);
	}

	if (lseek(rxfd, _suna_eth->eth[portid].ifindex, SEEK_SET) < 0) {
		rsn_log_warn("Failed to lseek device");
		close(rxfd);
		pthread_exit(NULL);
	}

	jos_netif_t *netif = &_suna_netif_map[_suna_eth->eth[portid].ifindex];
	rxtx_monitor_interface(netif, rxfd, stat);
	pthread_exit(NULL);
}

static int
rxtx_rxtxport_conf()
{
	_suna_eth->eth_num = rsn_get_conf_string_array("/root/rxports/port", "rxport",
				_suna_eth->eth[0].ifname, 128, 
				MAX_ETH_NUM, sizeof(eth_t));
	rsn_get_conf_u1_array("/root/rxports/port", "rxtx_mode", &_suna_eth->eth[0].rxtx_mode,
				MAX_ETH_NUM, sizeof(eth_t));
	
	rsn_get_conf_u1_array("/root/rxports/port", "cpu", &_suna_eth->eth[0].cpunum,
				MAX_ETH_NUM, sizeof(eth_t));
	return 0;
}

static int
rxtx_minit()
{
	_suna_rxtx_quen = mqueuebatch_create(SUNA_QUEN_SIZE, 2048);
	if (_suna_rxtx_quen == NULL) {
		rsn_log_warn("create the rxtx quen error!\n");
		return -1;
	}

	rsn_u1 enable = 0;
	_suna_eth = malloc(sizeof(suna_eth_t));
	if (_suna_eth == NULL) {
		exit(-1);
	}

	rsn_get_conf_u1("/root/enable", "value", &enable);
	return 0;
}

static int
rxtx_core_init()
{
	pthread_t tid = 0;
	int ifindex = 0, idx = 0;

	rxtx_minit();
	rxtx_rxtxport_conf();

	if (rxtx_add_interface() < 0) {
		rsn_log_warn("open the /dev/jos error!\n");
		exit(-1);
	}

	for (idx = 0; idx < _suna_eth->eth_num; idx++) {
		if (_suna_eth->eth[idx].ifname[0] == '\0') {
			continue;
		}
		ifindex = rxtx_attach_iface(_suna_eth->eth[idx].ifname);
		if (ifindex < 0) {
			rsn_log_warn("set the device [%s] error!\n",
					_suna_eth->eth[idx].ifname);
			exit(-1);
		}
		_suna_eth->eth[idx].ifindex = ifindex;
	}

	for (idx = 0; idx < _suna_eth->eth_num; idx++) {
		if (_suna_eth->eth[idx].rxtx_mode == RX_MODE || 
		    _suna_eth->eth[idx].rxtx_mode == RXTX_MODE) {
			if (pthread_create(&tid, NULL, rxtx_pkts_recv, &_suna_eth->eth[idx].portid) < 0) {
				rsn_log_warn("handle the iptv url thread start error!\n");
				exit(-1);
			}
			cpu_set_t cpuset;
			CPU_ZERO(&cpuset);
			CPU_SET(_suna_eth->eth[idx].cpunum, &cpuset);
			if (pthread_setaffinity_np(tid, sizeof(cpu_set_t), &cpuset)) {
				rsn_log_warn("pthread_setaffinity_np failed\n");
				exit(-1);
			}
		}
	}

	for (idx = 0; idx < _suna_eth->eth_num; idx++) {
		if (_suna_eth->eth[idx].rxtx_mode == TX_MODE ||
		    _suna_eth->eth[idx].rxtx_mode == RXTX_MODE) {
			if (pthread_create(&tid, NULL, rxtx_pkts_xmit, &_suna_eth->eth[idx].portid) < 0) {
				rsn_log_warn("handle the iptv url thread start error!\n");
				exit(-1);
			}
			cpu_set_t cpuset;
			CPU_ZERO(&cpuset);
			CPU_SET(_suna_eth->eth[idx].cpunum, &cpuset);
			if (pthread_setaffinity_np(tid, sizeof(cpu_set_t), &cpuset)) {
				rsn_log_warn("pthread_setaffinity_np failed\n");
				exit(-1);
			}
		}
	}
	rsn_cmd_register("rxtx", "stat", rxtx_module_stat, NULL);
	rsn_cmd_register("rxtx", "reset", rxtx_module_reset, NULL);
	return 0;
}

static module_t _rxtx_module = {
    .idx		= MOD_RXTX,
    .enable		= 0,
    .module_name	= "rxtx_module",
    .module_fn		= rxtx_core_init,
    .ioctl_fn		= NULL
};
RSN_MOD_REGISTER(_rxtx_module);
