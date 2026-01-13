#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_MSG_LEN 200
#define BUFFER_SIZE 256

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char server_ip[64];
    int port;
    char message[MAX_MSG_LEN + 1];
    char buffer[BUFFER_SIZE];

    /* Get server IP */
    printf("Enter server IP address: ");
    scanf("%63s", server_ip);

    /* Get server port */
    printf("Enter server port number: ");
    scanf("%d", &port);

    /* Clear leftover newline */
    getchar();

    /* Create socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Setup server address */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Attempt to connect */
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server.\n");

    /* Get message */
    printf("Enter a string to send (max 200 characters): ");
    fgets(message, sizeof(message), stdin);

    /* Remove newline */
    message[strcspn(message, "\n")] = '\0';

    /* Length check */
    if (strlen(message) > MAX_MSG_LEN) {
        fprintf(stderr, "Error: message exceeds 200 characters.\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Send message */
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    /* Receive response */
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0) {
        perror("recv");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Server response: %s\n", buffer);

    close(sockfd);
    return 0;
}
