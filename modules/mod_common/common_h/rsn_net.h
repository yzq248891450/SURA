#ifndef __RSN_NET_H__
#define __RSN_NET_H__

#define RSN_PROTO_UNK	0x00    ///< 未知IP版本
#define RSN_PROTO_IPV4	0x01    ///< IPV4数据包标记
#define RSN_PROTO_IPV6	0x02    ///< IPV6数据包标记
#define RSN_PROTO_GRE	0x03    ///< GRE数据包标记

//#define RSN_PKT_MEM_ADDR

//#define RXTX_DELAY_STAT

enum
{
	TUNNEL_NONE = 0,
	TUNNEL_GRE,
	TUNNEL_PPTP,
	TUNNEL_L2TP,
	TUNNEL_TEREDO,
	TUNNEL_GTPv0,
	TUNNEL_GTPv1U,		//GTPv1 用户面
	TUNNEL_GTPv1C,		//GTPv1 控制面
	TUNNEL_GTPv1A,		//GTPv1 计费 Accounting
	TUNNEL_GTPv2,
	TUNNEL_ESP,
}eTunnelType;


enum
{
	IPFRAG_NONE	= 0,
	IPFRAG_FIRST,		// 01
	IPFRAG_MID,		// 10
	IPFRAG_LAST		// 11
}eIpfragType;


typedef void rsn_pktpool;

#pragma pack(1)
typedef struct st_pkt_hdr rsn_pkt;
struct st_pkt_hdr
{
	RSN_MARKER8	__head;
	union
	{
		struct {
			rsn_port	port_id;        ///< Packet RX from port ID.
			rsn_s1		queue_id;       ///< 数据包发送队列号
			rsn_u2		vlan_tci;       ///< 最外层VLAN
			//4
			rsn_u2		data_len;      ///< Amount of data in segment buffer.
			rsn_u2		pkt_len;       ///< Total pkt len: sum of all segments.
			//4
		};
		rsn_u8			misc_0;
	};
	//8
	union
	{
		struct {
			rsn_s2	l3hdr_outr;	///< 外层IP/ICMP/IGMP等L3头部位置偏移，从eth_pkt开始计算.
			rsn_s2	l4hdr_outr;	///< 外层TCP/UDP等L4头部位置偏移，从eth_pkt开始计算.
			rsn_s2	l3hdr_innr;	///< 内层IP/ICMP/IGMP等L3头部位置偏移，从eth_pkt开始计算，不识别值为0.
			rsn_s2	l4hdr_innr;	///< 内层TCP/UDP等L4头部位置偏移，从eth_pkt开始计算，不识别值为0.
		};
		rsn_u8      hdr_misc;
	};
	//8
	//16
	union {
		struct {
			rsn_u4			ttuple_key;	///< 上下行二元组哈希值之和SIP+DIP，仅分片包赋值
			rsn_u4			ftuple_key;	///< 上下行四元级哈希值之和SIP+SPORT+DIP+DPORT
		};
		rsn_u8 fkey;
	};
	//8
	union
	{
		struct {
			rsn_u1			ipfrag:2;	///<	00:未分片
								///<	01:分片首包
								///<	10:分片中间报文
								///<	11:分片尾包
			rsn_u1			pre_flag:1;	///<	数据包预处理成功标记；0-failure, 1-success;
			rsn_u1			jumbo_flag:1;	///<	巨型帧标识
			rsn_u1			link_drct:2;	///<	LINK_DRCT_UP | LINK_DRCT_DOWN | LINK_DRCT_BOTH
			rsn_u1			undersize:1;	///<	报文小于60字节标记位
			rsn_u1			header_error:1;	///<
			//1
			rsn_u1			ipver:4;	///< RSN_PROTO_IPV4 | RSN_PROTO_IPV6
			rsn_u1			tunnel_type:4;	///< 隧道类型
			//1
			rsn_u1			l4proto;
			//1
			rsn_u1			umark;		///< 设备umark
			//1
			rsn_u2			l2hdr_outr;
			rsn_u2			l2hdr_innr;	///< 内层MAC偏移
		};
		rsn_u8 misc;
	};
	//16
	rsn_u1*					buf_addr;
	//16
	rsn_u1					uflags;			///< 提供外部代码始用
	rsn_u1					tunnel_flag:1;      ////< 隧道标记;
	rsn_u1					resv1:7;
	//16
	//32
#ifdef  RXTX_DELAY_STAT
	rsn_u8					ticks;
#endif
#ifdef  RXTX_MULTI_MIRR_STAT
	rsn_u8					tx_ticks;       ///< 发包是的tick值，我们cpu需要支持constant_tsc，可以用于不同核心间的时间比较，http://www.wangkaixuan.tech/?p=901
#endif
};

#define RSN_PKT_HEAD(pkt)			((pkt)->buf_addr)
#define RSN_PKT_TAIL(pkt)			(RSN_PKT_HEAD(pkt) + (pkt)->data_len)

