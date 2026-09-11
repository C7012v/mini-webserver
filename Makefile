CC = gcc
CFLAGS = -Wall -O2 -Iinclude

LDFLAGS=-pthread

SRC = src/main.c \
      src/server.c \
      src/config.c \
      src/http.c \
      src/mime.c \
      src/logger.c \
      src/signals.c \
      src/worker.c

TARGET = miniweb

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -pthread

clean:
	rm -f $(TARGET)
