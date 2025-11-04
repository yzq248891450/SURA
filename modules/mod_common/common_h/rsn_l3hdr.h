/*!
 @file rsn_l3hdr.h
 @version 1.0
 @brief RSNLib网络层三的头部及协议号定义
 @details Copyright(c) 2018 All Rights Reserved.
*/


#ifndef _RSN_L3HDR_H_
#define _RSN_L3HDR_H_

/**
 * @addtogroup RSN_L3DEF
 * @{
 */


#ifdef __cplusplus
extern "C" {
#endif

#define IP_PROTO_HOP_BY_HOP     0       ///< Hop-by-Hop Options Header
#define IP_PROTO_ICMP           1       ///< ontrol message protocol - RFC792
#define IP_PROTO_IGMP           2       ///< group mgmt protocol - RFC1112
#define IP_PROTO_GGP            3       ///< gateway^2 (deprecated) - RFC823
#define IP_PROTO_IPIP           4       ///< IP inside IP - RFC2003
#define IP_PROTO_IPV4           4       ///< IP header
#define IP_PROTO_STREAM         5       ///< Stream - RFC1190, RFC1819
#define IP_PROTO_TCP            6       ///< TCP - RFC792
#define IP_PROTO_CBT            7       ///< CBT - <A.Ballardie@cs.ucl.ac.uk>
#define IP_PROTO_EGP            8       ///< exterior gateway protocol - RFC888
#define IP_PROTO_IGP            9       ///< any private interior gateway protocol ...
#define IP_PROTO_IGRP           9       ///< ... and used by Cisco for IGRP
#define IP_PROTO_BBN_RCC        10      ///< BBN RCC Monitoring
#define IP_PROTO_NVPII          11      ///< Network Voice Protocol - RFC741
#define IP_PROTO_PUP            12      ///< pup
#define IP_PROTO_ARGUS          13      ///< ARGUS
#define IP_PROTO_EMCON          14      ///< EMCON
#define IP_PROTO_XNET           15      ///< Cross net debugger - IEN158
#define IP_PROTO_CHAOS          16      ///< CHAOS
#define IP_PROTO_UDP            17      ///< user datagram protocol - RFC768
#define IP_PROTO_MUX            18      ///< multiplexing - IEN90
#define IP_PROTO_DCNMEAS        19      ///< DCN Measurement Subsystems
#define IP_PROTO_HMP            20      ///< Host Monitoring - RFC869
#define IP_PROTO_PRM            21      ///< Packet radio measurement
#define IP_PROTO_IDP            22      ///< xns idp
#define IP_PROTO_TRUNK1         23
#define IP_PROTO_TRUNK2         24
#define IP_PROTO_LEAF1          25
#define IP_PROTO_LEAF2          26
#define IP_PROTO_RDP            27      ///< Reliable Data Protocol - RFC908
#define IP_PROTO_IRT            28      ///< Internet Reliable Transation - RFC938
#define IP_PROTO_TP             29      ///< tp-4 w/ class negotiation - RFC905
#define IP_PROTO_BULK           30      ///< Bulk Data Transfer Protocol - RFC969
#define IP_PROTO_MFE_NSP        31      ///< MFE Network Services Protocol
#define IP_PROTO_MERIT          32      ///< MERIT Internodal Protocol
#define IP_PROTO_SEP            33      ///< Sequential Exchange Protocol
#define IP_PROTO_DCCP           33      ///< Datagram Congestion Control Protocol
#define IP_PROTO_3PC            34      ///< Third party connect protocol
#define IP_PROTO_IDPR           35      ///< Interdomain policy routing protocol
#define IP_PROTO_XTP            36      ///< XTP
#define IP_PROTO_DDP            37      ///< Datagram Delivery Protocol
#define IP_PROTO_CMTP           38      ///< Control Message Transport Protocol
#define IP_PROTO_TPPP           39      ///< TP++ Transport Protocol
#define IP_PROTO_IL             40      ///< IL Transport Protocol
#define IP_PROTO_IPV6           41      ///< IP6 header
#define IP_PROTO_SDRP           42      ///< Source demand routing protocol
#define IP_PROTO_ROUTING        43      ///< IP6 routing header
#define IP_PROTO_FRAGMENT       44      ///< IP6 fragmentation header
#define IP_PROTO_IDRP           45      ///< Inter-Domain Routing Protocol
#define IP_PROTO_RSVP           46      ///< Resource ReSerVation protocol
#define IP_PROTO_GRE            47      ///< General Routing Encapsulation
#define IP_PROTO_MHRP           48      ///< Mobile Host Routing Protocol
#define IP_PROTO_BNA            49      ///< BNA
#define IP_PROTO_ESP            50      ///< Encap Security Payload for IPv6 - RFC2406
#define IP_PROTO_AH             51      ///< Authentication Header for IPv6 - RFC2402
#define IP_PROTO_INSLP          52      ///< Integrated Net Layer Security
#define IP_PROTO_SWIPE          53      ///< IP with Encryption
#define IP_PROTO_NARP           54      ///< NBMA Address resolution protocol - RFC1735
#define IP_PROTO_MOBILE         55      ///< IP Mobility
#define IP_PROTO_TLSP           56      ///< Transport Layer Security Protocol using
										///< Kryptonet key management
#define IP_PROTO_SKIP           57      ///< SKIP
#define IP_PROTO_ICMPV6         58      ///< ICMP6  - RFC1883*/
#define IP_PROTO_NONE           59      ///< IP6 no next header - RFC1883
#define IP_PROTO_DSTOPTS        60      ///< IP6 destination options - RFC1883

/*! 61 is reserved by IANA for any host internal protocol */
/*!
 * The current Protocol Numbers list says that the IP protocol number for
 * mobility headers is 135; it cites draft-ietf-mobileip-ipv6-24, but
 * that draft doesn't actually give a number.
 *
 * It appears that 62 used to be used, even though that's assigned to
 * a protocol called CFTP; however, the only reference for CFTP is a
 * Network Message from BBN back in 1982, so, for now, we support 62,
 * as well as 135, as a protocol number for mobility headers.
 */
#define IP_PROTO_MIPV6_OLD      62      ///< Mobile IPv6
/*! 63 is reserved by IANA for any local network */
#define IP_PROTO_SATEXPAK       64
#define IP_PROTO_KRYPTOLAN      65
#define IP_PROTO_RVD            66      ///< MIT Remote virtual disk protocol
#define IP_PROTO_IPPC           67      ///< Internet Pluribus Packet Core
/*! 68 is reserved by IANA for any distributed file system */
#define IP_PROTO_SATMON         69      ///< SATNET Monitoring
#define IP_PROTO_VISA           70      ///< VISA Protocol
#define IP_PROTO_IPCV           71      ///< Internet Packet Core Utility
#define IP_PROTO_CPNX           72      ///< Computer Protocol Network Executive
#define IP_PROTO_CPHB           73      ///< Computer Protocol Heart Beat
#define IP_PROTO_WSN            74      ///< WANG Span Network
#define IP_PROTO_PVP            75      ///< Packet Video Protocol
#define IP_PROTO_BRSATMON       76      ///< Backroon SATNET Monitoring
#define IP_PROTO_SUNND          77      ///< SUN ND Protocol - Temporary
#define IP_PROTO_WBMON          78      ///< Wideband Monitoring
#define IP_PROTO_WBEXPAK        79      ///< Wideband EXPAK
#define IP_PROTO_EON            80      ///< ISO cnlp
#define IP_PROTO_VMTP           81
#define IP_PROTO_SVMTP          82      ///< Secure VMTP
#define IP_PROTO_VINES          83      ///< Vines over raw IP
#define IP_PROTO_TTP            84
#define IP_PROTO_NSFNETIGP      85      ///< NSFNET IGP
#define IP_PROTO_DGP            86      ///< Dissimilar Gateway Protocol
#define IP_PROTO_TCF            87
#define IP_PROTO_EIGRP          88
#define IP_PROTO_OSPF           89      ///< OSPF Interior Gateway Protocol - RFC1583
#define IP_PROTO_SPRITE         90      ///< SPRITE RPC protocol
#define IP_PROTO_LARP           91      ///< Locus Address Resolution Protocol
#define IP_PROTO_MTP            92      ///< Multicast Transport Protocol
#define IP_PROTO_AX25           93      ///< AX.25 frames
#define IP_PROTO_IPINIP         94      ///< IP within IP Encapsulation protocol
#define IP_PROTO_MICP           95      ///< Mobile Internetworking Control Protocol
#define IP_PROTO_SCCCP          96      ///< Semaphore communications security protocol
#define IP_PROTO_ETHERIP        97      ///< Ethernet-within-IP - RFC 3378
#define IP_PROTO_ENCAP          98      ///< encapsulation header - RFC1241*/
/*! 99 is reserved by IANA for any private encryption scheme */
#define IP_PROTO_GMTP           100
#define IP_PROTO_IFMP           101     ///< Ipsilon flow management protocol
#define IP_PROTO_PNNI           102     ///< PNNI over IP
#define IP_PROTO_PIM            103     ///< Protocol Independent Mcast
#define IP_PROTO_ARIS           104
#define IP_PROTO_SCPS           105
#define IP_PROTO_QNX            106
#define IP_PROTO_AN             107     ///< Active Networks
#define IP_PROTO_IPCOMP         108     ///< IP payload compression - RFC2393
#define IP_PROTO_SNP            109     ///< Sitara Networks Protocol
#define IP_PROTO_COMPAQ         110     ///< Compaq Peer Protocol
#define IP_PROTO_IPX            111     ///< IPX over IP
#define IP_PROTO_VRRP           112     ///< Virtual Router Redundancy Protocol
#define IP_PROTO_PGM            113     ///< Pragmatic General Multicast
/*! 114 is reserved by IANA for any zero hop protocol */
#define IP_PROTO_L2TP           115     ///< Layer Two Tunnelling Protocol
#define IP_PROTO_DDX            116     ///< D-II Data Exchange
#define IP_PROTO_IATP           117     ///< Interactive Agent Transfer Protocol
#define IP_PROTO_STP            118     ///< Schedule Transfer Protocol
#define IP_PROTO_SRP            119     ///< Spectralink Radio Protocol
#define IP_PROTO_UTI            120
#define IP_PROTO_SMP            121     ///< Simple Message Protocol
#define IP_PROTO_SM             122
#define IP_PROTO_PTP            123     ///< Performance Transparency Protocol
#define IP_PROTO_ISIS           124     ///< ISIS over IPv4
#define IP_PROTO_FIRE           125
#define IP_PROTO_CRTP           126     ///< Combat Radio Transport Protocol
#define IP_PROTO_CRUDP          127     ///< Combat Radio User Datagram
#define IP_PROTO_SSCOPMCE       128
#define IP_PROTO_IPLT           129
#define IP_PROTO_SPS            130     ///< Secure Packet Shield
#define IP_PROTO_PIPE           131     ///< Private IP Encapsulation within IP
#define IP_PROTO_SCTP           132     ///< Stream Control Transmission Protocol
#define IP_PROTO_FC             133     ///< Fibre Channel
#define IP_PROTO_RSVPE2EI       134     ///< RSVP E2E Ignore - RFC3175
#define IP_PROTO_MIPV6          135     ///< Mobile IPv6
#define IP_PROTO_UDPLITE        136     ///< Lightweight user datagram protocol - RFC3828
#define IP_PROTO_MPLS_IN_IP     137     ///< MPLS in IP - RFC4023
#define IP_PROTO_AX4000         173     ///< AX/4000 Testblock - non IANA
#define IP_PROTO_NCS_HEARTBEAT  224     ///< Novell NCS Heartbeat


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///IPV4地址长度
#define IPV4_ADDR_LEN    4

///IPV6地址长度
#define IPV6_ADDR_LEN    16

///IPV6基本数据包头部长度
#define IPV6_BASE_HLEN   40

///IPV6数据包IP分片包头部长度
#define IPV6_FRAG_HLEN   8

///IPV4数据包最小头部长度(bytes)
#define IP_MIN_HLEN      20

///获取IPV4数据包头部长度(bytes)
#define IP_HLEN(ip_pkt)  (ip_pkt->head_len << 2)

///获取IPV4数据包负载位置
#define IP_PDATA(ip_pkt) ((char *)ip_pkt + IP_HLEN(ip_pkt))

///Flags of frag of ip packet.
#define IP_FRAG_MASK     (ntohs(0x3FFF))

///more fragment flag.
#define IP_FRAG         (ntohs(0x2000))
#define IP_MORE_FRAG    (ntohs(0x2000))

///Don't fragment flag.
#define IP_NOFRAG       (ntohs(0x4000))
#define IP_DONT_FRAG    (ntohs(0x4000))

///IPV4包IP分片标记检测宏
#define IP_FRAGOFF      (ntohs(0x1FFF))


///Flags of frag of ip packet.
#define IP6_FRAG_MASK   (ntohs(0xFFF9))

///more fragment flag.
#define IP6_MORE_FRAG   (ntohs(0x0001))

///IPV6包IP分片标记检测宏
#define IP6_FRAGOFF     (ntohs(0xFFF8))

///L3 define.
#define RSN_TCP_MIN_HLEN    20
#define RSN_TCP_HLEN(tcp_pkt)  (tcp_pkt->hlen << 2)
#define RSN_TCP_DATA(tcp_pkt)  ((char *)tcp_pkt+RSN_TCP_HLEN(tcp_pkt))

#define RSN_TCPF_URG    0x20
#define RSN_TCPF_ACK    0x10
#define RSN_TCPF_PSH    0x08
#define RSN_TCPF_RST    0x04
#define RSN_TCPF_SYN    0x02
#define RSN_TCPF_FIN    0x01

#define RSN_HTTP_PORT   80   ///< HTTP Service port.
#define RSN_HTTPS_PORT  443  ///< HTTPS Service port.

///UDP数据包头部长度
#define RSN_UDP_HLEN        8

///基本的GRE数据包头部长度
#define RSN_GRE_BASE_HLEN   4




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#pragma pack(1)

///L3 layer IPV4 header define.
typedef  struct _ipv4_hdr
{
	union
	{
		rsn_u1  hdr_len;

	#if __BYTE_ORDER == __LITTLE_ENDIAN
		struct
		{
			rsn_u1   head_len:4;
			rsn_u1   ver:4;
		};
	#else
		struct
		{
			rsn_u1   ver:4;
			rsn_u1   head_len:4;
		};
	#endif

	};

	rsn_u1  tos;
	rsn_u2  tlen;     ///< IPV4数据包长度.
	rsn_u2  ipid;
	union
	{
		rsn_u2  frag_offset;

	#if __BYTE_ORDER == __LITTLE_ENDIAN
		struct
		{
			rsn_u1  offset1:5;
			rsn_u1  frag:1;
			rsn_u1  nofrag:1;
			rsn_u1  reserved:1;
			rsn_u1  offset:8;
		};
	#else
		struct
		{
			rsn_u2 reserved:1;
			rsn_u2 nofrag:1;
			rsn_u2 frag:1;
			rsn_u2 offset:13;
		};
	#endif

	};

	rsn_u1  ttl;
	rsn_u1  proto;       ///<  三层数据包协议号标记.
	rsn_u2  hdr_cksum;
	union {
		struct {
			union {
				rsn_u1	src_addr1[IPV4_ADDR_LEN];
				rsn_u4	src_addr;
			};

			union {
				rsn_u1	dst_addr1[IPV4_ADDR_LEN];
				rsn_u4	dst_addr;
			};
		};
		rsn_u8      addr_misc;
	};

	char    data[0];

} rsn_ipv4_hdr;


///L3 layer IPV6 header define.
typedef  struct _ipv6_hdr
{
	rsn_u4  version;
	rsn_u2  len;         ///< payload len. not including header.
	rsn_u1  next_hdr;
	rsn_u1  hop;

	union {
		rsn_u1  src_addr1[IPV6_ADDR_LEN];   ///< 128 bit.
		rsn_u4  src_addr4[4];
		rsn_u8  src_addr8[2];
		rsn_u16 src128;
	};

	union {
		rsn_u1  dst_addr1[IPV6_ADDR_LEN];   ///< 128 bit.
		rsn_u4  dst_addr4[4];
		rsn_u8  dst_addr8[2];
		rsn_u16 dst128;
	};


	char data[0];

} rsn_ipv6_hdr;


///L3 layer IPV6 fragment header define.
typedef struct _ipv6_fragment
{
	rsn_u1  next_hdr;
	rsn_u1  reserved;

	union
	{
		rsn_u2 fragoff;

	#if __BYTE_ORDER == __LITTLE_ENDIAN
		struct
		{
			rsn_u1  offset:8;
			rsn_u1  frag:1;
			rsn_u1  reserv1:2;
			rsn_u1  offset1:5;
		};
	#else
		struct
		{
			rsn_u2 offset:13;
			rsn_u2 reserv1:2;
			rsn_u2 flag:1;   ///< 数据包分片标记.
		};
	#endif

	};

	rsn_u4 id;
	char   data[0];

} rsn_ipv6_frag;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///L3 TCP header define.
typedef struct _tcp_hdr
{
	rsn_u2   src_port;
	rsn_u2   dst_port;
	rsn_u4   sent_seq;
	rsn_u4   recv_ack;

	union
	{
		rsn_u1   data_off;

	#if __BYTE_ORDER == __LITTLE_ENDIAN
		struct
		{
			rsn_u1   reserved:4;
			rsn_u1   hlen:4;
		};
	#else
		struct
		{
			rsn_u1   hlen:4;
			rsn_u1   reserved:4;
		};
	#endif

	};

	rsn_u1   tcp_flags;
	rsn_u2   rx_win;
	rsn_u2   cksum;
	rsn_u2   tcp_urp;   ///< TCP urgent pointer, if any.

	char     data[0];

} rsn_tcp_hdr;



///L3 UDP header define.
typedef struct _udp_hdr
{
	rsn_u2 src_port;     ///< UDP source port.
	rsn_u2 dst_port;     ///< UDP destination port.
	rsn_u2 dgram_len;    ///< UDP datagram length.
	rsn_u2 dgram_cksum;  ///< UDP datagram checksum.
	char   data[0];      ///< 数据包负载指针.

} rsn_udp_hdr;

typedef struct _sctp_chunk
{
	rsn_u1 chunk_type;
	rsn_u1 chunk_flags;
	rsn_u2 chunk_len;
	char   chunk_data[0];
}rsn_sctp_chunk;

///L3 SCTP header define.
typedef struct _sctp_hdr
{
	rsn_u2 src_port;     ///< source port.
	rsn_u2 dst_port;     ///< destination port.
	rsn_u4 veri_tag;     ///< verification tag.
	rsn_u4 cksum;        ///< checksum.
	rsn_sctp_chunk   data[0];      ///< 数据包chunk.
} rsn_sctp_hdr;


///GRE数据包基础头部定义
typedef struct _gre_hdr
{
	union
	{
		rsn_u2 flag;        ///< GRE参数标志字段.
		struct {
#if __BYTE_ORDER == __LITTLE_ENDIAN
			rsn_u1 flag2;
			rsn_u1 flag1;
#else
			rsn_u1 flag1;
			rsn_u1 flag2;
#endif
		};
		struct
		{
#if __BYTE_ORDER == __LITTLE_ENDIAN

			rsn_u1 rec_ctl:3;       ///< Recursion control.
			rsn_u1 sroute_bit:1;    ///< Strict Source Route Bit.
			rsn_u1 seq_bit:1;       ///< Seq Number字段标识位，1-启用.
			rsn_u1 key_bit:1;       ///< Key字段标识位，1-启用.
			rsn_u1 route_bit:1;     ///< Route字段标识位，1-启用.
			rsn_u1 cksum_bit:1;     ///< CheckSum字段标识位，1-启用.

			rsn_u1 ver:3;           ///< 版本号.
			rsn_u1 flags_resv:5;    ///< 保留字段.

#else
			rsn_u1 cksum_bit:1;     ///< CheckSum字段标识位，1-启用.
			rsn_u1 route_bit:1;     ///< Route字段标识位，1-启用.
			rsn_u1 key_bit:1;       ///< Key字段标识位，1-启用.
			rsn_u1 seq_bit:1;       ///< Seq Number字段标识位，1-启用.
			rsn_u1 sroute_bit:1;    ///< Strict Source Route Bit.
			rsn_u1 rec_ctl:3;       ///< Recursion control.

			rsn_u1 flags_resv:5;    ///< 保留字段.
			rsn_u1 ver:3;           ///< 版本号.
#endif
		};

	};

	rsn_u2 proto;    ///< Payload的协议编号（三层协议）.
	char   data[0];

} rsn_gre_hdr;

typedef struct
{
	rsn_u2 address_family;
	rsn_u1 sre_offset;
	rsn_u1 sre_length;
}rsn_gre_sroute_hdr;

typedef struct {
	rsn_u1		type;
	rsn_u1		code;
	rsn_u2		checksum;
	union {
		rsn_u4			un_data32[1];
		rsn_u2			un_data16[2];
		rsn_u1			un_data8[4];
	} icmp_dataun;
	rsn_u1 		data[0];
}rsn_icmp_hdr;

typedef struct {

	rsn_u1		icmp6_type;
	rsn_u1		icmp6_code;
	rsn_u2		icmp6_cksum;
	union {
		rsn_u4			un_data32[1];
		rsn_u2			un_data16[2];
		rsn_u1			un_data8[4];
	} icmp6_dataun;
	rsn_u1 		data[0];
}rsn_icmp6_hdr;

typedef union
{
	rsn_u1		addr1[IPV6_ADDR_LEN];   ///< 128 bit.
	rsn_u4		addr4[4];
	rsn_u8		addr8[2];
	rsn_u16		addr16;
} rsn_ip6_address;

typedef union
{
	struct {
		rsn_u4	pad[3];
		rsn_u4	ip4;
	};
	rsn_ip6_address	ip6;
	rsn_u1 as_u8[IPV6_ADDR_LEN];
	rsn_u8 as_u64[2];
	rsn_u16 as_u128;
} rsn_ip46_address;


///< VLAN使用的UDP端口
#define UDP_PORT_VXLAN          4789    ///< VXLAN 端口
#define UDP_PORT_VXLAN_GPE      4790    ///< VXLAN GTP端口
#define UDP_PORT_VXLAN_N        0xB512
#define UDP_PORT_VXLAN_GPE_N    0xB612

#define VXLAN_HDR_LEN  8

///< VXLAN下一个协议类型
#define VXLAN_IPV4     1
#define VXLAN_IPV6     2
#define VXLAN_ETHERNET 3
#define VXLAN_NSH      4
#define VXLAN_MPLS     5

#define VXLAN_VNI(flags)        (flags&0x04) ///< 判断VNI是否有效
#define VXLAN_NEXT_PROTO(flags) (flags&0x02) ///< 判断next_proto是否有效

typedef struct st_vxlan_hdr
{
	rsn_u1      flags;
	rsn_u1      resv1;
	rsn_u2      group_policy;           ///< Group Policy ID
	rsn_u4      vni:24;                 ///< VXLAN Network ID
	rsn_u4      resv:8;
} t_vxlan_hdr;

#pragma pack()


#ifdef __cplusplus
}
#endif


/*! @} */

#endif /* _RSN_L3HDR_H_ */