#define __RSN_PKT_ETHER_HDR(pkt)		(RSN_PKT_HEAD(pkt) + (pkt)->l2hdr_outr)
#define RSN_PKT_ETHER_HDR(pkt)			((rsn_eth_hdr*)__RSN_PKT_ETHER_HDR(pkt))
#define __RSN_PKT_ETHER_TYPE(pkt)		RSN_PKT_ETHER_HDR(pkt)->ether_type
#define RSN_PKT_ETHER_TYPE(pkt)			(__RSN_PKT_ETHER_TYPE(pkt))
#define RSN_PKT_ETHER_TYPE_SET(pkt,type)	do{__RSN_PKT_ETHER_TYPE(pkt) = type;}while(0)
#define RSN_PKT_ETHER_SMAC(pkt)			(__RSN_PKT_ETHER_HDR(pkt) + offsetof(rsn_eth_hdr,s_addr))
#define RSN_PKT_ETHER_DMAC(pkt)			(__RSN_PKT_ETHER_HDR(pkt) + offsetof(rsn_eth_hdr,d_addr))
#define RSN_PKT_ETHER_DATA(pkt)			(__RSN_PKT_ETHER_HDR(pkt) + offsetof(rsn_eth_hdr,data))

#define RSN_PKT_MBUF(pkt)			((struct rte_mbuf *)(((rsn_u1*)(pkt)) - sizeof(struct rte_mbuf)))

#if 0
#ifdef RSN_PKT_MEM_ADDR
#define RSN_PKT_MBUF_INIT(pkt,mbuf)			do{if (!((pkt)->mbuf_addr)){(pkt)->mbuf_addr = (mbuf);}}while(0)
#else
#define RSN_PKT_MBUF_INIT(pkt,mbuf)			do{if (!((pkt)->mbuf_offset)){(pkt)->mbuf_offset = (rsn_u1*)(pkt) - (rsn_u1*)(mbuf);}}while(0)
#endif
#endif

#define RSN_PKT_NONE_OR_FIRST_FRAG(pkt)		(!(((pkt)->ipfrag)>>1))

///IPV4数据包四元组结构体定义
typedef struct
{
	rsn_u4 sip;	///< 四元组源IP字段，host order
	rsn_u4 dip;	///< 四元组目的IP字段，host order
	rsn_u2 sport;	///< 四元组源端口字段，host order
	rsn_u2 dport;	///< 四元组目的端口字段，host order
} rsn_ipv4_ftuple;


///IPV4数据包二元组结构体定义
typedef struct
{
	rsn_u4 sip;
	rsn_u4 dip;
} rsn_ipv4_ttuple;


///IPV6数据包四元组结构体定义
typedef struct
{
	union
	{
		rsn_u1  sip1[IPV6_ADDR_LEN];
		rsn_u4  sip4[4];
		rsn_u8  sip8[2];
		rsn_u16 sip16;
	};

	union
	{
		rsn_u1  dip1[IPV6_ADDR_LEN];
		rsn_u4  dip4[4];
		rsn_u8  dip8[2];
		rsn_u16 dip16;
	};

	rsn_u2 sport;
	rsn_u2 dport;
} rsn_ipv6_ftuple;


///IPV6数据包二元组结构体定义
typedef struct
{
	union
	{
		rsn_u1  sip1[IPV6_ADDR_LEN];
		rsn_u4  sip4[4];
		rsn_u8  sip8[2];
		rsn_u16 sip16;
	};

	union
	{
		rsn_u1  dip1[IPV6_ADDR_LEN];
		rsn_u4  dip4[4];
		rsn_u8  dip8[2];
		rsn_u16 dip16;
	};
} rsn_ipv6_ttuple;

#pragma pack()


///从pktmbuf数据结构中申请一段rsn_pkt大小的内存
#define rsn_pktmbuf_mtor(m, type) ((type)(((rsn_u1*)(m)) + sizeof(struct rte_mbuf)))
#define RSN_PKT_EXT(pkt, size) ((void*)(((rsn_u1*)(pkt)) + (sizeof(rsn_pkt))))


///从rsn_pkt包结构中获取指定偏移的包负载数据指针
#define RSN_PKTLOAD(pkt, offset)		(RSN_PKT_HEAD(pkt) + (offset))

///从rsn_pkt包结构中获取指定偏移的包负载数据指针，并对数据进行强制类型转换成type
#define RSN_PKTLOAD_T(pkt, offset, type)	((type)RSN_PKTLOAD(pkt, offset))

