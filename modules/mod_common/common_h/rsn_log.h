/*
 * tinylog
 * Copyright (C) 2018-2025 Ruilin Peng (Nick) <pymumu@gmail.com>
 * https://github.com/pymumu/tinylog
 */

#ifndef _RSN_LOG_H
#define _RSN_LOG_H

#include "tinlog.h"
#include "modules.h"

#ifdef __cplusplus
extern "C"{
#endif


#define rsn_log_debug(...)	tlog(TLOG_DEBUG, ##__VA_ARGS__)
#define rsn_log_info(...)	tlog(TLOG_INFO, ##__VA_ARGS__)
#define rsn_log_notice(...)	tlog(TLOG_NOTICE, ##__VA_ARGS__)
#define rsn_log_warn(...)	tlog(TLOG_WARN, ##__VA_ARGS__)
#define rsn_log_error(...)	tlog(TLOG_ERROR, ##__VA_ARGS__)
#define rsn_log_fatal(...)	tlog(TLOG_FATAL, ##__VA_ARGS__)


typedef enum
{
	PRO_DEBUG	= 0,
	PRO_INFO	= 1,
	PRO_NOTICE	= 2,
	PRO_WARN	= 3,
	PRO_ERROR	= 4,
	PRO_FATAL	= 5,
	PRO_OFF		= 6,
	PRO_END		= 7
}rsn_log_level;


#define RSN_LOG(level, ...)	tlog(level, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif
#endif


