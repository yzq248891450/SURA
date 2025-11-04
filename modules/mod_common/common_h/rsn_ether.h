/*!
 @file rsn_ether.h
 @version 1.0
 @brief RSNLib网络层二的头部及协议号定义
 @details Copyright(c) 2018 All Rights Reserved.
*/


#ifndef _RSN_ETHER_H_
#define _RSN_ETHER_H_

/**
 * @addtogroup RSN_L2DEF
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define ETHERTYPE_VINES_IP              0x0bad
#define ETHERTYPE_VINES_ECHO            0x0baf
#define ETHERTYPE_TRAIN                 0x1984
#define ETHERTYPE_CGMP                  0x2001
#define ETHERTYPE_CENTRINO_PROMISC      0x2452  ///< Intel Centrino promiscuous packets
#define ETHERTYPE_3C_NBP_DGRAM          0x3c07
#define ETHERTYPE_XNS_IDP               0x0600
#define ETHERTYPE_IP                    0x0800  ///< ipv4
#define ETHERTYPE_X25L3                 0x0805
#define ETHERTYPE_ARP                   0x0806  ///< ARP
#define ETHERTYPE_DEC                   0x6000
#define ETHERTYPE_DNA_DL                0x6001
#define ETHERTYPE_DNA_RC                0x6002
#define ETHERTYPE_DNA_RT                0x6003
#define ETHERTYPE_LAT                   0x6004
#define ETHERTYPE_DEC_DIAG              0x6005
#define ETHERTYPE_DEC_CUST              0x6006
#define ETHERTYPE_DEC_SCA               0x6007
#define ETHERTYPE_ETHBRIDGE             0x6558  ///< transparent Ethernet bridging [RFC1701]
#define ETHERTYPE_RAW_FR                0x6559  ///< Raw Frame Relay [RFC1701]
#define ETHERTYPE_REVARP                0x8035
#define ETHERTYPE_DEC_LB                0x8038
#define ETHERTYPE_DEC_LAST              0x8041  ///< DEC Local Area Systems Transport
#define ETHERTYPE_ATALK                 0x809b
#define ETHERTYPE_SNA                   0x80d5
#ifndef ETHERTYPE_AARP
  #define ETHERTYPE_AARP                0x80f3
#endif
#define ETHERTYPE_IPX                   0x8137
#define ETHERTYPE_VLAN                  0x8100  ///< 802.1Q Virtual LAN
#define ETHERTYPE_SNMP                  0x814c  ///< SNMP over Ethernet, RFC 1089
#define ETHERTYPE_WCP                   0x80ff  ///< Wellfleet Compression Protocol
#define ETHERTYPE_ISMP                  0x81fd  ///< Cabletron Interswitch Message Protocol
#define ETHERTYPE_ISMP_TBFLOOD          0x81ff  ///< Cabletron Interswitch Message Protocol
#define ETHERTYPE_IPv6                  0x86dd  ///< ipv6
#define ETHERTYPE_CISCOWL               0x872d  ///< Cisco Wireless (Aironet)
#define ETHERTYPE_MAC_CONTROL           0x8808
#define ETHERTYPE_SLOW_PROTOCOLS        0x8809
#define ETHERTYPE_PPP                   0x880b  ///< no, this is not PPPoE
#define ETHERTYPE_MPLS                  0x8847  ///< MPLS unicast packet
#define ETHERTYPE_MPLS_MULTI            0x8848  ///< MPLS multicast packet
#define ETHERTYPE_PPPOED                0x8863  ///< PPPoE Discovery Protocol
#define ETHERTYPE_FOUNDRY               0x885a  ///< Some Foundry proprietary protocol
#define ETHERTYPE_PPPOES                0x8864  ///< PPPoE Session Protocol
#define ETHERTYPE_INTEL_ANS             0x886d  ///< Intel ANS (NIC teaming)
#define ETHERTYPE_MS_NLB_HEARTBEAT      0x886f  ///< MS Network Load Balancing heartbeat
#define ETHERTYPE_CDMA2000_A10_UBS      0x8881  ///< the byte stream protocol that is used for IP based micro-mobilitybearer
#define ETHERTYPE_EAPOL                 0x888e  ///< 802.1x Authentication
#define ETHERTYPE_PROFINET              0x8892  ///< PROFIBUS PROFInet protocol
#define ETHERTYPE_HYPERSCSI             0x889A  ///< HyperSCSI
#define ETHERTYPE_CSM_ENCAPS            0x889B  ///< Mindspeed Technologies www.mindspeed.com
#define ETHERTYPE_AOE                   0x88A2
#define ETHERTYPE_BRDWALK               0x88AE
#define ETHERTYPE_IEEE802_OUI_EXTENDED  0x88B7  ///< IEEE 802a OUI Extended Ethertype
#define ETHERTYPE_RSN_PREAUTH           0x88c7  ///< 802.11i Pre-Authentication
#define ETHERTYPE_TIPC                  0x88ca  ///< TIPC  (Transparent Inter Process Communication,
#define ETHERTYPE_LLDP                  0x88cc  ///< IEEE 802.1 Link Layer Discovery Protocol (LLDP)
#define ETHERTYPE_3GPP2                 0x88d2  ///< This will be used in a revision of the Interoperabi
#define ETHERTYPE_LOOP                  0x9000  ///< used for layer 2 testing (do i see my own frames on the wire)
#define ETHERTYPE_RTMAC                 0x9021  ///< RTnet: Real-Time Media Access Control
#define ETHERTYPE_RTCFG                 0x9022  ///< RTnet: Real-Time Configuration Protocol

#define ETHERTYPE_FCFT                  0xFCFC  ///< Type used to transport FC frames+MDS hdr internal to Cisco's MDS switch

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define ETHERTYPE_VLAN2     0x8200      ///< 802.1Q Virtual LAN
#define ETHERTYPE_VLAN3     0x88a8      ///< 802.1Q Virtual LAN
#define ETHERTYPE_VLAN4     0x9100      ///< 802.1Q Virtual LAN
#define ETHERTYPE_VLAN5     0x9200      ///< 802.1Q Virtual LAN


///GRE Flag define
#define ETH_GRE_CHKSUM      0x8000      ///< gre check sum exist or not.
#define ETH_GRE_ROUTE       0x4000      ///< gre route exist or not.
#define ETH_GRE_KEY         0x2000      ///< gre key exist or not.
#define ETH_GRE_SEQ         0x1000      ///< gre seq exist or not.
#define ETH_GRE_SRC_ROUTE   0x0800      ///< gre source route exist or not.
#define ETH_GRE_ACK         0x8000      ///< gre ack exist or not.

#define ETH_GRE_BASE_LEN    4

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///PPPOE proto define area.
#define PPP_PADDING     0x0001  ///< Padding Protocol
#define PPP_ROHC_SCID   0x0003  ///< ROHC small-CID
#define PPP_ROHC_LCID   0x0005  ///< ROHC large-CID
#define PPP_IP          0x0021  ///< Internet Protocol
#define PPP_OSI         0x0023  ///< OSI Protocol
#define PPP_DEC4        0x0025  ///< DECnet Phase IV
#define PPP_AT          0x0029  ///< AppleTalk Protocol
#define PPP_IPX         0x002b  ///< IPX protocol
#define PPP_VJC_COMP    0x002d  ///< VJ compressed TCP
#define PPP_VJC_UNCOMP  0x002f  ///< VJ uncompressed TCP
#define PPP_BPDU        0x0031  ///< Bridging PDU (spanning tree BPDU?)
#define PPP_ST          0x0033  ///< Stream Protocol (ST-II)
#define PPP_VINES       0x0035  ///< Banyan Vines
#define PPP_AT_EDDP     0x0039  ///< AppleTalk EDDP
#define PPP_AT_SB       0x003b  ///< AppleTalk SmartBuffered
#define PPP_MP          0x003d  ///< Multilink PPP
#define PPP_NB          0x003f  ///< NETBIOS Framing
#define PPP_CISCO       0x0041  ///< Cisco Systems
#define PPP_ASCOM       0x0043  ///< Ascom Timeplex
#define PPP_LBLB        0x0045  ///< Fujitsu Link Backup and Load Balancing
#define PPP_RL          0x0047  ///< DCA Remote Lan
#define PPP_SDTP        0x0049  ///< Serial Data Transport Protocol
#define PPP_LLC         0x004b  ///< SNA over LLC
#define PPP_SNA         0x004d  ///< SNA
#define PPP_IPV6HC      0x004f  ///< IPv6 Header Compression
#define PPP_KNX         0x0051  ///< KNX Bridging Data
#define PPP_ENCRYPT     0x0053  ///< Encryption
#define PPP_ILE         0x0055  ///< Individual Link Encryption
#define PPP_IPV6        0x0057  ///< Internet Protocol Version 6
#define PPP_MUX         0x0059  ///< PPP Multiplexing
#define PPP_RTP_FH      0x0061  ///< RTP IPHC Full Header
#define PPP_RTP_CTCP    0x0063  ///< RTP IPHC Compressed TCP
#define PPP_RTP_CNTCP   0x0065  ///< RTP IPHC Compressed Non TCP
#define PPP_RTP_CUDP8   0x0067  ///< RTP IPHC Compressed UDP 8
#define PPP_RTP_CRTP8   0x0069  ///< RTP IPHC Compressed RTP 8
#define PPP_STAMPEDE    0x006f  ///< Stampede Bridging
#define PPP_MPPLUS      0x0073  ///< MP+ Protocol
#define PPP_NTCITS_IPI  0x00c1  ///< NTCITS IPI
#define PPP_ML_SLCOMP   0x00fb  ///< single link compression in multilink
#define PPP_COMP        0x00fd  ///< compressed packet
#define PPP_STP_HELLO   0x0201  ///< 802.1d Hello Packet
#define PPP_IBM_SR      0x0203  ///< IBM Source Routing BPDU
#define PPP_DEC_LB      0x0205  ///< DEC LANBridge100 Spanning Tree
#define PPP_CDP         0x0207  ///< Cisco Discovery Protocol
#define PPP_NETCS       0x0209  ///< Netcs Twin Routing
#define PPP_STP         0x020b  ///< Scheduled Transfer Protocol
#define PPP_EDP         0x020d  ///< Extreme Discovery Protocol
#define PPP_OSCP        0x0211  ///< Optical Supervisory Channel Protocol
#define PPP_OSCP2       0x0213  ///< Optical Supervisory Channel Protocol
#define PPP_LUXCOM      0x0231  ///< Luxcom
#define PPP_SIGMA       0x0233  ///< Sigma Network Systems
#define PPP_ACSP        0x0235  ///< Apple Client Server Protocol
#define PPP_MPLS_UNI    0x0281  ///< MPLS Unicast
#define PPP_MPLS_MULTI  0x0283  ///< MPLS Multicast
#define PPP_P12844      0x0285  ///< IEEE p1284.4 standard - data packets
#define PPP_ETSI        0x0287  ///< ETSI TETRA Networks Procotol Type 1
#define PPP_MFTP        0x0289  ///< Multichannel Flow Treatment Protocol
#define PPP_RTP_CTCPND  0x2063  ///< RTP IPHC Compressed TCP No Delta
#define PPP_RTP_CS      0x2065  ///< RTP IPHC Context State
#define PPP_RTP_CUDP16  0x2067  ///< RTP IPHC Compressed UDP 16
#define PPP_RTP_CRDP16  0x2069  ///< RTP IPHC Compressed RTP 16
#define PPP_CCCP        0x4001  ///< Cray Communications Control Protocol
#define PPP_CDPD_MNRP   0x4003  ///< CDPD Mobile Network Registration Protocol
#define PPP_EXPANDAP    0x4005  ///< Expand accelarator protocol
#define PPP_ODSICP      0x4007  ///< ODSICP NCP
#define PPP_DOCSIS      0x4009  ///< DOCSIS DLL
#define PPP_LZS         0x4021  ///< Stacker LZS
#define PPP_REFTEK      0x4023  ///< RefTek Protocol
#define PPP_FC          0x4025  ///< Fibre Channel
#define PPP_EMIT        0x4027  ///< EMIT Protocols
#define PPP_IPCP        0x8021  ///< IP Control Protocol
#define PPP_OSICP       0x8023  ///< OSI Control Protocol
#define PPP_XNSIDPCP    0x8025  ///< Xerox NS IDP Control Protocol
#define PPP_DECNETCP    0x8027  ///< DECnet Phase IV Control Protocol
#define PPP_ATCP        0x8029  ///< AppleTalk Control Protocol
#define PPP_IPXCP       0x802b  ///< IPX Control Protocol
#define PPP_BRIDGENCP   0x8031  ///< Bridging NCP
#define PPP_SPCP        0x8033  ///< Stream Protocol Control Protocol
#define PPP_BVCP        0x8035  ///< Banyan Vines Control Protocol
#define PPP_MLCP        0x803d  ///< Multi-Link Control Protocol
#define PPP_NBCP        0x803f  ///< NETBIOS Framing Control Protocol
#define PPP_CISCOCP     0x8041  ///< Cisco Systems Control Protocol
#define PPP_ASCOMCP     0x8043  ///< Ascom Timeplex Control Protocol (?)
#define PPP_LBLBCP      0x8045  ///< Fujitsu LBLB Control Protocol
#define PPP_RLNCP       0x8047  ///< DCA Remote Lan Network Control Protocol
#define PPP_SDCP        0x8049  ///< Serial Data Control Protocol
#define PPP_LLCCP       0x804b  ///< SNA over LLC Control Protocol
#define PPP_SNACP       0x804d  ///< SNA Control Protocol
#define PPP_KNXCP       0x8051  ///< KNX Bridging Control Protocol
#define PPP_ECP         0x8053  ///< Encryption Control Protocol
#define PPP_ILECP       0x8055  ///< Individual Encryption Control Protocol
#define PPP_IPV6CP      0x8057  ///< IPv6 Control Protocol
#define PPP_MUXCP       0x8059  ///< PPPMux Control Protocol
#define PPP_STAMPEDECP  0x806f  ///< Stampede Bridging Control Protocol
#define PPP_MPPCP       0x8073  ///< MP+ Contorol Protocol
#define PPP_IPICP       0x80c1  ///< NTCITS IPI Control Protocol
#define PPP_SLCC        0x80fb  ///< single link compression in multilink control
#define PPP_CCP         0x80fd  ///< Compression Control Protocol
#define PPP_CDPCP       0x8207  ///< Cisco Discovery Protocol Control Protocol
#define PPP_NETCSCP     0x8209  ///< Netcs Twin Routing
#define PPP_STPCP       0x820b  ///< STP - Control Protocol
#define PPP_EDPCP       0x820d  ///< Extreme Discovery Protocol Control Protocol
#define PPP_ACSPC       0x8235  ///< Apple Client Server Protocol Control
#define PPP_MPLSCP      0x8281  ///< MPLS Control Protocol
#define PPP_P12844CP    0x8285  ///< IEEE p1284.4 standard - Protocol Control
#define PPP_ETSICP      0x8287  ///< ETSI TETRA TNP1 Control Protocol
#define PPP_MFTPCP      0x8287  ///< Multichannel Flow Treatment Protocol
#define PPP_LCP         0xc021  ///< Link Control Protocol
#define PPP_PAP         0xc023  ///< Password Authentication Protocol
#define PPP_LQR         0xc025  ///< Link Quality Report protocol
#define PPP_SPAP        0xc027  ///< Shiva Password Authentication Protocol
#define PPP_CBCP        0xc029  ///< CallBack Control Protocol
#define PPP_BACP        0xc02b  ///< Bandwidth Allocation Control Protocol
#define PPP_BAP         0xc02d  ///< Bandwidth Allocation Protocol
#define PPP_CONTCP      0xc081  ///< Container Control Protocol
#define PPP_CHAP        0xc223  ///< Cryptographic Handshake Auth. Protocol
#define PPP_RSAAP       0xc225  ///< RSA Authentication Protocol
#define PPP_EAP         0xc227  ///< Extensible Authentication Protocol
#define PPP_SIEP        0xc229  ///< Mitsubishi Security Information Exchange Protocol*/
#define PPP_SBAP        0xc26f  ///< Stampede Bridging Authorization Protocol
#define PPP_PRPAP       0x0281  ///< Proprietary Authentication Protocol
#define PPP_PRPAP2      0x0283  ///< Proprietary Authentication Protocol
#define PPP_PRPNIAP     0x0481  ///< Proprietary Node ID Authentication Protocol


