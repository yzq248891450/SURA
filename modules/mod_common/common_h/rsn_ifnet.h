#ifndef _RSN_LOG_H
#define _RSN_LOG_H

/* bit map of if_flags */
#define IFF_UP		0x01		/* interface is up */
#define IFF_LINKUP	0x02		/* physical link is up */
#define IFF_RUNNING	0x04
#define IFF_LINKCHG	0x08		/* link status changed */
#define IFF_MIXMODE	0x10		/* incoming with up/down data */
#define IFF_IFSOFT	0x20		/* software interface */
#define IFF_STATEUP	0x40		/* LACP state */
#define IFF_KNIIF	0x80		/* KNI interface */

typedef struct mbuf {
	char*			m_pa;		/* physical address of the mbuf block */
	struct mbuf*		m_next;		/* next buffer in chain */
	void*			m_nextifp;	/* interface to xmit */
	void*			m_flow;
	void*			m_ipobj;
	union {
		char*		cdata;		/* location of data */
		u_int8_t*	u8data;
		u_int16_t*	u16data;
		void*		npmflow;
	} mdata;
	union {
		u_int8_t*	udata;
		char*		data;
		u_int16_t*	data16;
		u_int32_t*	data32;
		void*		npminfo;
	} m_appdata;				/* application data */

	u_int32_t		m_incoming;
	u_int16_t		m_len;		/* amount of data */
	u_int16_t		m_datlen;	/* data length */

	u_int16_t		m_flags;	/* flags */
	u_int8_t		m_tcpflags;	/* tcp flags */
	u_int8_t		m_wgid:7;
	u_int8_t		m_busy:1;

	u_int32_t		m_srcip;
	u_int32_t		m_dstip;
	u_int32_t		m_lport;

	union {
		u_int32_t	u32[3];
		struct {
			u_int16_t	apid;		/* application id */
			u_int8_t	ipoff;		/* offset of ip header */
			u_int8_t	proto;
			u_int16_t	inpxyid;	/* id of incoming proxy */
			int16_t		outpxyid;	/* id of outgoing proxy */
			u_int16_t	pppoesid;
			u_int16_t	phoff:7;	/* tcp,udp,icmp,... */
			u_int16_t	cgnat:1;
			u_int16_t	nxtpkt:1;
			u_int16_t	appchanged:1;
			u_int16_t	fptridx:1;
			u_int16_t	hashttphdr:1;
			u_int16_t	goodpkt4:1;
			u_int16_t	fragmf:1;	/* IP_MF */
			u_int16_t	fragoff:1;	/* ip fragment offset not zero */
			u_int16_t	ipv6:1;
		} x;
	} m_misc;

	u_int32_t	m_gtpdst;
	u_int32_t	m_gtptid;
	u_int32_t	m_pad32;
	struct mbuf*	m_prev;
	void*		m_httptr;
	struct mbuf*	m_nextpkt;
} jos_pktctx_t, jos_pktbuf_t;


struct ifnet {
	/* CACHE LINE 1 */
	struct ifnet*	if_next;
	void*		if_softc;	/* pointer to device specific data */
	struct ifnet*  	if_peer;	/* peer interface */
	int		(*if_poll)(struct ifnet* ifp, int qidx, struct mbuf **rx_pkts, uint16_t nb_pkts);
	struct mbuf*	(*if_xmit)(struct ifnet* ifp, int qidx, struct mbuf *mlist);
	void		(*if_recycle)(struct ifnet *ifp, int qidx);

	u_int32_t	if_txdrop;
	u_int16_t	if_mtu;
	u_int16_t	if_flags;	/* up/down, broadcast, etc. bitmap of IFF_x */

	u_int16_t	if_quota;	/* receive quota */
	u_int8_t	if_numqs;	/* # of driver RX/TX queues */
	u_int8_t	if_bypass;

