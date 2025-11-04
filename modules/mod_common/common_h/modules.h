#ifndef _MODULES_H__
#define _MODULES_H__

#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <ctype.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define	MOD_MAX		1<<10
#define	MOD_PREV	0x000
#define	MOD_LOG		MOD_PREV + 10
#define	MOD_CMD		MOD_PREV + 12
#define	MOD_TOOLS	MOD_PREV + 14
#define	MOD_BUSSBASE	0x100
#define	MOD_AGENT	MOD_BUSSBASE + 1
#define	MOD_RXTX	MOD_BUSSBASE + 2

/* module init func */
typedef int (*mod_handle)(int args, char *argv[]);

/* module ioctl func */
typedef int (*ioctl_handle)(void *);

typedef struct
{
	int		idx;
	uint8_t		enable;
	char		*module_name;
	mod_handle	module_fn;
	ioctl_handle	ioctl_fn;
}module_t;

void _module_register(module_t *mod);
#define RSN_MOD_REGISTER(mod) \
static void __attribute__((constructor, used)) _module_constructor_##mod(void)\
{\
	_module_register(&mod); \
}

/* 模块初始化 */
void modules_init(int args, char *argv[]);

/* 模块状态 */
int module_list(char *indata, char *response, int response_size);

#endif


