#include "picohttpparser.h"
#include <errno.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/* stuct to hold the command line arguments */
struct cli_args {
  uint16_t port_num;
};

struct http_response {
  const char *method;
  size_t method_len;
  const char *path;
  size_t path_len;
  int minor_version;
  struct phr_header headers[100];
  size_t num_headers;
  char *body;
};

char *load_file(const char *filename) {
  FILE *file = fopen(filename, "rb");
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

  char *buffer = malloc(file_size + 1);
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

char *load_file_replace_value(const char *filename) {
  FILE *file = fopen(filename, "rb");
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

  char *buffer = malloc(file_size + 1);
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

void send_http_shell(int client_socket, const char *filename) {
  const char *response_headers =
      "HTTP/1.1 200 OK\r\n"
      "Content-Type: text/html; charset=utf-8\r\n"
      "Transfer-Encoding: chunked\r\n" // <--- CRITICAL
      "\r\n";
  char chunk_header[32];
  char *html_chunk = load_file(filename);
  write(client_socket, response_headers, strlen(response_headers));
  sprintf(chunk_header, "%X\r\n", (unsigned int)strlen(html_chunk));
  write(client_socket, chunk_header, strlen(chunk_header));
  write(client_socket, html_chunk, strlen(html_chunk));
  write(client_socket, "\r\n", 2);
  free(html_chunk);
}

void send_http_partial(int client_socket, const char *filename) {
  char chunk_header[32];
  char *html_chunk = load_file(filename);
  sprintf(chunk_header, "%X\r\n", (unsigned int)strlen(html_chunk));
  write(client_socket, chunk_header, strlen(chunk_header));
  write(client_socket, html_chunk, strlen(html_chunk));
  write(client_socket, "\r\n", 2);
  free(html_chunk);
}

int parse_response(struct http_response *res, char *response) {

  size_t response_len = strlen(response);

  res->method = NULL;
  res->method_len = 0;
  res->path = NULL;
  res->path_len = 0;
  res->minor_version = -1;
  res->num_headers = sizeof(res->headers) / sizeof(res->headers[0]);

  int pret = phr_parse_request(
      response, response_len, &res->method, &res->method_len, &res->path,
      &res->path_len, &res->minor_version, res->headers, &res->num_headers, 0);

  /* 	if (pret > 0) {
                  printf("Parse success: %d bytes\n", pret);
                  printf("Method: %.*s\n", (int)res.method_len, res.method);
                  printf("Path: %.*s\n", (int)res.path_len, res.path);
                  printf("HTTP Version: 1.%d\n", res.minor_version);
                  printf("Headers: (%zu):\n", res.num_headers);

                  for (size_t i = 0; i < res.num_headers; i++) {
                          printf(" %.*s: %.*s\n", (int)res.headers[i].name_len,
     res.headers[i].name, (int)res.headers[i].value_len, res.headers[i].value);
                  }
          } else {
                  printf("Bad: pret = %d\n", pret);
          } */
  return pret;
}

// need a function to find and replace a {variable_name}

/* called when a client connects */
int handle_client(int client_socket) {
  ssize_t n = 0;
  char buf[1024];
  /* check if its a get or post otherwise reject */

  memset(buf, 0, sizeof(buf));
  n = read(client_socket, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read()");
    return -1;
  }
  // printf("\n%s\n", buf);
  struct http_response res;
  int pret = parse_response(&res, buf);

  // if post then do one thing and if get then do another
  if (strncmp(res.method, "POST", 4) == 0) {
    printf("got a POST\n");

    printf("%s\n", buf + pret);
  } else if (strncmp(res.method, "GET", 3) == 0) {
    printf("got a GET\n");
    send_http_shell(client_socket, "index.html");
    sleep(3);
    send_http_partial(client_socket, "get-date.html");
    write(client_socket, "0\r\n\r\n", 5);
  } else {
    printf("got something else: %s\n", res.method);
  }

  return 0;
}

/* usage print out */
void usage() {
  printf("\nport defaults to 8765 or specify with\n\t./server -p PORT_NUM\n\n");
}

/* parse arguments ignore ones that are not known */
int parse_args(struct cli_args *args, int argc, char *argv[]) {
  /* need to validate the command line arguments and put them in the struct
   * return -1 on error */

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-p") == 0) {
      char *end;
      errno = 0;
      long port = strtol(argv[i + 1], &end, 10);
      if (errno != 0 || end == argv[i + 1] || *end != '\0' || port < 1 ||
          port > 65535) {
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
  (void)setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled,
                   sizeof(enabled));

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
