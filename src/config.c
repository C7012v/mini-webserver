#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"

config_t g_config;

static void trim_newline(char *str)
{
size_t len = strlen(str);

if (len > 0 && str[len - 1] == '\n')
{
    str[len - 1] = '\0';
}

}

int load_config(const char *filename)
{
FILE *fp = fopen(filename, "r");

if (!fp)
{
    perror("fopen");
    return -1;
}

g_config.port = 8080;

strcpy(g_config.document_root,
       "htdocs");

strcpy(g_config.access_log,
       "logs/access.log");

strcpy(g_config.error_log,
       "logs/error.log");

g_config.worker_threads = 4;

char line[512];

while (fgets(line,
             sizeof(line),
             fp))
{
    trim_newline(line);

    if (strncmp(line,
                "port=",
                5) == 0)
    {
        g_config.port =
            atoi(line + 5);
    }
    else if (strncmp(line,
                     "document_root=",
                     14) == 0)
    {
        strcpy(g_config.document_root,
               line + 14);
    }
    else if (strncmp(line,
                     "access_log=",
                     11) == 0)
    {
        strcpy(g_config.access_log,
               line + 11);
    }
    else if (strncmp(line,
                     "error_log=",
                     10) == 0)
    {
        strcpy(g_config.error_log,
               line + 10);
    }
    else if (strncmp(line,
                     "worker_threads=",
                     15) == 0)
    {
        g_config.worker_threads =
            atoi(line + 15);
    }
}

fclose(fp);

return 0;

}
