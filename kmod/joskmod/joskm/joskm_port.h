#ifndef _JOSKM_PORT_H_
#define _JOSKM_PORT_H_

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

#endif /* _JOSKM_PORT_H_ */