#include "server_net.h"
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <dlfcn.h>
#include <unistd.h>

extern void handle_client(int, void*);

static int listen_fd = -1;

static void cleanup(void) {
    if (listen_fd != -1) close(listen_fd);
    unlink(SOCKET_PATH);
}

static void on_signal(int sig) {
    (void)sig;
    exit(0);
}

int main(void)
{
    atexit(cleanup);
    signal(SIGINT, on_signal);
    signal(SIGTERM, on_signal);

    void *lib_handle = dlopen("../libkvstore.so", RTLD_LAZY);
    if (!lib_handle) {
        fprintf(stderr, "Error loading libkvstore.so: %s\n", dlerror());
        exit(1);
    }

    listen_fd = setup_server_socket();

    for (;;) {
        int client_fd = accept(listen_fd, NULL, NULL);
        if (client_fd < 0) continue;
        handle_client(client_fd, lib_handle);
    }

    dlclose(lib_handle);
    return 0;
}
