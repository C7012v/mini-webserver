#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#include "config.h"
#include "mime.h"
#include "http.h"
#include "logger.h"

#define BUFFER_SIZE 8192

static void send_404(int client_fd)
{
const char *response =
"HTTP/1.1 404 Not Found\r\n"
"Content-Type: text/html\r\n\r\n"
"<html><body><h1>404 Not Found</h1></body></html>";

send(client_fd,
     response,
     strlen(response),
     0);

}

static void send_file(int client_fd,
const char *filepath)
{
FILE *fp = fopen(filepath, "rb");

if (!fp)
{
    send_404(client_fd);
    return;
}

fseek(fp, 0, SEEK_END);

long filesize = ftell(fp);

rewind(fp);

char *data =
    malloc(filesize);

fread(data,
      1,
      filesize,
      fp);

fclose(fp);

const char *mime =
    get_mime_type(filepath);

char header[1024];

sprintf(header,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n"
        "\r\n",
        mime,
        filesize);

send(client_fd,
     header,
     strlen(header),
     0);

send(client_fd,
     data,
     filesize,
     0);

free(data);

}

void handle_client(int client_fd)
{
char buffer[BUFFER_SIZE];

memset(buffer,
       0,
       sizeof(buffer));

recv(client_fd,
     buffer,
     sizeof(buffer)-1,
     0);

char method[32];
char path[512];



sscanf(buffer,
       "%31s %511s",
       method,
       path);
log_access("client",
           method,
           path);

if (strcmp(path, "/") == 0)
{
    strcpy(path,
           "/index.html");
}

char filepath[1024];

snprintf(filepath,
         sizeof(filepath),
         "%s%s",
         g_config.document_root,
         path);

send_file(client_fd,
          filepath);

close(client_fd);

}
