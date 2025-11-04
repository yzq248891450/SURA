#ifndef __FLOW_CORE_H__
#define __FLOW_CORE_H__

#include "buss_core.h"

#define FLOW_EVENT_MAX		(8)
#define FLOW_DESC_SIZE		(64)
#define MAX_FLOW_MOD		(8)
#define TCP_UNKOWN_INNR_ID      3315    ///< 未识别TCP流app_inner_id
#define UDP_UNKOWN_INNR_ID      3316    ///< 未识别UDP流app_inner_id
#define SCTP_UNKOWN_INNR_ID     3317    ///< 未识别UDP流app_inner_id

#if 0
enum {
	FLOW_SRC = 0,
	FLOW_UP  = FLOW_SRC,
	FLOW_DST = 1,
	FLOW_DN  = FLOW_DST,
	FLOW_DRCT_NUM = 2
}eFlowDrct;
#endif
enum
{
	FLOW_WAIT_LOG_FLAG   = 1 << 0,
}eFlowWaitFlag; // wait_del_state 目前只预留了5个比特

typedef bool (*fFlowEvent)(tFlowNode*);

struct st_flow_node
{
	RSN_CACHE_LINE cache_line0;
	tRsnHashNode		hlist;
	//16
	rsn_u8				fkey;			///< flow key，复用RSN收包层计算的key，非取模之后的值
	union
	{
		struct
		{
			rsn_u4		tcp_state:3;		///< tcp state
			rsn_u4		sym_fst:1;		///< 建流包反方向的第一个包的时间戳是否已经设置
			rsn_u4		create_drct:2;		///< 建流方向 1:up 2:down;业务上下行
			rsn_u4		ipver:2;
			//8bit
			rsn_u4		desc_flags:2;		///< 业务描述信息标志位
								///< 0x01 pro_desc
								///< 0x02 acc_desc
			rsn_u4		app_status:3;		///< 0 success start and end;
								///< 1 service connect lose   no syn+ack ;
								///< 2 client connect lose no ack ;
								///< 3 lose connect ;
								///< 4 server deny ;
								///< 5 client deny ;
								///< 6 server reset ;
								///< 7 client reset
			rsn_u4      http_video:1;		///< http视频流标记
			//8bit
			rsn_u4		split_flag:1;
			rsn_u4		idfy_already:1;		///< 不进协议识别标记
			rsn_u4		in_hlist:1;
			rsn_u4		cutoff:1;
			rsn_u4		in_list:4;		///< 0:不在链表中;1:TCP链表中;2:在UDP链表中;3:在TCP Fin Pendding链表中
			rsn_u4		link_flag:1;		///< 是否需要上下行关联
			//8bit
			rsn_u4		ipproto:8;		///< tcp or udp
			union {
				rsn_u2	port[DRCT_NUM];		///< host order;业务上下行
				rsn_u4	port_misc;
			};
		};
		rsn_u8			misc;
	};
	//16
	union {
		union {
			rsn_u4		ip[DRCT_NUM];		///< host order;业务上下行
			rsn_u8		ip_misc;
		};
		struct {
			rsn_u16 	ip6[DRCT_NUM];		///< host order;业务上下行
		};
	};
	//32
	RSN_CACHE_LINE			cache_line1;
	struct xlist_head		list;		///< 双向链表
	//16
	rsn_u8				lst_pkt_time;		///< 此条流最新一个包的时间戳 ns
	rsn_u8				lst_update_time;	///< 此条流最后更新超时表的时间戳 ns
	//16
	RSN_MARKER8 mark0s;
	rsn_u8				pkts[DRCT_NUM];		///< up方向的累计包数
	rsn_u8				bytes[DRCT_NUM];	///< up方向的累计字节数
	//32
	RSN_CACHE_LINE cache_line2;
	rsn_u16				app_idfy_pri_data;	///< 协议识别模块占用的内存节点空间
	//16
	rsn_u1				app_opr;		///< 精细化识别协议的动作                     //IM最大值为22
	rsn_u1				lvl;
	rsn_u2				pub_proto_id;		///< 公知协议ID
	rsn_u4				app_innr_id;		///< 基础应用id，只会在协议识别第一级基础识别被修改，如QQ
	//8
	//24
	char				desc[FLOW_DESC_SIZE];
	//40
	//64
	RSN_CACHE_LINE cache_line3;
	rsn_u4				ipfrag_pkts[DRCT_NUM];
	rsn_u8				sym_fst_time;		///< 建流包反方向的第一个包的时间戳
	//16
	rsn_u1				tcp_cstate:3;		///< tcp create state
	rsn_u1				replay_flag:1;      ///< 回放标志
	rsn_u1				up_proto_check:2;   ///< 0：没校验过 1：校验过没命中 2：校验过命中了
	rsn_u1				dn_proto_check:2;   ///< 0：没校验过 1：校验过没命中 2：校验过命中了
	rsn_s1				link_id;            ///< 链路id
	rsn_u2				wait_del_state;     ///< 流等待删除的计数，流可能需要等待其他线程处理完
	rsn_u1				i_grp;              ///< 入端口组信息
	rsn_u1				opr;                ///< msgbox反筛规则动作，(五元组1:增加 2：删除) 3:通过规则id删除
	rsn_u1				rtl_flag:1;         ///< 此条流是否输出过通联日志
	rsn_u1				already_reass:1;    ///< 这条流曾经重组过
	rsn_u1				reass_no_peer:1;    ///< 因为输入只有单向，这条流重组不需要等待对端
	rsn_u1				frame_log:1;
	rsn_u1				resv1:4;

