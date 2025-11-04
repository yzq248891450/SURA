#ifndef _JOS_NETIF_H_
#define _JOS_NETIF_H_

typedef struct jos_ifmac
{
        char    ifname[16];
        unsigned char mac[6];
} jos_ifmac_t;

struct sk_buff;
typedef struct jos_netif
{
        char    name[16];
        void*   dev;
        int     index;                          /* dev index in kernel. */
        struct sk_buff* cur;            /* current hold by panaos */
        struct sk_buff* head;           /* queue head */
        struct sk_buff* tail;           /* queue tail */
        int  count;                                     /* # of mbufs in queue */
        unsigned int    dropped;        /* # of mbufs dropped for queue full */
        unsigned int    rxfail;
        unsigned int    txfail;
} jos_netif_t;

typedef struct jos_ifstatus
{
        char            ifname[16];
        unsigned int    baudrate;
        int             linkactive;
} jos_ifstatus_t;

#define JOS_NETIF_ADD   _IOWR('N', 1, jos_netif_t)
#define JOS_NETIF_RMV   _IOWR('N', 2, jos_netif_t)
#define JOS_NETIF_ADDR  _IOWR('N', 3, unsigned long)
#define JOS_NETIF_SIZE  _IOWR('N', 4, int)
#define JOS_NETIF_LINKSTATE  _IOWR('N', 5, int) /* get link state */
#define JOS_NETIF_MAC   _IOWR('N', 6, jos_ifmac_t)
#define JOS_NETIF_STATUS _IOWR('N', 7, jos_ifstatus_t)

#endif /* _JOS_NETIF_H_ */