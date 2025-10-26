
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int client_sock;

    // Create socket
    client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock == -1) {
        perror("Client socket creation failed");
        exit(1);
    } else {
        printf("Client socket created successfully.\n");
    }

    // Close the socket
    close(client_sock);
    return 0;
}
