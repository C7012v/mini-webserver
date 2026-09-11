#ifndef SERVER_H
#define SERVER_H

#include <netinet/in.h>

#define DEFAULT_PORT 8080
#define MAX_CONNECTIONS 100
#define BUFFER_SIZE 8192

typedef struct
{
int server_fd;
int port;
int running;
} server_t;

extern server_t g_server;

int server_init(int port);
void server_start(void);
void server_stop(void);

#endif

