#ifndef __BUSS_CORE_H__
#define __BUSS_CORE_H__

#include "rsn_ether.h"

enum {
	DRCT_SRC = 0,
	DRCT_UP  = DRCT_SRC,
	DRCT_DST = 1,
	DRCT_DN  = DRCT_DST,
	DRCT_NUM = 2
}eDrection;

enum
{
	TCP_FLAG_NONE   = 0,
	TCP_FLAG_SYN    = 1,    /* TCP SYN */
	TCP_FLAG_SYNACK = 2,    /* TCP SYNACK */
	TCP_FLAG_ACK    = 3,    /* TCP ACK */
	TCP_FLAG_FIN    = 4,    /* TCP FIN */
	TCP_FLAG_RST    = 5,    /* TCP RST */
	TCP_FLAG_NUM    = 6
}eTcpFlag;

typedef struct
{
	rsn_numa		numa_id;			///< CPU socket id
	//1B
} tBussPerNuma;

typedef struct
{
	rsn_u1			idx;				///< 分发器消费者索引值
	rsn_u1			busy_idle;			///<
	bool			power_save;			///<
	bool			enable_forward;
	bool			enable_fin_delay;

	rsn_lcore		lcore_id;			///< lcore id
	rsn_numa		numa_id;			///< numa id

	rsn_u1			ready;              ///< 该业务线程是否已经ready
	rsn_u1			resv;

	//rsn_consumer	*buss_ditr_c;		///< 当前分发器消费者
	tBussPerNuma	*buss_per_numa;		///<

	//不常用字段
	//tBussDitr		*buss_ditr;			///<
	//tBussWorker		*buss_worker;
} tBussPerCore;

typedef struct
{
	rsn_u1			power_save;
	rsn_u1			busy_idle;
	rsn_u1			nop_factor;
	rsn_u1			enable_buss;
} tBussConf;

typedef enum {
	BUSS_FWD_FORWARD = 0,
	BUSS_FWD_DROP,
	BUSS_FWD_HOLD
} eBussForward;

typedef struct st_flow_node tFlowNode;

typedef struct st_pkt_ext tPktExt;
/*! Buss worker packet info */
struct st_pkt_ext
{
	RSN_CACHE_LINE  cache_line0;
	rsn_pkt		*pkt;                ///< 当前数据包
	tFlowNode	*flow;               ///< t_flow_node
	//16
	//inner
	union {
		rsn_ipv4_hdr	*ipv4;		//不可以用指针判断协议类型,需要判断pkt->ipver == RSN_PROTO_IPV4后再使用
		rsn_ipv6_hdr	*ipv6;		//不可以用指针判断协议类型,需要判断pkt->ipver == RSN_PROTO_IPV6后再使用
		void		*l3hdr;
	};
	union {
		rsn_tcp_hdr	*tcp;		//不可以用指针判断协议类型,需要判断l4proto == IP_PROTO_TCP后再使用
		rsn_udp_hdr	*udp;		//不可以用指针判断协议类型,需要判断l4proto == IP_PROTO_UDP后再使用
		rsn_sctp_hdr	*sctp;		//不可以用指针判断协议类型,需要判断l4proto == IP_PROTO_SCTP后再使用
		rsn_icmp_hdr	*icmp;		//不可以用指针判断协议类型,需要判断l4proto == IP_PROTO_ICMP后再使用
		rsn_icmp6_hdr	*icmp6;		//不可以用指针判断协议类型,需要判断l4proto == IP_PROTO_ICMPV6后再使用
		void		*l4hdr;
	};
	//16
	//32
	char			*payload;
	union {
		struct {
			rsn_u1			l4proto;	/// IP_PROTO_TCP/IP_PROTO_UDP
			rsn_u1			parse_error:1;	///< 包括解包错误、非TCP/UDP
			rsn_u1			convert:1;
			rsn_u1			reassemble:1;
			rsn_u1			ipver:2;	///< RSN_PROTO_IPV4 | RSN_PROTO_IPV6
			rsn_u1			tcp_state:3;
			rsn_u2			bdrct:2;
			rsn_u2			buss_forward:2;
			rsn_u2			payload_len:12;	//最大(1<<12)-1 = 4095
			union
			{
				struct
				{
					rsn_u2	port[DRCT_NUM]; //源端口,主机字节序
				};
				rsn_u4		port_misc;
			};
		};
		rsn_u8				misc;
	};
	//16
	union {
		union {
			struct {
				rsn_u4	ip[DRCT_NUM];	///< 四元组源IP字段,主机字节序
			};
			rsn_u8		ip_misc;
		};
		struct {
			rsn_u16	ip6[DRCT_NUM];		//IPv6源IP,主机字节序
		};
	};


	rsn_u8			entry_pkt_index;	///< 线程的一个计数，用于日志线程可以保证在entry处理完后输出

	union {
		struct {
			//rsn_u1          ctrl;
			//rsn_u1          pkt_opr;            ///当前包的精细化识别协议的动作
			//rsn_u1          mirr_port_cnt;      ///< 需要镜像的接口数
			rsn_u1	dns_parse  :1;        ///< dns解析标志
			rsn_u1	kw_match  :1;         ///<
			rsn_u1	resv  :6;
			rsn_u1	i_grp;
		};
		rsn_u2 misc1;
	};
	rsn_u2          mod_data_type;       // 附加模块数据类型
	union
	{
		rsn_u1 mod_data[66];    // 同一个包上不同模块之间传递数据
		tReassembleInfo reass_info;
		rsn_u2 fpga_port_id;
	};
	// 上面一共160个字节

	RSN_CACHE_LINE  cache_line1;
}__rsn_cache_aligned;

extern __thread tPktExt gt_pkte;
extern __thread tBussPerCore gt_buss_per_core;

#define BUSS_RX_BURST		(64)

#define PKTE_SRC_IP		(gt_pkte.ip[DRCT_SRC])
#define PKTE_DST_IP		(gt_pkte.ip[DRCT_DST])

#define PKTE_SRC_IP6		(gt_pkte.ip6[DRCT_SRC])
#define PKTE_DST_IP6		(gt_pkte.ip6[DRCT_DST])

#define PKTE_SRC_PORT		(gt_pkte.port[DRCT_SRC])
#define PKTE_DST_PORT		(gt_pkte.port[DRCT_DST])

#define PKTE_FLOW_SRC_IP	(gt_pkte.ip[gt_pkte.convert])
#define PKTE_FLOW_DST_IP	(gt_pkte.ip[!gt_pkte.convert])

#define PKTE_FLOW_SRC_IP6	(gt_pkte.ip6[gt_pkte.convert])
#define PKTE_FLOW_DST_IP6	(gt_pkte.ip6[!gt_pkte.convert])

#define PKTE_FLOW_SRC_PORT	(gt_pkte.port[gt_pkte.convert])
#define PKTE_FLOW_DST_PORT	(gt_pkte.port[!gt_pkte.convert])

#define BUSS_PKTBUF_PREFETCH(pktbuf) \
do {\
	rte_prefetch0((pktbuf));\
	rte_prefetch0(((rsn_u1*)(pktbuf)) + RSN_CACHE_LINE_SIZE);\
}while(0)

/* 数据包 */
typedef struct mbuf_s
{
	rsn_eth_hdr	*ether;
}mbuf_t;

#endif

