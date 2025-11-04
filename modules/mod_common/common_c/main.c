#include "modules.h"
#include "rsn_cmd.h"
#include "rsn_log.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <sys/resource.h>
#include <execinfo.h>

#define BACKTRACE_SIZE	16
#define CRASH_LOG_DIR	"/var/crash"

void crash_handler(int sig)
{
	void *array[BACKTRACE_SIZE];
	size_t size;
	char **strings;
	size_t i;

	size = backtrace(array, BACKTRACE_SIZE);
	strings = backtrace_symbols(array, size);
	mkdir(CRASH_LOG_DIR, 0777);
	time_t t = time(NULL);
	struct tm *tm_info = localtime(&t);
	char timestamp[20];
	strftime(timestamp, sizeof(timestamp), "%Y%m%d-%H%M%S", tm_info);
    
	char crash_file[256];
	snprintf(crash_file, sizeof(crash_file), "%s/crash-%s-%d.log", 
				CRASH_LOG_DIR, timestamp, getpid());
	FILE *f = fopen(crash_file, "w");
	if (f) {
		fprintf(f, "Error: signal %d received at %s\n", sig, timestamp);
		fprintf(f, "Stack trace:\n");
		for (i = 0; i < size; i++) {
			fprintf(f, "%s\n", strings[i]);
		}
		fclose(f);
		rsn_log_info("Crash report saved to: %s\n", crash_file);
	} else {
		rsn_log_info("Failed to create crash report: %s\n", strerror(errno));
	}

	free(strings);
	if (sig == SIGSEGV || sig == SIGABRT) {
		struct rlimit core_limit;
		core_limit.rlim_cur = RLIM_INFINITY;
		core_limit.rlim_max = RLIM_INFINITY;
		setrlimit(RLIMIT_CORE, &core_limit);

		signal(sig, SIG_DFL);
		kill(getpid(), sig);
	}
}

static void
setup_crash_handling()
{
	struct rlimit core_limit;
	core_limit.rlim_cur = RLIM_INFINITY;
	core_limit.rlim_max = RLIM_INFINITY;
	setrlimit(RLIMIT_CORE, &core_limit);
	char core_pattern[64];
	snprintf(core_pattern, sizeof(core_pattern), "%s/core-%%e-%%p-%%t", CRASH_LOG_DIR);
	FILE *f = fopen("/proc/sys/kernel/core_pattern", "w");
	if (f) {
		fprintf(f, "%s", core_pattern);
		fclose(f);
	}
	mkdir(CRASH_LOG_DIR, 0777);
	signal(SIGSEGV, crash_handler);
	signal(SIGABRT, crash_handler);
	signal(SIGILL, crash_handler);
	signal(SIGFPE, crash_handler);
}

int main(int argc, char *argv[])
{
	/* 程序崩溃 */
	setup_crash_handling();

	/* module init */
	modules_init(argc, argv);

	/* cmd server */
	rsn_cmd_server_init();

	/* exit child process */
	while(1) {
		sleep(1);
	}
}