///PPPOE 头部长度定义
#define PPPOE_HDR_LEN   6

///MPLS数据包头部长度
#define RSN_MPLS_HLEN   4


///PPPOE消息定义
#define PPPOE_DATA        0x00  ///< pppoe code of data.
#define PPPOE_PADI        0x09  ///< pppoe code of PADI(active discovery initiation)
#define PPPOE_PADO        0x07  ///< pppoe code of PADO(active discovery offer)
#define PPPOE_PADR        0x19  ///< pppoe code of PADR(active discovery request)
#define PPPOE_PADS        0x65  ///< pppoe code of PADS(active discovery section-confirmation)
#define PPPOE_PADT        0xa7  ///< pppoe code of PADT(active discovery terminate)


///PPPOE会话状态
#define PPPOE_STATE_PADT        0x00    ///< PPPOE PADT code.
#define PPPOE_STATE_PADI        0x01    ///< PPPOE PADI code.
#define PPPOE_STATE_PADO        0x02    ///< PPPOE PADO code.
#define PPPOE_STATE_PADR        0x03    ///< PPPOE PADR code.
#define PPPOE_STATE_PADS        0x04    ///< PPPOE PADS code.

#define PPPOE_STATE_NAME_OK     0x01
#define PPPOE_STATE_IP_OK       0x02

