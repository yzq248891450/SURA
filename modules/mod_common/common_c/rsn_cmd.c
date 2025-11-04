#include "rsn_cmd.h"
#include "modules.h"
#include "rsn_lock.h"
#include "rsn_log.h"
#include "rsn_def.h"

typedef struct
{
	uint8_t		enable;
	uint16_t	tcpport;
	char		server_ip[128];
}cmd_server_t;

static cmd_server_t _cmd_conf = {
	.enable		= 1,
	.tcpport	= 60013,
	.server_ip	= "0.0.0.0",
};

typedef struct cmd_modules_s
{
	struct	cmd_modules_s *next;
	char	module[32];
	char	action[32];
	fCmdHandle	fn;
}cmd_modules_t;

#define	MAX_CMD_NUM	1024
static	cmd_modules_t	*_cmd_modules_pool	= NULL;
static	cmd_modules_t	*_cmd_modules_list	= NULL;
static	cmd_modules_t	*_cmd_modules_last	= NULL;
static	char		*_cmd_out_buf		= NULL;
static	int		_cmd_alloc_fail		= 0;
static	int		_cmd_buf_size		= 1024 * 18;
static	tRsnMutex	_cmd_lock;

static cmd_modules_t *
rsn_cmd_alloc()
{
	cmd_modules_t *p = NULL;
	if ((p = _cmd_modules_list) != NULL) {
		_cmd_modules_list = p->next;
		if (p > _cmd_modules_last)
			_cmd_modules_last = p;
	}
	else {
		_cmd_alloc_fail++;
	}
	return p;
}

void rsn_cmd_register(__rsn_unused char *module, __rsn_unused char *action,
		fCmdHandle fn, __rsn_unused char *userdata)
{
	cmd_modules_t *p;
	if (!(p = rsn_cmd_alloc())) {
		return;
	}
	snprintf(p->module, 32, "%s", module);
	snprintf(p->action, 32, "%s", action);
	p->fn = fn;
}

static int
rsn_cmd_ioctl(char *indata)
{
	uint64_t idx = 0;
	char *module = NULL;
	char *action = NULL;
	char *userdata = NULL;
	module = indata;
	for (idx = 0; idx < strlen(indata); idx++) {
		if (indata[idx] == ' ') {
			if (action == NULL) {
				action = indata + idx + 1;
			}
			else
			if (userdata == NULL) {
				userdata = indata + idx + 1;
			}
		}
	}
	rsn_log_info("recv cmd str [%s]\n", indata);
	if (module == NULL || action == NULL) {
		return snprintf(_cmd_out_buf, _cmd_buf_size, "%s",
				"input the cmd error!\n");
	}
	cmd_modules_t *p;
	for (p = &_cmd_modules_pool[0]; p <= _cmd_modules_last; p++) {
		if (strncmp(p->module, module, strlen(p->module))) {
			continue;
		}
		if (!strncmp(p->action, action, strlen(p->action))) {
			return p->fn(userdata, _cmd_out_buf, _cmd_buf_size);
		}
	}
	return 0;
}

int rsn_cmd_minit()
{
	int n;
	size_t szmem;

	szmem = MAX_CMD_NUM * sizeof(cmd_modules_t);
	_cmd_modules_pool = malloc(szmem);
	if (_cmd_modules_pool == NULL) {
		rsn_log_warn("calloc cmd_pool fail\n");
		return -1;
	}

	_cmd_modules_last = _cmd_modules_pool;
	for (n = MAX_CMD_NUM - 1; n >= 0; n--) {
		_cmd_modules_pool[n].next = _cmd_modules_list;
		_cmd_modules_list = &_cmd_modules_pool[n];
	}

	_cmd_out_buf = malloc(_cmd_buf_size);
	if (_cmd_out_buf == NULL) {
		rsn_log_warn("malloc the out buf error!\n\n");
		exit(-1);
	}
	return 0;
}

