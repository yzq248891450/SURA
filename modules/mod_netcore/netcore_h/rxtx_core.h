#ifndef __RXTX_CORE_H__
#define __RXTX_CORE_H__

#include "buss_ditr.h"

typedef struct
{
	rsn_u1		idx;                ///<
	rsn_u1          kni_port_cnt;
	rsn_lcore	lcore_id;           ///<
	rsn_numa	numa_id;            ///< CPU socket id
	bool		power_save;
	bool		enable_buss;
	bool		forward;

	void		*buss_ditr_p;        ///< 当前分发器生产者
	void		*buss_ditr;
	rsn_u2		kni_vid[8];
	rsn_u4		kni_addr;           ///< kni接口的ip地址
}tRxTxPerCore;

typedef struct
{
	rsn_u1		power_save;
	rsn_u1		nop_factor;
	rsn_u1		enable_buss;
	rsn_u1		forward;
	rsn_u1		debug_all;
	rsn_u1		kni_port_cnt;
	rsn_u4		kni_addr;           ///< kni接口的ip地址
	rsn_u2		kni_vid[8];
} tRxTxConf;

#define PKT_UF_TX_FORCE     (1 << 0)
#define PKT_UF_DROP         (1 << 1)
#define PKT_UF_HOLD         (1 << 2)

#define PKT_SET_UF_TX_FORCE(pkt)    do{(pkt)->uflags |= PKT_UF_TX_FORCE;}while(0)
#define PKT_SET_UF_DROP(pkt)        do{(pkt)->uflags |= PKT_UF_DROP;    }while(0)
//#define PKT_SET_UF_HOLD(pkt)        do{(pkt)->uflags |= PKT_UF_HOLD;    }while(0)

#define PKT_GET_UF_TX_FORCE(pkt)        ((pkt)->uflags & PKT_UF_TX_FORCE)
#define PKT_GET_UF_DROP(pkt)            ((pkt)->uflags & PKT_UF_DROP)
//#define PKT_GET_UF_HOLD(pkt)            ((pkt)->uflags & PKT_UF_HOLD)

extern __thread tRxTxPerCore mt_rxtx_per_core;

#endif