///PPPOE标记码定义
#define PPPOE_TAG               0x01

///PPPOE标记定义
#define PPPOE_TAG_SERV_NAME     0x01    ///< tag of server name.
#define PPPOE_TAG_AC_NAME       0x02    ///< tag of ac name.
#define PPPOE_TAG_HOST_UNIQ     0x03    ///< tag of host unique id.
#define PPPOE_TAG_AC_COOKIE     0x04    ///< tag of ac cookie.


///PPPOE用户认证码定义
#define PPPOE_AUTH_REQ          0x01    ///< pap author request(len-name,len-pass).
#define PPPOE_AUTH_ACK          0x02    ///< pap author ack.
#define PPPOE_AUTH_NAK          0x03    ///< pap author nak.
#define PPPOE_AUTH_REJ          0x04    ///< pap author reject.


///PPPOE IP 控制协议定义
#define PPPOE_IPCP_CFG_REQ      0x01    ///< IPCP config request.
#define PPPOE_IPCP_CFG_ACK      0x02    ///< IPCP config ack.
#define PPPOE_IPCP_CFG_NAK      0x03    ///< IPCP config nak.
#define PPPOE_IPCP_CFG_REJ      0x04    ///< IPCP config reject.


///PPPOE IPCP 参数值(0x8021)
#define PPPOE_IPCP_COMP_PROTO   0x02
#define PPPOE_IPCP_IP           0x03    ///< IPCP option of user's ip address.
#define PPPOE_IPCP_PRI_DNS      0x81    ///< IPCP option of user's primary DNS server.
#define PPPOE_IPCP_PRI_WINS     0x82    ///< IPCP option of user's primary WINS server.
#define PPPOE_IPCP_SEC_DNS      0x83    ///< IPCP option of user's secondary DNS server.
#define PPPOE_IPCP_SEC_WINS     0x84    ///< IPCP option of user's secondary WINS server.


