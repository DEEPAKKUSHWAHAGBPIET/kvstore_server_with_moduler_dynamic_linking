#ifndef CLIENT_NET_H
#define CLIENT_NET_H
#include<stddef.h>
#include<sys/types.h>
#define SOCKET_PATH "/tmp/uds-demo.sock"
#define BUF_SIZE 1024

int connect_to_server(void);
ssize_t read_all(int fd, char *buf, size_t cap);

#endif
