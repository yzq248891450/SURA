#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include<sys/types.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <linux/vhost.h>
#include <linux/virtio_net.h>

#include "jos_netif.h"
#include "joskm_port.h"

static int _fd;

static void do_netif_show(struct jos_netif *netif)
{
	struct jos_ifmac mac;
	struct jos_ifstatus st;

	strcpy(mac.ifname, netif->name);
	if (ioctl(_fd, JOS_NETIF_MAC, &mac, sizeof(mac)))
		return;

	strcpy(st.ifname, netif->name);
	if (ioctl(_fd, JOS_NETIF_STATUS, &st, sizeof(st)))
		return;

	printf("\tname:%s index:%d cur:%p head:%p tail:%p count:%d"
		" dropped:%u rxfail:%u txfail:%u speed:%uMbps state:%s"
		" mac:%02x-%02x-%02x-%02x-%02x-%02x\n",
		netif->name, netif->index, netif->cur, netif->head, netif->tail,
		netif->count, netif->dropped, netif->rxfail, netif->txfail,
		st.baudrate, st.linkactive ? "UP" : "DOWN", mac.mac[0],
		mac.mac[1], mac.mac[2], mac.mac[3], mac.mac[4], mac.mac[5]);
}

static void do_show(void)
{
	unsigned long phyaddr;
	struct jos_netif *ifs;
	struct joskm_port port;
	int size;
	int cnt;
	int i;

	if (ioctl(_fd, JOS_NETIF_ADDR, &phyaddr, sizeof(phyaddr)))
		return;

	if (ioctl(_fd, JOS_NETIF_SIZE, &size, sizeof(size)))
		return;

	if ((ifs = mmap(NULL, size, PROT_READ | PROT_WRITE,
			MAP_SHARED, _fd, 0)) == NULL)
		return;

	printf("NETIF size:%d\n", size);
	printf("NETIF physical address:%lx\n", phyaddr);
	printf("NETIF virtual address:%p\n", ifs);
	cnt = size / sizeof(jos_netif_t);
	for (i = 0; i < cnt; i++) {
		if (strlen(ifs[i].name) != 0)
			do_netif_show(&ifs[i]);
	}

	printf("TCP PORT MATCH:");
	port.type = PORTTYPE_TCP;
	if (ioctl(_fd, JOS_NETIF_PORT_GET, &port, sizeof(port)))
		return;
	for (i = 0; i < MAX_PORTCNT; i++) {
		if (port.port[i] != 0)
			printf("%u ", port.port[i]);
	}
	printf("\n");

	printf("UDP PORT MATCH:");
	port.type = PORTTYPE_UDP;
	if (ioctl(_fd, JOS_NETIF_PORT_GET, &port, sizeof(port)))
		return;
	for (i = 0; i < MAX_PORTCNT; i++) {
		if (port.port[i] != 0)
			printf("%u ", port.port[i]);
	}
	printf("\n");
	printf("system port:%u~%u\n", port.low, port.high);
}

static int parse_port_arg(int argc, char **argv, uint16_t *res, int cnt)
{
	int i;

	if (argc > cnt)
		return -1;

	for (i = 0; i < argc; i++) {
		res[i] = (uint16_t)atoi(argv[i]);
		if (res[i] <= 0)
			return -1;
	}

	return 0;
}

static int tcp_do_cmd(int argc, char **argv)
{
	joskm_port_t ports;

	memset(&ports, 0, sizeof(ports));

	/* force reserved */
	ports.port[0] = 22;
	ports.port[1] = 443;
	ports.port[2] = 80;

	if (parse_port_arg(argc, argv, &ports.port[3], MAX_PORTCNT - 3))
		return -1;

	ports.type = PORTTYPE_TCP;
	return ioctl(_fd, JOS_NETIF_PORT_SET, &ports, sizeof(ports));
}

