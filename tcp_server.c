#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 256

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int port;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    port = atoi(argv[1]);

    /* Create socket */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Setup server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    /* Bind */
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    /* Listen */
if (listen(server_fd, 5) < 0) {
  perror("listen");
  close(server_fd);
  exit(EXIT_FAILURE);
 }

printf("Server listening on port %d...\n", port);

/* Accept client */
client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
if (client_fd < 0) {
  perror("accept");
  close(server_fd);
  exit(EXIT_FAILURE);
 }

printf("Client connected.\n");

/* Receive data */
memset(buffer, 0, BUFFER_SIZE);
int bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
if (bytes_received < 0) {
  perror("recv");
  close(client_fd);
  close(server_fd);
  exit(EXIT_FAILURE);
 }

printf("Received from client: %s\n", buffer);

/* Send response */
const char *response = "Message received successfully.";
 printf ("sending back '%s'\n", response);
send(client_fd, response, strlen(response), 0);

close(client_fd);
close(server_fd);
return 0;
}

