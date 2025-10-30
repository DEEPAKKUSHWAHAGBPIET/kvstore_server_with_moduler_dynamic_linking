#ifndef SERVER_NET_H
#define SERVER_NET_H

#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/uds-demo.sock"
#define BACKLOG 10
#define BUF_SIZE 1024

int setup_server_socket(void);
ssize_t read_line(int fd, char *buf, size_t maxlen);
int write_all(int fd, const void *buf, size_t len);

#endif
