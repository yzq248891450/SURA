#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT	60013
#define BUFF_LEN	1024
#define SERVER_IP	"127.0.0.1"

int main(int argc, char *args[])
{
	char buf[BUFF_LEN] = {0};
	int idx = 0, offset = 0, sockfd;
	struct sockaddr_in server_addr;

	for (idx = 1; idx < argc; idx++) {
		offset += snprintf(buf + offset, BUFF_LEN - offset, "%s ", args[idx]);
	}

	if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
		perror("socket creation failed");
		exit(EXIT_FAILURE);
	}

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(SERVER_PORT);

	if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
		perror("invalid address");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		perror("connect failed");
		close(sockfd);
		exit(EXIT_FAILURE);
	}

	ssize_t bytes_sent = send(sockfd, buf, strlen(buf), 0);
	if (bytes_sent < 0) {
		perror("send failed");
		close(sockfd);
		return 0;
	}

	int bufsize;
	ssize_t bytes_read = 0;
	size_t total_read = 0;
	while (total_read < sizeof(bufsize)) {
		bytes_read = recv(sockfd, ((char *)&bufsize) + total_read, sizeof(bufsize) - total_read, 0);
		if (bytes_read < 0) {
			perror("receive size failed");
			close(sockfd);
			return 0;
		}
		else if (bytes_read == 0) {
			printf("Server closed connection prematurely\n");
			close(sockfd);
			return 0;
		}
		total_read += bytes_read;
        }
	bufsize = ntohl(bufsize);

	bytes_sent = send(sockfd, "success", 7, 0);
	if (bytes_sent < 0) {
		perror("send confirmation failed");
		close(sockfd);
		return 0;
	}

	int bytes_left = bufsize;
	while (bytes_left > 0)
	{
		int to_read = bytes_left > BUFF_LEN ? BUFF_LEN : bytes_left;
		bytes_read = recv(sockfd, buf, to_read, 0);
		if (bytes_read < 0) {
			break;
		}
		else if (bytes_read == 0) {
			break;
		}
		bytes_left -= bytes_read;
		// 安全输出数据，避免字符串终止问题
		fwrite(buf, 1, bytes_read, stdout); 
	}
	close(sockfd);
	return 0;
}

