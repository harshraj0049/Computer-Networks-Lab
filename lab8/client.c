#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9090
#define MAXLINE 1024

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char buffer[MAXLINE];
    char message[MAXLINE];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        return -1;
    }
    printf("Connected to server!\n");

    while (1) {
        printf("You: ");
        fgets(message, MAXLINE, stdin);
        message[strcspn(message, "\n")] = '\0';
        send(sock, message, strlen(message), 0);

        if (strncmp(message, "exit", 4) == 0) {
            printf("Connection closed by client.\n");
            break;
        }

        memset(buffer, 0, MAXLINE);
        int valread = read(sock, buffer, MAXLINE);
        if (valread <= 0) {
            printf("Server disconnected.\n");
            break;
        }
        buffer[valread] = '\0';
        printf("Server: %s\n", buffer);

        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Connection closed by server.\n");
            break;
        }
    }

    close(sock);
    return 0;
}
