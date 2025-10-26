
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server_sock;

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("Server socket creation failed");
        exit(1);
    } else {
        printf("Server socket created successfully.\n");
    }

    // Close the socket
    close(server_sock);
    return 0;
}
