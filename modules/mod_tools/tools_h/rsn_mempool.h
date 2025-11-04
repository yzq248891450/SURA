
/*!
   @file rsn_mempool.h
   @version 1.0
   @brief mempool for rsn lib
   @details this mempool implication,used extern 8bytes for pool mark
*/

#ifndef _RSN_MEMPOOL_H_
#define _RSN_MEMPOOL_H_


/**
 * @addtogroup RSN_MEMPOOL
 * @{
*/

#define RSN_MEMPOOL_F_NO_CACHE_ALIGN	0x0002 /**< Do not align objs on cache lines.*/
#define RSN_MEMPOOL_F_SP_PUT		0x0004 /**< Default put is "single-producer".*/
#define RSN_MEMPOOL_F_SC_GET		0x0008 /**< Default get is "single-consumer".*/

typedef void	rsn_mempool; /// mempool type define
typedef void	rsn_mempool_iter_data;


/*!
   create mempool with numa(socket id),this will use dpdk's huge page,make sure you have enough hugepage memery
   @param name  give a name for the mempool
   @param size  the size for every node
   @param count the capcity for mempool,The number of elements in the ring (must be a power of 2).
   @param socket_id the numa no for mempool
   @param flags  RSN_MEMPOOL_F_SP_PUT|RSN_MEMPOOL_F_SC_GET|RSN_MEMPOOL_F_NO_CACHE_ALIGN
   @return  NULL for failed,and mempool address for success
*/
extern rsn_mempool *rsn_mempool_create_with_socket(const char *name, rsn_u4 elt_size, rsn_u4 count, rsn_numa numa_id,rsn_u2 flags);

/*!
   create mempool with numa(socket id),this will use malloc to alloc memery
   @param name  give a name for the mempool
   @param size  the size for every node
   @param count the capcity for mempool,The number of elements in the ring (must be a power of 2).
   @return  NULL for failed,and mempool address for success
*/
extern rsn_mempool *rsn_mempool_create(const char *name, rsn_u4 elt_size, rsn_u4 count,rsn_u2 flags);

/*!
   alloc memery from mempool
   @param pool  mempool to alloc memery
   @return  NULL for failed,and mem address for success
*/
extern void* rsn_mempool_alloc(rsn_mempool *pool);

/*!
   free memery to mempool
   @param pool  mempool to alloc memery
   @param mem   the mem addr to free
*/
extern void rsn_mempool_free(void *mempool, void *node);

extern void rsn_mempool_destroy(rsn_mempool *mpool);

/*!
   print all mempool's stat to buf
   @param buf buffer addr
   @param len the capcity for buffer
   @return string len of print
*/
int rsn_mempool_stats2sting(char *buf, int len);

/*!
 * @brief   function    清空内存池的统计
 * @param   mpool       需要清空统计的内存池，如果为NULL则清空所有内存池统计
 * @return  void
 */
extern void rsn_mempool_reset_stats(rsn_mempool *mpool);


/*!
 * @brief   function            创建内存池遍历临时数据结构
 * @param   mem_pool_name       内存池名称
 * @return  失败返回NULL，否则返回对应的遍历临时数据结构
 */
rsn_mempool_iter_data *rsn_mempool_create_iter_data(const char *mem_pool_name);

/*!
 * @brief   function        释放内存池遍历临时数据结构
 * @param   iter_data       需要释放的内存池遍历临时数据结构
 * @return  void
 */
void rsn_mempool_free_iter_data(rsn_mempool_iter_data *iter_data);


/*!
 * @brief   function        获取内存池中下一个有效的数据
 * @param   iter_data       内存池遍历临时数据结构
 * @return  NULL说明遍历结束，否则返回内存池中下一个有效的数据结构
 */
void *rsn_mempool_iter_get_next(rsn_mempool_iter_data *iter_data);


/*! @} */

#endif

