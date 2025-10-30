#include "server_net.h"
#include <string.h>
#include <stdio.h>
#include<unistd.h>
#include <dlfcn.h>

void handle_client(int client_fd, void *lib_handle)
{
    void (*set_value)(const char *, const char *);
    const char *(*get_value)(const char *);

    *(void **)(&set_value) = dlsym(lib_handle, "set_value");
    *(void **)(&get_value) = dlsym(lib_handle, "get_value");

    char buf[BUF_SIZE];
    while (read_line(client_fd, buf, sizeof(buf)) > 0) {
        char cmd[16], key[256], value[256];
        cmd[0] = key[0] = value[0] = 0;

        if (sscanf(buf, "%15s %255s %255s", cmd, key, value) >= 2) {
            if (strcmp(cmd, "SET") == 0) {
                set_value(key, value);
                write_all(client_fd, "OK\n", 3);
            } else if (strcmp(cmd, "GET") == 0) {
                const char *val = get_value(key);
                if (val)
                    write_all(client_fd, val, strlen(val)), write_all(client_fd, "\n", 1);
                else
                    write_all(client_fd, "NOT_FOUND\n", 10);
            } else {
                write_all(client_fd, "ERROR: Unknown command\n", 23);
            }
        } else {
            write_all(client_fd, "ERROR: Invalid format\n", 23);
        }
    }
    close(client_fd);
}