void *
rsn_cmd_server_init()
{
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		return NULL;
	}

	char recvbuf[4096] = {0};
	int has_send = 0;
	size_t to_send = 0;
	int bytes_send = 0;

	struct sockaddr_in server;
	server.sin_family = AF_INET;
	server.sin_port = htons(_cmd_conf.tcpport);

	if (inet_pton(AF_INET, _cmd_conf.server_ip, &server.sin_addr) <= 0) {
		close(sockfd);
		return NULL;
	}

	int flag = 1;
	if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &flag, sizeof(flag)) < 0) {
		close(sockfd);
		return NULL;
	}

	if (bind(sockfd, (const struct sockaddr *)&server, sizeof(struct sockaddr)) != 0) {
		close(sockfd);
		return NULL;
	}

	if (listen(sockfd, 20) != 0) {
		close(sockfd);
		return NULL;
	}

	while (1) {
		int client_fd;
		struct sockaddr_in client_addr;
		socklen_t addrlen = sizeof(struct sockaddr_in);
		client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
		if (client_fd < 0) {
			continue;
		}

		char client_ip[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
		int recvlen = recv(client_fd, recvbuf, sizeof(recvbuf) - 1, 0);
		if (recvlen <= 0) {
			close(client_fd);
			continue;
		}
		recvbuf[recvlen] = '\0';

		mutex_lock(&_cmd_lock);
		int original_size = rsn_cmd_ioctl(recvbuf);
		int net_size = htonl(original_size);
		int ret = send(client_fd, (int *)&net_size, sizeof(int), 0);
		if (ret < 0) {
			mutex_unlock(&_cmd_lock);
			close(client_fd);
			continue;
		}

		char ack_buf[16] = {0};
		recvlen = recv(client_fd, ack_buf, sizeof(ack_buf) - 1, 0);
		if (recvlen > 0) {
			ack_buf[recvlen] = '\0';
			if (strncmp(ack_buf, "success", 7) == 0) {
				bytes_send = 0;
				has_send = 0;
				while (original_size > 0) {
					to_send = (original_size > 1024) ? 1024 : original_size;
					bytes_send = send(client_fd, _cmd_out_buf + has_send, to_send, 0);

					if (bytes_send <= 0) {
						break;
					}
					original_size -= bytes_send;
					has_send += bytes_send;
				}
			}
		}
		mutex_unlock(&_cmd_lock);
		close(client_fd);
	}
	close(sockfd);
	return NULL;
}

static int
rsn_cmd_stat(__rsn_unused char *indata, __rsn_unused char *response,
		__rsn_unused int response_size)
{
	int offset = 0;
	offset += snprintf(response + offset, response_size - offset,
			"cmd_alloc_num:%u\n", _cmd_alloc_fail);
	offset += snprintf(response + offset, response_size - offset,
			"cmd_server_enable:%u\n", _cmd_conf.enable);
	offset += snprintf(response + offset, response_size - offset,
			"cmd_server_ip:%s\n", _cmd_conf.server_ip);
	offset += snprintf(response + offset, response_size - offset,
			"cmd_server_port:%u\n", _cmd_conf.tcpport);
	return offset;
}

int rsn_mod_cmd_init(__rsn_unused int args, __rsn_unused char *argv[])
{
	if (rsn_cmd_minit() < 0) {
		rsn_log_warn("cmd module init error!\n");
		exit(-1);
	}
	rsn_cmd_register("cmd", "stat", rsn_cmd_stat, NULL);
	rsn_cmd_register("module", "list", module_list, NULL);
	mutex_init(&_cmd_lock);
	rsn_log_info("cmd module init success!\n");
	return 0;
}

static module_t _cmd_module = {
	.idx		= MOD_CMD,
	.enable		= 1,
	.module_name	= "cmd_module",
	.module_fn	= rsn_mod_cmd_init,
	.ioctl_fn	= NULL
};

RSN_MOD_REGISTER(_cmd_module);