///PPPOE链路控制协议定义
#define PPPOE_LCP_CFG_REQ       0x01    ///< LCP config request.
#define PPPOE_LCP_CFG_ACK       0x02    ///< LCP config ack.
#define PPPOE_LCP_CFG_NAK       0x03    ///< LCP config nak.
#define PPPOE_LCP_CFG_REJ       0x04    ///< LCP config reject.
#define PPPOE_LCP_TERM_REQ      0x05    ///< LCP termination request.
#define PPPOE_LCP_TERM_ACK      0x06    ///< LCP Terminate-Ack
#define PPPOE_LCP_CODE_REJ      0x07    ///< LCP Code-Reject
#define PPPOE_LCP_PROTO_REJ     0x08    ///< LCP proto reject.
#define PPPOE_LCP_ECHO_REQ      0x09    ///< LCP Echo-Request
#define PPPOE_LCP_ECHO_REP      0x0a    ///< LCP Echo-Reply
#define PPPOE_LCP_DIS_REQ       0x0b    ///< LCP Discard-Request
#define PPPOE_LCP_ID            0x0c    ///< LCP id.


///PPPOE PPP CHAP
#define PPP_CHAP_CHAL      0x01
#define PPP_CHAP_RESP      0x02
#define PPP_CHAP_SUCC      0x03
#define PPP_CHAP_FAIL      0x04

