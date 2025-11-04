#include "rsn_log.h"
#include "rsn_def.h"

static int
rsn_log_mod_init(__rsn_unused int args, __rsn_unused char *argv[])
{
	#define LOG_PATH	"/dev/shm/running_log.txt"
	tlog_init(LOG_PATH, 1024 * 1024 * 16, 10, 0, 0);
	return 0;
}

static module_t _rsn_log_module = {
	.idx 		= MOD_LOG,
	.enable		= 1,
	.module_name	= "log_module",
	.module_fn	= rsn_log_mod_init,
	.ioctl_fn	= NULL
};

RSN_MOD_REGISTER(_rsn_log_module);
