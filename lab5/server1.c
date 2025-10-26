#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP Server is running...\n");

    while (1) {
        int n;
        // Receive size of array
        recvfrom(sockfd, &n, sizeof(n), 0, (struct sockaddr*)&client_addr, &addr_len);

        int nums[n];
        // Receive array
        recvfrom(sockfd, nums, sizeof(nums), 0, (struct sockaddr*)&client_addr, &addr_len);

        printf("Received array of size %d:\n", n);
        for(int i=0; i<n; i++) {
            printf("%d ", nums[i]);
        }
        printf("\n");

        // Sort array-bubble sort
        for (int i = 0; i < n - 1; i++) {
        bool changed = false;
            for (int j = 0; j < n - 1 - i; j++) {
                if (nums[j] > nums[j + 1]) {
                    int temp = nums[j];
                    nums[j] = nums[j + 1];
                    nums[j + 1] = temp;
                    changed = true;
                }
            }
            if (!changed) break;
        }


        // Send sorted array back
        sendto(sockfd, nums, sizeof(nums), 0, (struct sockaddr*)&client_addr, addr_len);

        printf("Sorted array sent back!\n");
    }

    close(sockfd);
    return 0;
}
