
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>           
#include <arpa/inet.h>          
#include <sys/socket.h>
#include <netinet/in.h>

#define CLIENT_PORT 9090
#define CLIENT_IP "127.0.0.1"
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"


int main() {
    int client_sock;
    struct sockaddr_in client_addr;
    struct sockaddr_in server_addr;
    const char *message = "Hello from client via sendto()";

    client_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_sock < 0) {
        perror("Client socket creation failed");
        exit(1);
    }
    printf("Client socket created successfully.\n");

    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(CLIENT_PORT);
    client_addr.sin_addr.s_addr = inet_addr(CLIENT_IP);

    if (bind(client_sock, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
        perror("Client bind failed");
        close(client_sock);
        exit(EXIT_FAILURE);
    }
    printf("Client socket bind successful on %s:%d\n", CLIENT_IP, CLIENT_PORT);

    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(SERVER_PORT);
    server_addr.sin_addr.s_addr=inet_addr(SERVER_IP);

    int bytes_sent = sendto(client_sock, message, strlen(message), 0,(struct sockaddr*)&server_addr, sizeof(server_addr));
    if (bytes_sent < 0) {
        perror("sendto failed");
        close(client_sock);
        exit(EXIT_FAILURE);
    }

    printf("Message sent to server: %s\n", message);

    close(client_sock);
    printf("Client socket closed.\n");

    return 0;
}
