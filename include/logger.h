#ifndef LOGGER_H
#define LOGGER_H

void logger_init(void);

void log_access(const char *client_ip,
const char *method,
const char *path);

void log_error(const char *message);

void logger_close(void);

#endif
