#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#include "server.h"
#include "logger.h"

extern server_t g_server;

static void signal_handler(int sig)
{
printf("\nShutting down...\n");

log_error("Server shutdown");

server_stop();

logger_close();

exit(0);

}

void setup_signals(void)
{
signal(SIGINT,
signal_handler);

signal(SIGTERM,
       signal_handler);

}
