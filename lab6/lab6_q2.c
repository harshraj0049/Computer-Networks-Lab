#include <stdio.h>
#include <sys/select.h>
#include<sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define STDIN 0

int main() {
    int n;
    printf("Enter number of clients: ");
    scanf("%d", &n);
    getchar(); // clear newline from input buffer

    char ch;
    fd_set readfd;
    struct timeval tv;

    for (int i = 1; i <= n; i++) {
        FD_ZERO(&readfd);
        FD_SET(STDIN, &readfd);

        tv.tv_sec = 5;       // wait 5 seconds for each client
        tv.tv_usec = 0;

        printf("\nWaiting for input from Client %d (timeout 5s):\n", i);

        int ret = select(STDIN + 1, &readfd, NULL, NULL, &tv);

        if (ret == -1) {
            perror("Select Error");
        } else if (ret == 0) {
            printf("Client %d: Timeout! No input received.\n", i);
        } else {
            if (FD_ISSET(STDIN, &readfd)) {
                scanf("%c", &ch);
                getchar(); // consume newline
                printf("Client %d entered: %c\n", i, ch);
            }
        }
    }

    return 0;
}