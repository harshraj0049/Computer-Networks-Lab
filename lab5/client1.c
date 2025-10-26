#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    int n;
    printf("Enter the number of elements in array: ");
    scanf("%d", &n);
    int nums[n];
    printf("Enter the numbers in array:\n");
    for(int i=0; i<n; i++){
        printf(" number %d : ", i+1);
        scanf("%d", &nums[i]);
    }

    sendto(sockfd, &n, sizeof(n), 0, (struct sockaddr*)&server_addr, addr_len);

    
    sendto(sockfd, nums, sizeof(nums), 0, (struct sockaddr*)&server_addr, addr_len);

    
    int sorted[n];
    recvfrom(sockfd, sorted, sizeof(sorted), 0, (struct sockaddr*)&server_addr, &addr_len);

    printf("Sorted array from server: ");
    for(int i=0; i<n; i++){
        printf("%d ", sorted[i]);
    }
    printf("\n");

    close(sockfd);
    return 0;
}
