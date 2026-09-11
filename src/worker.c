#include <stdlib.h>
#include <unistd.h>

#include "http.h"
#include "worker.h"

void *worker_thread(void *arg)
{
 int client_fd = *((int *)arg);


free(arg);

handle_client(client_fd);

close(client_fd);

return NULL;


}