	rsn_u1	 			resv2;
	rsn_u8				fst_pkt_time;		///< 建流时间戳 ns
	RSN_MARKER8 mark0e;

	rsn_u1				private_data[0];
} __rsn_cache_aligned;

#define FLOW_SRC_IP(flow)				((flow)->ip[DRCT_SRC])
#define FLOW_DST_IP(flow)				((flow)->ip[DRCT_DST])

#define FLOW_SRC_IP6(flow)				((flow)->ip6[DRCT_SRC])
#define FLOW_DST_IP6(flow)				((flow)->ip6[DRCT_DST])

#define FLOW_SRC_PORT(flow)				((flow)->port[DRCT_SRC])
#define FLOW_DST_PORT(flow)				((flow)->port[DRCT_DST])

#define FLOW_SRC_PKTS(flow)				((flow)->pkts[DRCT_SRC])
#define FLOW_DST_PKTS(flow)				((flow)->pkts[DRCT_DST])
#define FLOW_UP_PKTS					FLOW_SRC_PKTS
#define FLOW_DN_PKTS					FLOW_DST_PKTS

#define FLOW_SRC_BYTES(flow)				((flow)->bytes[DRCT_SRC])
#define FLOW_DST_BYTES(flow)				((flow)->bytes[DRCT_DST])
#define FLOW_UP_BYTES					FLOW_SRC_BYTES
#define FLOW_DN_BYTES					FLOW_DST_BYTES

#define GET_FLOW_PRIVATE_DATA(flow, offset)		((flow)->private_data + offset)
#define GET_FLOW_BY_PRIVATE_DATA(private, offset)	(tFlowNode *)((char *)private - offset - offsetof(tFlowNode, private_data))

/**
 * @brief                   未识别报文的通知处理函数，如非IP包回调函数，数据包外部由gt_pkte直接可以获取
 * @return                  void
 */
typedef void (*f_unknown_pkt_notifier)(void);

RCODE wait_del_list_is_empty(void);

bool flow_timeout_event_register(fFlowEvent event);

bool flow_create_event_register(fFlowEvent event);

bool flow_timeout_check_event_register(fFlowEvent event);
//在模块prepare函数中调用
rsn_u4 flow_private_data_register(rsn_u4 size, rsn_u4 align);

#define flow_private_data(flow, offset) ((void*)((flow)->private_data + (offset)))

bool registger_unknown_pkt_handle(f_unknown_pkt_notifier unknown_handle);

int check_pkt_should_skip(int recv_port_id);

#endif

