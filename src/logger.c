#include <stdio.h>
#include <time.h>

#include "config.h"
#include "logger.h"

static FILE *access_fp = NULL;
static FILE *error_fp  = NULL;

static void timestamp(char *buf,
size_t size)
{
time_t now = time(NULL);

struct tm *tm_info =
    localtime(&now);

strftime(buf,
         size,
         "%Y-%m-%d %H:%M:%S",
         tm_info);

}

void logger_init(void)
{
access_fp =
fopen(g_config.access_log,
"a");

error_fp =
    fopen(g_config.error_log,
          "a");

}

void log_access(const char *client_ip,
const char *method,
const char *path)
{
if (!access_fp)
return;

char ts[64];

timestamp(ts,
          sizeof(ts));

fprintf(access_fp,
        "[%s] %s \"%s %s\"\n",
        ts,
        client_ip,
        method,
        path);

fflush(access_fp);

}

void log_error(const char *message)
{
if (!error_fp)
return;

char ts[64];

timestamp(ts,
          sizeof(ts));

fprintf(error_fp,
        "[%s] %s\n",
        ts,
        message);

fflush(error_fp);

}

void logger_close(void)
{
if (access_fp)
fclose(access_fp);

if (error_fp)
    fclose(error_fp);

}
