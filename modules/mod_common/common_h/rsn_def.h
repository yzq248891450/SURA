/*!
 @file rsndef.h
 @version 1.0
 @brief RSNLib库基础宏定义文件
 @details Copyright(c) 2018 All Rights Reserved.
 */


#ifndef _RSNDEF_H
#define _RSNDEF_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/**
 * @addtogroup RSNLib
 * @{
*/


#ifdef __cplusplus
extern "C"{
#endif

#define UNIT_TB     (1099511627776L)
#define UNIT_GB     (1073741824)
#define UNIT_MB     (1048576)
#define UNIT_KB     (1024)
#define UNIT_Tb     (1000000000000L)
#define UNIT_Gb     (1000000000)
#define UNIT_Mb     (1000000)
#define UNIT_Kb     (1000)

#ifndef CR
#define CR          '\r'
#endif

#ifndef LF
#define LF          '\n'
#endif

#ifndef CRLF
#define CRLF        "\r\n"
#endif

#ifndef CRLFCRLF
#define CRLFCRLF    "\r\n\r\n"
#endif

/*! Branch prediction helpers. */
#ifndef likely
#define likely(c) __builtin_expect(!!(c), 1)
#endif
#ifndef unlikely
#define unlikely(c) __builtin_expect(!!(c), 0)
#endif


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef uint8_t     rsn_u1;
typedef uint16_t    rsn_u2;
typedef uint32_t    rsn_u4;
typedef uint64_t    rsn_u8;
typedef __uint128_t rsn_u16;

typedef int8_t      rsn_s1;
typedef int16_t     rsn_s2;
typedef int32_t     rsn_s4;
typedef int64_t     rsn_s8;
typedef __int128_t  rsn_s16;

typedef rsn_s1      rsn_port;
typedef rsn_s1      rsn_numa;
typedef rsn_u1      rsn_lcore;

__extension__
typedef void    *RSN_CACHE_LINE[0];   /**< generic marker for a cache line in a structure */
__extension__
typedef void    *RSN_MARKER[0];   /**< generic marker for a point in a structure */
__extension__
typedef uint8_t  RSN_MARKER8[0];  /**< generic marker with 1B alignment */
__extension__
typedef uint64_t RSN_MARKER64[0];  /**< marker that allows us to overwrite 8 bytes with a single assignment */

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define RSN_COMPILE_TIME __TIME__  ///< RSNLib库编译时间.
#define RSN_COMPILE_DATE __DATE__  ///< RSNLib库编译日期.

#define RSN_NUMA_ANY         (SOCKET_ID_ANY)            ///<
#define RSN_LCORE_ANY        (rsn_lcore)(-1)            ///<

///最大支持NUMA节点的数量
#define RSN_MAX_NUMA       (RTE_MAX_NUMA_NODES)

///最大支持的网络接口数量
#define RSN_MAX_NETDEVS     (RTE_MAX_ETHPORTS)

///最大支持逻辑CPU核的数量
#define RSN_MAX_LCPUS     (RTE_MAX_LCORE)

typedef enum {
	RSN_NICTYPE_PHY = 0x00,		///< 物理网络接口标记值.
	RSN_NICTYPE_VIR =  0x01		///< 虚拟网络接口标记值.
} eRsnNetdevType;

///最大读取文件的每行长度
#define RSN_MAX_LINE_SIZE   1024

///哈希函数计算种子
#define RSN_MURMUR_SEED 0xEE6B27EB


///定义成功和失败状态的标记值.
typedef enum
{
	RFAIL   = 0,      //< Define failure.
	ROK     = 1       //< Define success.
} RCODE;

///定义BOOL类型的值.
typedef enum
{
	RFALSE = 0,    //< Define False.
	RTRUE  = 1,    //< Define True.
} rbool;


///默认的日志记录等级.
#ifndef RSN_LOG_LEVEL
#define RSN_LOG_LEVEL    PRI_DEBUG
#endif


#ifndef typeof
#define typeof __typeof__
#endif

#define RSN_POWEROF2(x) ((((x)-1) & (x)) == 0)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define swap64(val) (((val) >> 56) |\
                    (((val) & 0x00ff000000000000ll) >> 40) |\
                    (((val) & 0x0000ff0000000000ll) >> 24) |\
                    (((val) & 0x000000ff00000000ll) >> 8)   |\
                    (((val) & 0x00000000ff000000ll) << 8)   |\
                    (((val) & 0x0000000000ff0000ll) << 24) |\
                    (((val) & 0x000000000000ff00ll) << 40) |\
                    (((val) << 56)))


#if __BYTE_ORDER == __LITTLE_ENDIAN
///长整型数的网络序转主机序
#define rsn_ntohl(val)  ((((val) & 0xFF000000)>>24) | (((val) & 0x00FF0000)>>8) | (((val) & 0x0000FF00)<<8 ) | (((val) & 0x000000FF)<<24))

///短整型数的网络序转主机序
#define rsn_ntohs(val)  ((((val) & 0xFF00)>>8) | (((val) & 0x00FF)<<8))

///长整型数的主机序转网络序
#define rsn_htonl(val)  rsn_ntohl(val)

///短整型数的主机序转网络序
#define rsn_htons(val)  rsn_ntohs(val)

// 8 字节整数网络字节序转换
#define rsn_hton64(val) swap64(val)
#define rsn_ntoh64(val) rsn_hton64(val)
#else  /* BIG_ENDIAN */
#define rsn_htonl(val)  (val)
#define rsn_ntohl(val)  (val)
#define rsn_htons(val)  (val)
#define rsn_ntohs(val)  (val)
#define rsn_hton64(val) (val)
#define rsn_ntoh64(val) (val)
#endif


///原子操作函数求和
#define rsn_atomic_fetch_add(val, off)  __sync_fetch_and_add(val, off)
#define rsn_atomic_fetch_sub(val, off)  __sync_fetch_and_sub(val, off)
#define rsn_atomic_release(val)         __sync_lock_release(val)

#define RSN_CACHE_LINE_SIZE  (64)

#ifndef RT_CACHE_LINE_SIZE
#define RT_CACHE_LINE_SIZE 64
#endif

#define __rsn_aligned(a)         __attribute__((__aligned__(a)))
#define __rsn_cache_aligned      __rsn_aligned(RSN_CACHE_LINE_SIZE)
#define __rsn_packed             __attribute__((__packed__))
#define __rsn_unused             __attribute__((__unused__))

/*!
 * Align @val to power of @align.
 * @align must be power of 2.
 * @return value will not greater than @val.
 */
#define rsn_align_floor(val, align) (typeof(val))((val) & (~((typeof(val))((align) - 1))))

/*!
 * Align @val to power of @align.
 * @align must be power of 2.
 * @return value will not less than @val.
 */
#define rsn_align_ceil(val, align) rsn_align_floor(((val) + ((typeof(val)) (align) - 1)), align)


///错误输出信息缓冲结构体定义
typedef struct
{
	rsn_u2 err_size;
	char   err_buf[512];
} __attribute__((__packed__)) rsn_errinfo;


#define L_STRBUF    (1024)          ///< 常用的字符串缓冲大小定义.
#define L_NAME      (NAME_MAX+1)    ///< 系统支持的最大名称长度,255+'\0'=256
#define L_PATH      (PATH_MAX)      ///< 系统支持的最大目录长度,4k


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
}
#endif

/*! @} */

#endif /* _RSNDEF_H */


