#include <sys/select.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#define STDIN 0 //keyboard input

int main(){
    char ch;
    fd_set readfd;
    FD_ZERO(&readfd);
    FD_SET(STDIN, &readfd);
    struct timeval tv;
    tv.tv_sec = 4;
    tv.tv_usec = 500000;
    int ret = select(STDIN + 1, &readfd, NULL, NULL, &tv);
    if(ret == -1)
    perror("select errpr");
    else if (ret == 0) {
    printf("Timeout: No input received\n");
    }
     else if(FD_ISSET(STDIN, &readfd)){
        scanf("%c", &ch);
        printf("The key is %c", ch);
    }
}