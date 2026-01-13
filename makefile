CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGETS = tcp_server tcp_client

all: $(TARGETS)

tcp_server: tcp_server.c
	$(CC) $(CFLAGS) tcp_server.c -o tcp_server

tcp_client: tcp_client.c
	$(CC) $(CFLAGS) tcp_client.c -o tcp_client

clean:
	rm -f $(TARGETS)

.PHONY: all clean
