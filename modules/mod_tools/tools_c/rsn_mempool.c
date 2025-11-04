#include "rsn_def.h"
#include "rsn_mempool.h"
#include "modules.h"
#include "rsn_log.h"
#include "rsn_xlist.h"
#include "rsn_cmd.h"
#include <stddef.h>

typedef struct mempool_xlist_s
{
	struct mempool_xlist_s *next;
	char	data[0];
}mempool_xlist_t;

/* 内存池结构体 */
typedef struct mempool_s
{
	struct mempool_s *next;
	rsn_u4		elt_size;
	rsn_u4		count;
	rsn_u4		alloc;
	rsn_u4		freenum;
	rsn_u4		alloc_fail;
	char		pool_name[32];
	rsn_mempool	*pool;
	rsn_mempool	*flist;
	rsn_mempool	*last;
}mempool_t;

/* 内存池状态信息维护 */
#define MAX_POOL_NUM	1024
static mempool_t	*_mempool_pool = NULL;
static mempool_t	*_mempool_flist = NULL;
static mempool_t	*_mempool_last = NULL;
static rsn_u4		_mempool_alloc = 0;
static rsn_u4		_mempool_alloc_fail = 0;

static mempool_t *
rsn_mempool_find(const char *pool_name)
{
	if (pool_name[0] == '\0') {
		return NULL;
	}
	mempool_t *p;

	for (p = _mempool_pool; p < _mempool_last; p++) {
		if (strcmp(p->pool_name, pool_name) == 0 && p->pool) {
			return p;
		}
	}

	if ((p = _mempool_flist) != NULL) {
		_mempool_flist = p->next;
		if (p > _mempool_last)
			_mempool_last = p;
		_mempool_alloc++;
	}
	else {
		_mempool_alloc_fail++;
	}
	return p;
}

rsn_mempool *
rsn_mempool_create(const char *name, rsn_u4 elt_size, 
        rsn_u4 count, __rsn_unused rsn_u2 flags)
{
	rsn_u4 idx = 0;
	mempool_t *p = NULL;

	if ((p = rsn_mempool_find(name)) == NULL) {
		return NULL;
	}

	snprintf(p->pool_name, sizeof(p->pool_name), "%s", name);
	p->count = count;
	p->elt_size = elt_size;
	p->flist = NULL;
	p->last = NULL;

	for (idx = 0; idx < count; idx++) {
		struct mempool_xlist_s *new_node = malloc(sizeof(struct mempool_xlist_s) + elt_size);
		if (new_node == NULL) {
			while (p->flist != NULL) {
				struct mempool_xlist_s *to_free = p->flist;
				p->flist = ((struct mempool_xlist_s *)p->flist)->next;
				free(to_free);
			}
			p->next = _mempool_flist;
			_mempool_flist = p;
			return NULL;
		}
		new_node->next = NULL;
		if (p->flist == NULL) {
			p->flist = new_node;
			p->last = new_node;
		} else {
			((struct mempool_xlist_s *)p->last)->next = new_node;
			p->last = new_node;
		}
	}
	return p;
}

void *
rsn_mempool_alloc(rsn_mempool *mempool)
{
	if (mempool == NULL) {
		return NULL;
	}
	mempool_t *pool = (mempool_t *)mempool;
	if (pool->flist == NULL) {
		return NULL;
	}
	mempool_xlist_t *p = (mempool_xlist_t *)pool->flist;
	pool->flist = p->next;

	if (pool->last == p) {
		pool->last = NULL;
	}
	pool->alloc++;
	return p->data;
}


void rsn_mempool_free(void *mempool, void *mem)
{
	if (mempool == NULL || mem == NULL) {
		return;
	}
	mempool_t *pool = (mempool_t *)mempool;
	mempool_xlist_t *node = (mempool_xlist_t *)((char *)mem - offsetof(mempool_xlist_t, data));

	node->next = (mempool_xlist_t *)pool->flist;
	pool->flist = node;
	pool->freenum++;

	if (pool->last == NULL) {
		pool->last = node;
	}
	return;
}

void rsn_mempool_destroy(rsn_mempool *mpool)
{
	if (mpool == NULL) {
		return;
	}

	mempool_t *p;
	for (p = _mempool_pool; p < _mempool_last; p++) {
		if (p->pool != mpool) {
			continue;
		}
		p->alloc	= 0;
		p->alloc_fail	= 0;
		p->count	= 0;
		p->elt_size	= 0;
		p->flist	= NULL;
		p->last		= NULL;
		p->pool_name[0] = '\0';
		free(p->pool);
		p->next = _mempool_flist;
		_mempool_flist = p;
		p = NULL;
	}
	return;
}

static int
rsn_mempool_stat_show(__rsn_unused char *indata, __rsn_unused char *rsponse,
			__rsn_unused int rsponse_size)
{
	int offset = 0;
	mempool_t *p;

	offset += snprintf(rsponse + offset, rsponse_size - offset, "%-10s %-10s %-10s %-10s %-10s\n",
				"name", "count", "eltsize", "allocnum", "freenum");
	for (p = _mempool_pool; p <= _mempool_last; p++) {
		if (p->pool_name[0] == '\0') {
			continue;
		}
		offset += snprintf(rsponse + offset, rsponse_size - offset, 
					"%-10s %-10u %-10u %-10u %-10u\n",
					p->pool_name, 
					p->count, 
					p->elt_size, 
					p->alloc,
					p->freenum);
	}
	return offset;
}

static int
rsn_tools_minit(__rsn_unused int argc, __rsn_unused char *argv[])
{
	int n;
	size_t szmem;

	szmem = MAX_POOL_NUM * sizeof(mempool_t);
	_mempool_pool = malloc(szmem);
	if (_mempool_pool == NULL) {
		rsn_log_warn("calloc iptv_hls pool fail");
	}

	_mempool_last = _mempool_pool;
	for (n = MAX_POOL_NUM - 1; n >= 0; n--) {
		_mempool_pool[n].next = _mempool_flist;
		_mempool_flist = &_mempool_pool[n];
	}
	rsn_cmd_register("mempool", "stat", rsn_mempool_stat_show, NULL);
	rsn_log_info("tools module init success!\n");
	return 0;
}

static module_t _tools_module = {
	.idx		= MOD_TOOLS,
	.enable		= 1,
	.module_name	= "tools_module",
	.module_fn	= rsn_tools_minit,
	.ioctl_fn	= NULL,
};

RSN_MOD_REGISTER(_tools_module);