////////////////////////////////////////////////////////////////////////////////

#define ETH_MAC_ALEN      6        ///< Mac address length
#define ETH_HLEN          14       ///< ethernet header size.
#define VLAN_HLEN         4        ///< 802.1q Vlan头部长度
////////////////////////////////////////////////////////////////////////////////

///L2 ether address struct define.
struct _ether_addr
{
	rsn_u1 addr_bytes[ETH_MAC_ALEN];
} __attribute__((__packed__));


///L2 ethernet packet header define
typedef struct _ether_hdr
{
	struct _ether_addr  d_addr;     ///< 目的MAC地址
	struct _ether_addr  s_addr;     ///< 源MAC地址
	rsn_u2              ether_type; ///< 二层协议号
	char                data[0];    ///< 二层负载数据开始指针
} __attribute__((__packed__)) rsn_eth_hdr;


///ARP数据包头部定义
typedef struct _arp_hdr
{
	rsn_u2              hw_type;    ///< 物理层类型.
	rsn_u2              proto;      ///< ARP负载协议号标记.
	rsn_u1              hw_sz;      ///< hardware size.
	rsn_u1              proto_sz;   ///< proto size.
	rsn_u2              code;       ///< Option code.
	struct _ether_addr  srcmac;     ///< Send mac addr.
	rsn_u4              sndip;      ///< Send ip addr.
	struct _ether_addr  dstmac;     ///< Target mac addr.
	rsn_u4              dstip;      ///< Target ip addr.
	char                data[0];    ///< ARP负载数据开始指针.

} __attribute__((__packed__)) rsn_arp_hdr;

