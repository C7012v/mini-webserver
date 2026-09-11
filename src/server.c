#include <pthread.h>
#include <stdlib.h>

#include "worker.h"

#include <stdio.h>

#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>
#include <sys/socket.h>

#include "server.h"
#include "http.h"

server_t g_server;

int server_init(int port)
{
    struct sockaddr_in addr;

    g_server.server_fd = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    if (g_server.server_fd < 0)
    {
        perror("socket");
        return -1;
    }

    int opt = 1;

    if (setsockopt(
            g_server.server_fd,
            SOL_SOCKET,
            SO_REUSEADDR,
            &opt,
            sizeof(opt)) < 0)
    {
        perror("setsockopt");
        close(g_server.server_fd);
        g_server.server_fd = -1;
        return -1;
    }

    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons((uint16_t)port);

    if (bind(
            g_server.server_fd,
            (struct sockaddr *)&addr,
            sizeof(addr)) < 0)
    {
        perror("bind");
        close(g_server.server_fd);
        g_server.server_fd = -1;
        return -1;
    }

    if (listen(
            g_server.server_fd,
            MAX_CONNECTIONS) < 0)
    {
        perror("listen");
        close(g_server.server_fd);
        g_server.server_fd = -1;
        return -1;
    }

    g_server.port = port;
    g_server.running = 1;

    return 0;
}

void server_start(void)
{
    struct sockaddr_in client_addr;
    socklen_t client_len;

    printf("Server listening on port %d\n", g_server.port);

    while (g_server.running)
    {
        client_len = sizeof(client_addr);

        int client_fd = accept(
            g_server.server_fd,
            (struct sockaddr *)&client_addr,
            &client_len
        );

        if (client_fd < 0)
        {
            if (!g_server.running)
            {
                break;
            }

            perror("accept");
            continue;
        }

        pthread_t thread;

int *client_ptr =
malloc(sizeof(int));

*client_ptr = client_fd;

if (pthread_create(&thread,
NULL,
worker_thread,
client_ptr) == 0)
{
pthread_detach(thread);
}
else
{
free(client_ptr);
close(client_fd);
}

    }

}
void server_stop(void)
{
    g_server.running = 0;

    if (g_server.server_fd >= 0)
    {
        close(g_server.server_fd);
        g_server.server_fd = -1;
    }
}
