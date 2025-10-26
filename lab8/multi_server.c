#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9090
#define SIZE 1024

int main() {
    int server_fd, connfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen;
    char buffer[SIZE];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address and port
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);

        // Accept client connection
        connfd = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);
        if (connfd < 0) {
            perror("accept failed");
            continue;
        }

        printf("Client connected!\n");

        // Fork a process to handle this client
        if (fork() == 0) {
            close(server_fd);  // Child doesn't need listening socket

            while (1) {
                memset(buffer, 0, SIZE);
                int n = recv(connfd, buffer, SIZE, 0);
                if (n <= 0) {
                    printf("Client disconnected.\n");
                    break;
                }

                buffer[strcspn(buffer, "\n")] = 0;
                printf("Client: %s\n", buffer);

                // Handle logout message
                if (strcasecmp(buffer, "logout") == 0) {
                    printf("Client requested logout.\n");
                    break;
                }

                // Send server response
                printf("Server: ");
                memset(buffer, 0, SIZE);
                fgets(buffer, SIZE, stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                send(connfd, buffer, strlen(buffer), 0);

                if (strcasecmp(buffer, "logout") == 0) {
                    printf("Server ended chat with this client.\n");
                    break;
                }
            }

            close(connfd);
            exit(0); // End child process
        } else {
            close(connfd); // Parent closes client socket and waits for next client
        }
    }

    close(server_fd);
    return 0;
}