#define VLAN_ID_MASK	(0x0fff)

///VLAN数据包头部定义
typedef struct _vlan_hdr
{
	union {
		rsn_u2   vid;
#if __BYTE_ORDER == __LITTLE_ENDIAN
		struct
		{
			rsn_u2   id:4;
			rsn_u1   cfi:1;
			rsn_u1   pri:3;
			rsn_u2   id1:8;
		};
#else
		struct
		{
			rsn_u2   id :12;
			rsn_u1   cfi:1;
			rsn_u1   pri:3;
		};
#endif
	};
	rsn_u2  proto;
	char    data[0];

} __attribute__((__packed__)) rsn_vlan_hdr;



///PPPOE协议头部定义
typedef struct _pppoe_hdr
{
	rsn_u1 ver;       ///< PPPOE version(4) and type(4).
	rsn_u1 code;      ///< PPPOE code.
	rsn_u2 sid;       ///< PPPOE session id.
	rsn_u2 dlen;      ///< PPPOE payload len.
	rsn_u2 proto;     ///< PPP prototype.
	char   data[0];   ///< Payloads.

} __attribute__((__packed__)) rsn_pppoe_hdr;


///PPP协议头定义
typedef struct _ppp_hdr
{
	rsn_u2 sid;
	rsn_u2 dlen;    ///< Payload len or other(in l2tp).
	rsn_u2 proto;   ///< PPP协议负载的承载的数据类型标记.
	rsn_u1 code;
	rsn_u1 id;
	rsn_u2 len;
	char   data[0]; ///< 数据包负载指针.

} __attribute__((__packed__)) rsn_ppp_hdr;


///PPP连路控制协议头定义
typedef struct _plcp_hdr
{
	rsn_u1  code;
	rsn_u1  ident;
	rsn_u2  len;
	rsn_u4  mnum;
	char    data[0];

} __attribute__((__packed__)) rsn_plcp_hdr;