static int udp_do_cmd(int argc, char **argv)
{
	joskm_port_t ports;

	memset(&ports, 0, sizeof(ports));

	if (parse_port_arg(argc, argv, ports.port, MAX_PORTCNT))
		return -1;

	ports.type = PORTTYPE_UDP;
	return ioctl(_fd, JOS_NETIF_PORT_SET, &ports, sizeof(ports));
}

static int port_do_cmd(int argc, char **argv)
{
	joskm_port_t ports;
	joskm_port_t ports2;

	if (parse_port_arg(argc, argv, ports.port, MAX_PORTCNT - 3))
		return -1;

	ports.type = PORTTYPE_UDP;
	if (ioctl(_fd, JOS_NETIF_PORT_SET, &ports, sizeof(ports)))
		return -1;

	ports2.type = PORTTYPE_TCP;
	/* force reserved */
	ports2.port[0] = 22;
	ports2.port[1] = 443;
	ports2.port[2] = 80;
	memcpy(&ports2.port[3], ports.port, 2 * MAX_PORTCNT - 3);
	return ioctl(_fd, JOS_NETIF_PORT_SET, &ports2, sizeof(ports2));
}

static int virtnet_do_set(void)
{
	int fd;
	uint64_t flags;

	fd = open("/dev/vhost-net", O_RDWR);
	if (fd < 0) {
		perror("open:");
		return -1;
	}

	if (ioctl(fd, VHOST_GET_FEATURES, &flags, sizeof(flags))) {
		perror("GET:");
		close(fd);
		return -1;
	}

	flags &= ~ (1ULL << VIRTIO_NET_F_MRG_RXBUF);
	if (ioctl(fd, VHOST_SET_FEATURES, &flags, sizeof(flags))) {
		perror("SET:");
		close(fd);
		return -1;
	}

	if (ioctl(fd, VHOST_GET_FEATURES, &flags, sizeof(flags))) {
		perror("GET2:");
		close(fd);
		return -1;
	}

	printf("NET HDR %s\n", flags & (1ULL << VHOST_NET_F_VIRTIO_NET_HDR) ? "y" : "n");
	printf("NET RX MGR %s\n", flags & (1ULL << VIRTIO_NET_F_MRG_RXBUF) ? "y" : "n");
	printf("NET VER 1 %s\n", flags & (1ULL << VIRTIO_F_VERSION_1) ? "y" : "n");
	printf("NET IOMMU %s\n", flags & (1ULL << VIRTIO_F_IOMMU_PLATFORM) ? "y" : "n");

	close(fd);
	return 0;
}

static int do_attach_netif(char *ifname)
{
	jos_netif_t jif;

	if (ifname == NULL) {
		printf("null\n");
		return -1;
	}

	strcpy(jif.name, ifname);

	return ioctl(_fd, JOS_NETIF_ADD, &jif, sizeof(jif));
}

static int do_detach_netif(char *ifname)
{
	jos_netif_t jif;

	if (ifname == NULL) {
		printf("null\n");
		return -1;
	}

	strcpy(jif.name, ifname);

	return ioctl(_fd, JOS_NETIF_RMV, &jif, sizeof(jif));
}

int main(int argc, char **argv)
{
	int err = 0;

	_fd = open("/dev/jos", O_RDWR);
	if (_fd < 0) {
		printf("ERROR: joskm network interface driver not loaded\n");
		return -1;
	}

	/* strip basename */
	--argc;
	++argv;

	if (argc <= 0)
		do_show();
	else if (strcmp(argv[0], "tcp") == 0) 
		err = tcp_do_cmd(--argc, ++argv);
	else if (strcmp(argv[0], "udp") == 0)
		err = udp_do_cmd(--argc, ++argv);
	else if (strcmp(argv[0], "port") == 0)
		err = port_do_cmd(--argc, ++argv);
	else if (strcmp(argv[0], "add") == 0)
		err = do_attach_netif(argv[1]);
	else if (strcmp(argv[0], "del") == 0)
		err = do_detach_netif(argv[1]);
	else
		printf("not implement\n");

	close(_fd);

	if (err)
		printf("FAILED\n");

	return 0;
}