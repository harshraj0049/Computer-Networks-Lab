#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);
    int nums[2], sum;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY; // localhost

    // Input two numbers
    printf("Enter first number: ");
    scanf("%d", &nums[0]);
    printf("Enter second number: ");
    scanf("%d", &nums[1]);

    // Send numbers to server
    sendto(sockfd, nums, sizeof(nums), 0, (struct sockaddr*)&server_addr, addr_len);

    // Receive sum from server
    recvfrom(sockfd, &sum, sizeof(sum), 0, (struct sockaddr*)&server_addr, &addr_len);
    printf("Sum from server: %d\n", sum);

    close(sockfd);
    return 0;
}

