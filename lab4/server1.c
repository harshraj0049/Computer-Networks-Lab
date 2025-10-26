
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>          
#include <arpa/inet.h>           
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
    int server_sock;
    struct sockaddr_in server_addr,client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t client_len = sizeof(client_addr);

    server_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (server_sock < 0) {
        perror("Server socket creation failed");
        exit(1);
    }
    printf("Server socket created successfully.\n");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Server bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
    printf("Server socket bind successful on %s:%d\n", SERVER_IP, SERVER_PORT);

    int bytes_received = recvfrom(server_sock, buffer, BUFFER_SIZE, 0,(struct sockaddr*)&client_addr, &client_len);

    if (bytes_received < 0) {
        perror("recvfrom failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }

    buffer[bytes_received] = '\0'; // Null terminate
    printf("Received message from client: %s\n", buffer);

    close(server_sock);
    printf("Server socket closed.\n");

    return 0;
}