	u_int8_t	if_index;	/* interface index */
	/*
	 * interface mode:
	 * if 0, means the interface is in monitor mode,
	 * otherwise the interface is in bridge mode.
	 * if_mode also tells which bridge the interface is on.
	 */
	u_int8_t	if_mode;	/* interface mode */
	u_int8_t	if_zone;	/* zone the interface belong to */
#define IFZ_INNER		0
#define IFZ_OUTER		1
	u_int8_t	if_lagroup;	/* Link Aggregation Group */

	/* CACHE LINE 2 */
	u_int16_t	if_speed;	/* current speed of the link */
	u_int16_t	if_physpeed;	/* physical speed of the link */
#define IF_SPEED_NONE	0
#define IF_SPEED_10M	1
#define IF_SPEED_100M	2
#define IF_SPEED_1000M	3
#define IF_SPEED_10000M	4
#define IF_SPEED_20000M 5
#define IF_SPEED_25000M 6
#define IF_SPEED_40000M 7
#define IF_SPEED_50000M 8
#define IF_SPEED_100000M 9
#define IF_SPEED_2500M	10
#define IF_SPEED_5000M 11
#define IF_SPEED_MAX	IF_SPEED_5000M

	u_int16_t	if_duplex;	/* link duplex */
#define IF_DUPLEX_NONE	0
#define IF_DUPLEX_HALF	1
#define IF_DUPLEX_FULL	2
	u_int16_t	if_media;
#define IFM_AUTO	0
#define IFM_100FD	1		/* 100M Full-Duplex */
#define IFM_1000FD	2		/* 1000M Full-Duplex */
#define IFM_10FD	3
#define IFM_2500FD	4
#define IFM_5GFULL	5
#define IFM_10GFULL	6

	struct ifextdata* if_extdata;
	u_int32_t	if_pad32[12];
};

#define IFNET_MAXRXQ	2


struct ifdata {
	u_int64_t	ifd_ipkts;
	u_int64_t	ifd_inbytes;
	u_int64_t	ifd_opkts;
	u_int64_t	ifd_outbytes;
	u_int64_t	ifd_rxmisspkts;
	u_int64_t	ifd_last_ipkts;
	u_int64_t	ifd_last_inbytes;
	u_int64_t	ifd_last_opkts;
	u_int64_t	ifd_last_outbytes;
	u_int64_t	ifd_rxqpkts[IFNET_MAXRXQ];
};


struct ifstat {
	struct ifdata 	lastdata;
	u_int32_t	lastupdate;

	/* pps */
	u_int32_t	ifpps_in;
	u_int32_t	ifpps_out;
	u_int32_t	ifpps_intcp;
	u_int32_t	ifpps_outtcp;
	u_int32_t	ifpps_inudp;;
	u_int32_t	ifpps_outudp;
	u_int32_t	ifpps_insyn;
	u_int32_t	ifpps_insynack;
	u_int32_t	ifpps_inicmp;
	u_int32_t	ifpps_infragment;

	/* bps */
	u_int64_t	ifbps_in;
	u_int64_t	ifbps_out;
	u_int64_t	ifbps_intcp;
	u_int64_t	ifbps_outtcp;
	u_int64_t	ifbps_inudp;
	u_int64_t	ifbps_outudp;
};


struct ifextdata
{
	struct ifdata	ifext_data;

	struct ifnet*	ifext_ifp;
	char		ifext_name[10];
	u_int8_t	ifext_macaddr[6];
	char*		ifext_desc;
	time_t		ifext_lastdowntime;
	u_int64_t	ifext_baudrate;

	struct ifstat	ifext_stat;
	void		(*statfn)(void *ca);
	void		(*syncstatfn)(struct ifnet *ifp);
	int		(*setmediafn)(struct ifnet *ifp, int media);
	void		(*phypowerfn)(struct ifnet *ifp, int updown);
	void		(*timerfn)(struct ifnet *ifp);
};

#endif

