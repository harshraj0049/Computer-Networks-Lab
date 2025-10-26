#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int nums[2], sum;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("server listening\n");

    // Receive two numbers from client
    recvfrom(sockfd, nums, sizeof(nums), 0, (struct sockaddr*)&client_addr, &addr_len);
    printf("Received numbers: %d and %d\n", nums[0], nums[1]);

    // Compute sum
    sum = nums[0] + nums[1];

    // Send sum back to client
    sendto(sockfd, &sum, sizeof(sum), 0, (struct sockaddr*)&client_addr, addr_len);
    printf("Sent sum: %d\n", sum);

    close(sockfd);
    return 0;
}