#define MPLS_ENTRY_LABEL_OFFSET 0
#define MPLS_ENTRY_LABEL_SHIFT  12
#define MPLS_ENTRY_LABEL_MASK   0x000fffff
#define MPLS_ENTRY_LABEL_BITS   (MPLS_ENTRY_LABEL_MASK << MPLS_ENTRY_LABEL_SHIFT)

#define MPLS_ENTRY_EXP_OFFSET   2       /* byte offset to EXP bits */
#define MPLS_ENTRY_EXP_SHIFT    9
#define MPLS_ENTRY_EXP_MASK     0x07
#define MPLS_ENTRY_EXP(mpls)    (((mpls)>>MPLS_ENTRY_EXP_SHIFT) & MPLS_ENTRY_EXP_MASK)
#define MPLS_ENTRY_EXP_BITS     (MPLS_ENTRY_EXP_MASK << MPLS_ENTRY_EXP_SHIFT)

#define MPLS_ENTRY_EOS_OFFSET   2       /* byte offset to EOS bit */
#define MPLS_ENTRY_EOS_SHIFT    8
#define MPLS_ENTRY_EOS_MASK     0x01    /* EOS bit in its byte */
#define MPLS_ENTRY_EOS(mpls)    (((mpls) >> MPLS_ENTRY_EOS_SHIFT) & MPLS_ENTRY_EOS_MASK)
#define MPLS_ENTRY_EOS_BIT      (MPLS_ENTRY_EOS_MASK << MPLS_ENTRY_EOS_SHIFT)

#define MPLS_ENTRY_TTL_OFFSET   3  /* byte offset to ttl field */
#define MPLS_ENTRY_TTL_SHIFT    0
#define MPLS_ENTRY_TTL_MASK     0xff
#define MPLS_ENTRY_TTL(mpls)    (((mpls) >> MPLS_ENTRY_TTL_SHIFT) & MPLS_ENTRY_TTL_MASK)
#define MPLS_ENTRY_TTL_BITS     (MPLS_ENTRY_TTL_MASK << MPLS_ENTRY_TTL_SHIFT)


/*!
   获取MPLS报文头部里的LABEL字段的值
   @param   val   MPLS头字段，主机序.
   @return  LABEL值
*/
static inline rsn_u4 rsn_mpls_get_label(rsn_u4 val)
{
	return (val >> MPLS_ENTRY_LABEL_SHIFT);
}

/*!
   获取MPLS报文头部里的Experimental字段的值
   @param   val   MPLS头字段，主机序.
   @return  Experimental的值
*/
static inline rsn_u4 rsn_mpls_get_exp(rsn_u4 val)
{
	return (MPLS_ENTRY_EXP(val));
}

/*!
   获取MPLS报文头部里的底部栈标签字段的值
   @param   val   MPLS头字段，主机序.
   @return  底部栈标签的值
*/
static inline rsn_u4 rsn_mpls_get_s(rsn_u4 val)
{
	return (MPLS_ENTRY_EOS(val));
}

/*!
   获取MPLS报文头部里的TTL字段的值
   @param   val   MPLS头字段，主机序.
   @return  TTL的值
*/
static inline rsn_u4 rsn_mpls_get_ttl(rsn_u4 val)
{
	return (MPLS_ENTRY_TTL(val));
}


#pragma pack(1)

///MPLS报文头部定义
typedef struct _mpls_hdr
{
	rsn_u4 head;
	char   data[0];

} rsn_mpls_hdr;

#pragma pack()



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*!
   判断两个MAC是否相同.
   @param ea1  MAC地址一.
   @param ea2  MAC地址二.
   @return  "1"-两个MAC地址相同, "0"-两个MAC地址不同；
*/
static inline int rsn_is_same_eth_addr(const struct _ether_addr *ea1, const struct _ether_addr *ea2)
{
	int i;
	for (i = 0; i < ETH_MAC_ALEN; i++)
		if (ea1->addr_bytes[i] != ea2->addr_bytes[i])
			return 0;

	return 1;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#ifdef __cplusplus
}
#endif


/*! @} */

#endif /* _RSN_ETHER_H_ */