//没有处理rsn_pkt的l2hdr_outr/l3hdr_outr/l4hdr_outr/l3hdr_innr/l4hdr_innr
//Append len bytes at the beginning of an pkt.
static inline
char* __rsn_pktbuf_head_push(rsn_pkt *pktbuf, int size)
{
	struct rte_mbuf *mbuf;

	mbuf = RSN_PKT_MBUF(pktbuf);

	if (mbuf->data_off > sizeof(rsn_pkt) + size)
	{
		mbuf->data_off -= size;
		mbuf->data_len += size;
		mbuf->pkt_len += size;

		pktbuf->buf_addr -= size;
		pktbuf->data_len += size;
		pktbuf->pkt_len += size;
		return (char*)pktbuf->buf_addr;
	}

	return NULL;
}

//Append len bytes at the beginning of an pkt.
static inline
char* rsn_pktbuf_head_push(rsn_pkt *pktbuf, int size)
{
	char *head;
	head = __rsn_pktbuf_head_push(pktbuf, size);

	if (head)
	{
		if (pktbuf->l2hdr_outr)
		{
			pktbuf->l2hdr_outr += size;
		}
		if (pktbuf->hdr_misc)
		{
			if (pktbuf->l3hdr_outr)
			{
				pktbuf->l3hdr_outr += size;
			}
			if (pktbuf->l4hdr_outr)
			{
				pktbuf->l4hdr_outr += size;
			}
			if (pktbuf->l3hdr_innr)
			{
				pktbuf->l3hdr_innr += size;
			}
			if (pktbuf->l4hdr_innr)
			{
				pktbuf->l4hdr_innr += size;
			}
		}
	}
	return head;
}

//没有处理rsn_pkt的l2hdr_outr/l3hdr_outr/l4hdr_outr/l3hdr_innr/l4hdr_innr
//Remove len bytes at the beginning of an pkt.
static inline
char* __rsn_pktbuf_head_pull(rsn_pkt *pktbuf, int size)
{
	struct rte_mbuf *mbuf;
	char *head;

	mbuf = RSN_PKT_MBUF(pktbuf);
	head = rte_pktmbuf_adj(mbuf, size);

	if (head)
	{
		pktbuf->buf_addr += size;
		pktbuf->data_len -= size;
		pktbuf->pkt_len -= size;
	}
	return head;
}

//Remove len bytes at the beginning of an pkt.
static inline
char* rsn_pktbuf_head_pull(rsn_pkt *pktbuf, int size)
{
	char *head;

	head = __rsn_pktbuf_head_pull(pktbuf, size);
	if (head)
	{
		if (pktbuf->l2hdr_outr)
		{
			pktbuf->l2hdr_outr -= size;
		}
		if (pktbuf->hdr_misc)
		{
			if (pktbuf->l3hdr_outr)
			{
				pktbuf->l3hdr_outr -= size;
			}
			if (pktbuf->l4hdr_outr)
			{
				pktbuf->l4hdr_outr -= size;
			}
			if (pktbuf->l3hdr_innr)
			{
				pktbuf->l3hdr_innr -= size;
			}
			if (pktbuf->l4hdr_innr)
			{
				pktbuf->l4hdr_innr -= size;
			}
		}
	}
	return head;
}

//Append len bytes to an pktbuf.
static inline
char* rsn_pktbuf_tail_push(rsn_pkt *pktbuf, int size)
{
	struct rte_mbuf *mbuf;
	char *tail;

	mbuf = RSN_PKT_MBUF(pktbuf);
	tail = rte_pktmbuf_append(mbuf, size);

	if (tail)
	{
		pktbuf->data_len += size;
		pktbuf->pkt_len += size;
	}

	return tail;
}

//Remove len bytes of data at the end of the pktbuf.
static inline
bool rsn_pktbuf_tail_pull(rsn_pkt *pktbuf, int size)
{
	struct rte_mbuf *mbuf;

	mbuf = RSN_PKT_MBUF(pktbuf);

	if (rte_pktmbuf_trim(mbuf, size) == 0)
	{
		pktbuf->data_len -= size;
		pktbuf->pkt_len -= size;
		return true;
	}

	return false;
}

//dst,src需要为指针
#define __rsn_ntoh128(dst,src) \
do { \
	__m128i xmm0;\
	xmm0 = _mm_set_epi8(src[0],src[1],src[2],src[3],src[4],src[5],src[6],src[7],src[8],\
						src[9],src[10],src[11],src[12],src[13],src[14],src[15]);\
	_mm_storeu_si128((__m128i *)dst, xmm0);\
}while(0)

#define rsn_ntoh128(dst,src)	 __rsn_ntoh128((dst),((char *)src))

#define __rsn_hton128		__rsn_ntoh128

#define rsn_hton128		rsn_ntoh128

static inline
int rsn_syn_add_pkt_ref(rsn_pkt *pktbuf, int value)
{
	return __sync_add_and_fetch(&((RSN_PKT_MBUF(pktbuf))->refcnt_atomic.cnt), value);
}

static inline
int rsn_syn_del_pkt_ref(rsn_pkt *pktbuf, rsn_u2 value)
{
	return __sync_fetch_and_sub(&((RSN_PKT_MBUF(pktbuf))->refcnt_atomic.cnt), value);
}

#endif

