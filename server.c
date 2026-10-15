#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

struct cli_args {
	uint16_t port_num;
};

int handle_client(int client_socket) {
	ssize_t n = 0;
	char buf[1024];
	const char *hello = "HTTP/1.0 200 OK\r\n\r\n<h1>Hello World!</h1>";
	for (;;) {
		memset(buf, 0, sizeof(buf));
		n = read(client_socket, buf, sizeof(buf)-1);
		if (n < 0) {
			perror("read()");
			return -1;
		}
		if (n == 0) {
			printf("connection goes well\n");
			break;
		}
		printf("REQUEST:\n%s", buf);
		(void)write(client_socket, hello, strlen(hello));
		close(client_socket);
		break;
	}
	printf("\n");

	return 0;
}

void usage() {
	printf("\nport defaults to 8765 or specify with\n\t./server -p PORT_NUM\n\n");
}

int parse_args(struct cli_args * args, int argc, char * argv[]) {
	/* need to validate the command line arguments and put them in the struct return -1 on error */

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-p") == 0) {
			char * end;
			errno = 0;
			long port = strtol(argv[i+1], &end, 10);
			if (errno != 0 || end == argv[i+1] || *end != '\0' || port < 1 || port > 65535) {
				perror("bad port");
				return -1;
			}
			args->port_num = (uint16_t)port;
			if (i + 2 <= argc) {
				i++;
			}
		}
		if (strcmp(argv[i], "-h") == 0) {
			usage();
			return -2;
		}			
	}
	return 0;
}

int main(int argc, char *argv[]) {
	
	int rc = 0;
	struct sockaddr_in bind_addr;
	int tcp_socket = 0; 
	int ret = 0;
	int client_socket = 0;
	int enabled = true;
	struct cli_args args;
	int err = 0;

	args.port_num = 8765;

	err = parse_args(&args, argc, argv);

	if (err == -2) {
		return 1;
	}
	if (err < 0) {
		perror("invalid arguments");
		return 1;
	}
	
	memset(&bind_addr, 0, sizeof(bind_addr));
	tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
	if (tcp_socket == -1) {
		perror("socket");
		return 1;
	}
	printf("socket creation succeded\n");
	
	/* dont care if fails */
	(void)setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));

	bind_addr.sin_port = htons(args.port_num);
	bind_addr.sin_family = AF_INET;
	bind_addr.sin_addr.s_addr = INADDR_ANY; 
	rc = bind(tcp_socket, (const struct sockaddr *)&bind_addr, sizeof(bind_addr));
	if (rc < 0) {
		perror("bind()");
		ret = 1;
		goto exit;
	}
	printf("bind succeded\n");

	rc = listen(tcp_socket, SOMAXCONN);
	if (rc < 0) {
		perror("listen()");
		ret = 1;
		goto exit;
	}
	printf("listen succeded\n");

	for (;;) {
		printf("waiting for connections on %d\n", args.port_num);
		client_socket = accept(tcp_socket, NULL, NULL);
		printf("got a connecition");
		rc = handle_client(client_socket);
		/* ignored errors  */

	}

exit:
	close(tcp_socket);
	return ret;
}
