#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

/* stuct to hold the command line arguments */
struct cli_args {
	uint16_t port_num;
};

char* load_file(const char* filename) {
	FILE* file = fopen(filename, "rb");
	if (file == NULL) {
		perror("File opening error");
		return NULL;
	}

	if (fseek(file, 0, SEEK_END) != 0) {
		perror("seek error");
		fclose(file);
		return NULL;
	}
	long file_size = ftell(file);
	if (file_size < 0) {
		perror("couldnt get file size");
		fclose(file);
		return NULL;
	}
	rewind(file);

	char *buffer = malloc(file_size+1);
	if (buffer == NULL) {
		perror("mem allocation error");
		fclose(file);
		return NULL;
	}

	size_t bytes_read = fread(buffer, 1, file_size, file);
	if (bytes_read < (size_t)file_size) {
		if (ferror(file)) {
			perror("error reading file");
			free(buffer);
			fclose(file);
			return NULL;
		}
	}
	
	buffer[bytes_read] = '\0';
	fclose(file);

	return buffer;
}

void send_http_shell(int client_socket, const char* filename) {
	const char *response_headers = 
    	"HTTP/1.1 200 OK\r\n"
		"Content-Type: text/html; charset=utf-8\r\n"
		"Transfer-Encoding: chunked\r\n" // <--- CRITICAL
    	"\r\n";
	char chunk_header[32];
	char* html_chunk = load_file(filename);
	write(client_socket, response_headers, strlen(response_headers));
	sprintf(chunk_header, "%X\r\n", (unsigned int)strlen(html_chunk));
	write(client_socket, chunk_header, strlen(chunk_header));
	write(client_socket, html_chunk, strlen(html_chunk));
	write(client_socket, "\r\n", 2);
	printf("%s\n", html_chunk);
	free(html_chunk);
}

void send_http_partial(int client_socket, const char* filename) {
	const char *response_headers = 
    	"HTTP/1.1 200 OK\r\n"
		"Content-Type: text/html; charset=utf-8\r\n"
		"Transfer-Encoding: chunked\r\n" // <--- CRITICAL
    	"\r\n";
	char chunk_header[32];
	char* html_chunk = load_file(filename);
	write(client_socket, response_headers, strlen(response_headers));
	sprintf(chunk_header, "%X\r\n", (unsigned int)strlen(html_chunk));
	write(client_socket, chunk_header, strlen(chunk_header));
	write(client_socket, html_chunk, strlen(html_chunk));
	write(client_socket, "\r\n", 2);
	write(client_socket, "0\r\n\r\n", 5);
	printf("%s\n", html_chunk);
	free(html_chunk);
}

/* called when a client connects */
int handle_client(int client_socket) {
	ssize_t n = 0;
	char buf[1024];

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
		printf("%s\n", buf);
		send_http_shell(client_socket, "index.html");
		sleep(3);
		send_http_partial(client_socket, "splash-screen.html");
		write(client_socket, "0\r\n\r\n", 5);


	}
	printf("\n");

	return 0;
}

/* usage print out */
void usage() {
	printf("\nport defaults to 8765 or specify with\n\t./server -p PORT_NUM\n\n");
}

/* parse arguments ignore ones that are not known */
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

/* main entry point */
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
		if (rc < 0) {
            goto exit;
        }

	}

exit:
	close(tcp_socket);
	return ret;
}
