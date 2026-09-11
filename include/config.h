#ifndef CONFIG_H
#define CONFIG_H

#define CONFIG_FILE "conf/server.conf"

typedef struct
{
int port;
char document_root[256];
char access_log[256];
char error_log[256];
int worker_threads;
} config_t;

extern config_t g_config;

int load_config(const char *filename);

#endif
