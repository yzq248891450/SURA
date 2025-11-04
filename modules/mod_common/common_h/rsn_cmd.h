#ifndef _RSN_CMD_H__
#define _RSN_CMD_H__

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

#ifdef __cplusplus
extern "c"{
#endif

typedef struct rsn_cmdarg {
	/* input value */
	int	ca_cmd;		/* cmd identifier [in] */
	int	ca_alen;	/* argument block length [in] */
	char*	ca_arg;		/* argument block [in] */

	/* 
	 * if result is returned by a shared memory, ca_shmid 
	 * stores the id of the shared memory block. if ca_shmid
	 * is 0, then no shared memory used. ca_rlen is the size
	 * of the SHM block.
	 */
	int	ca_shmid;	/* [in] */
	int8_t	ca_getdesc;	/* get application and group dictionary? [in] */
	int8_t	ca_eof;		/* is eof iterator? */
	u_int16_t	ca_flags;
#define JOS_CMDF_SAVETOFILE	0x0001	/* save to file */
#define JOS_CMDF_LOADCFG	0x0002	/* load from file */
#define JOS_CMDF_APPFLAG1	0x0004
#define JOS_CMDF_APPFLAG2	0x0008
//#define JOS_CMDF_ISFULL		0x0010
	void*	ca_file;
	
	/* output value */
	int	ca_errno;	/* error number, 0 success [out] */
	char	ca_errmsg[120];	/* error description, [out] */
	u_int32_t ca_index1;
	u_int32_t ca_index2;
	int	ca_retval;	/* returned value, [out] */
	int	ca_pos;
	int	ca_rlen;	/* length of result block, [in|out] */
	char*	ca_result; /* [in|out] */

	int	ca_cookie;	/* cookie for specificed command [in|out] */
	union {
		u_int32_t	u32val;	/* input time and output time, [in|out]  */
		void*		ptrval;
	} ca_ptru32;

	u_int32_t  ca_curtime;	/* current system time, [out] */
} rsn_cmdarg_t;


/* Module IO commands */
#define MIO_CMD_FIRST		0x0800
#define MIO_CMD_ENABLE		0x0800       /* enable the module */
#define MIO_CMD_DISABLE		0x0801       /* disable the module */
#define MIO_CMD_STAT		0x0802	
#define MIO_CMD_OBJADD		0x0803
#define MIO_CMD_OBJRMV		0x0804
#define MIO_CMD_OBJSET		0x0805
#define MIO_CMD_OBJGET		0x0806
#define MIO_CMD_OBJLIST		0x0807
#define MIO_CMD_OBJLOAD		0x0808
#define MIO_CMD_CONFIG		0x0809
#define MIO_CMD_DEBUG		0x0810
#define MIO_CMD_DPILOAD		0x0811
#define MIO_CMD_SNAPSHOT	0x0812
#define MIO_CMD_CFGCHANGED	0x0813
#define MIO_CMD_OBJDUMP		0x0814
#define MIO_CMD_LAST		0x0814

#define MIO_CMD_START		0x1000
#define MIO_CMD_SAVECFG		0x1000       /* save configuration */
#define MIO_CMD_LOADCFG		0x1001       /* load configuration */
#define MIO_CMD_SETCFG		0x1002       /* set configuration */
#define MIO_CMD_NOTIFYEXIT	0x1020       /* system want to exit */
#define MIO_CMD_POSTCFG		0x1021	     /* after config load */

typedef int (*fCmdHandle)(char *usrdata, char *response, int response_size);

/* server init */
void rsn_cmd_register(char *module, char *action,
		fCmdHandle fn, char *userdata);

/* cmd module init */
int rsn_mod_cmd_init();

void *rsn_cmd_server_init();

#ifdef __cplusplus
}
#endif

#endif



