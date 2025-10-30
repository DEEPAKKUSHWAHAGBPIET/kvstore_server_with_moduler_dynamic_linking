#include "client_net.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>


int main(void)
{
    int fd = connect_to_server();

    while (1) {
        char buffer[256];
        printf("> ");
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "exit", 4) == 0)
            break;
        write(fd, buffer, strlen(buffer));

        char reply[BUF_SIZE];
        ssize_t n = read_all(fd, reply, BUF_SIZE);
        if (n > 0)
            fprintf(stderr, "[client] %s", reply);
    }
    close(fd);
    return 0;
}
