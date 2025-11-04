/*!
 @file rsnlib.h
 @version 1.0
 @brief RSNLib库基础头文件
 @details Copyright(c) 2017 All Rights Reserved.
 */


#ifndef _RSN_LIB_H
#define _RSN_LIB_H

/**
 * @addtogroup RSNLib
 * @{
*/

#define _XOPEN_SOURCE
#define _GNU_SOURCE

#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <endian.h>
#include <assert.h>
#include <syslog.h>
#include <math.h>
#include <pthread.h>
#include <errno.h>
#include <iconv.h>
#include <limits.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <fcntl.h>
#include <dirent.h>
#include <signal.h>
#include <poll.h>

#include "rsn_def.h"
#include "rsn_mempool.h"

#if 0
#include <rte_eal.h>
#include <rte_config.h>
#include <rte_malloc.h>
#include <rte_memcpy.h>
#include <rte_cycles.h>
#include <rte_lcore.h>
#include <rte_atomic.h>
#include <rte_prefetch.h>
#include <rte_common.h>
#include <rte_meter.h>
#include <rte_vect.h>
#include <rte_launch.h>
#include <rte_errno.h>
#include <rte_ring.h>
#include <rte_mbuf.h>

#include "rsndef.h"
#include "rsn_malloc.h"
#include "rsn_common.h"
#include "rsn_lock.h"
#include "rsn_xlist.h"
#include "rsn_refcnt.h"
#include "rsn_time.h"
#include "rsn_meter.h"
#include "rsn_dtb.h"
#include "rsn_string.h"
#include "rsn_utils.h"
#include "rsn_hash.h"
#include "rsn_worker.h"
#include "rsn_tcp_connection.h"
#include "rsn_tcp_port.h"
#include "rsn_udp_port.h"
#include "rsn_cmd.h"
#include "rsn_lru_cache.h"
#include "rsn_conf.h"

#include "rsn_print_colors.h"
#include "rsn_log.h"
#include "rsn_error.h"
#include "rsn_ring.h"
#include "rsn_mempool.h"
#include "rsn_mmdt.h"

#include "rsn_ether.h"
#include "rsn_l3hdr.h"
#include "rsn_net.h"
#include "rsn_netdev.h"
#include "rsn_rxtx.h"
#include "rsn_pcap_replay.h"
#include "rsn_netmisc.h"
#include "rsn_stats.h"
#include "rsn_cpu_idle.h"
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///Global var define area.


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Public function defines.
/*!
 * @brief   function    获取RSNLib库的信息.
 * @param   void
 * @return  char*       当前库的信息-成功；
 */
extern char *rsn_libmod_info(void);

/*!
 * @brief   function    获取RSNLib库的版本号.
 * @param   void
 * @return  char*       当前库的版本号-成功；
 */
extern char *rsn_libmod_get_libver(void);

/*!
 * @brief   function    获取RSNLib库的名字.
 * @param   void
 * @return  char*       当前库的名字-成功；
 */
extern char *rsn_libmod_get_libname(void);

/*!
 * @brief   function    获取RSNLib库发布校验值.
 * @param   void
 * @return  char*       当前库的发布校验值-成功；
 */
extern char *rsn_libmod_get_hashstr(void);

/*!
 * @brief   function    获取RSNLib库发布编译时的时间信息.
 * @param   void
 * @return  当前库的发布编译时的时间信息-成功；
 */
extern char *rsn_libmod_get_compile_time(void);

/*!
 * @brief   function				检查RSNLib库发布编译时的特性信息是否和用户的设置匹配.
 * @param   rte_pktmbuf_headroom	用户编译时使用的RTE_PKTMBUF_HEADROOM
 * @param   error					返回false时返回提示信息
 * @return							true表示匹配;false表示不匹配
 */
bool rsn_libmod_check_character(int rte_pktmbuf_headroom, char **error);

/*!
 * @brief   function    初始化RSNLib库函数.
 * @param   lcore_mask_ 库所使用的数据处理的CPU列表，位掩码方式表示.
 * @param   argc_       传递的参数个数
 * @param   argv_       传递的参数详细内容
 * @return  int         0-成功,Other-失败；
 */
extern int rsn_libmod_init(rsn_u16 lcore_mask, int argc, char **argv, char **errinfo);

/*!
 * @brief   function    关闭RSNLib库.
 * @param   void
 * @return  int         0-成功,Other-失败；
 */
extern int rsn_libmod_close(void);

/*!
 * @brief   function    获取license认证的私有key
 * @return  rsn_u8      私有key
 */
extern rsn_u8 rsn_libmod_get_license_prikey(void);

/*!
 * @brief   function    检验license管理员密码是否正确
 * @param   pass        用户输入的密码
 * @return  RCODE       是否检验通过
 */
extern RCODE rsn_libmod_check_license_pass(char *pass);


#ifdef __cplusplus
}
#endif
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*! @} */

#endif  ///End _RSN_LIB_H


