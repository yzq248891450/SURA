/*
 * tinylog
 * Copyright (C) 2018-2025 Ruilin Peng (Nick) <pymumu@gmail.com>
 * https://github.com/pymumu/tinylog
 */

#ifndef _RSN_HOOKER_H
#define _RSN_HOOKER_H

#include "modules.h"
#include "rsn_def.h"

#ifdef __cplusplus
extern "C"{
#endif
/* 最大数量hooer */
#define MAX_HOOKER	1<<10
/* 业务hooker */
#define BASE_HOOKER	0x000
#define L2L4_HOOKER	BASE_HOOKER + 1
#define BUSS_HOOKER	0x100
#define GSWIFI_HOOKER	BUSS_HOOKER + 1;

typedef int (*HOOKERFN_T)(void *ctx);

typedef struct rsn_hooker
{
	char*		desc;
	HOOKERFN_T	fn;
	rsn_u1		hook;
	rsn_u1		flags;
#define HOOKER_IPV4	0x01
#define HOOKER_IPV6	0x02
#define HOOKER_RUNNING	0x04
	u_int16_t	order;
	struct rsn_hooker*	next;
	void*		cookie;
	void*		cookie6;
} rsn_hooker_t;

void _hooker_register(rsn_hooker_t *hooker);
#define RSN_HOOKER_REGISTER(hooker) \
static void __attribute__((constructor, used)) _module_constructor_##hooker(void)\
{\
	_hooker_register(&mod); \
}

/* hooker */
int hooker_exec(void *pkts);


#ifdef __cplusplus
}
#endif
#endif



