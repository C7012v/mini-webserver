#include <stdio.h>
#include <stdlib.h>

#include "server.h"
#include "config.h"
#include "logger.h"
#include "signals.h"


int main(void)
{
printf("=================================\n");
printf(" Mini Web Server Community\n");
printf("=================================\n");



if (load_config(CONFIG_FILE) != 0)
{
    fprintf(stderr,
            "Nie mozna zaladowac konfiguracji\n");
    return 1;
}

logger_init();

setup_signals();

if (server_init(g_config.port) != 0)
{
    fprintf(stderr,
            "Nie mozna uruchomic serwera\n");
    return 1;
}

server_start();

return 0;

}
