#include<stdio.h>
int main(){
    unsigned int num;
    unsigned char b1;
    unsigned char b2;
    int attempts=0;
    while(1){
        printf("enter an integer :");
        scanf("%u",&num);
        attempts++;

        b1 = num & 0xFF;
        b2 = (num >> 24) & 0xFF;

        if(b1==b2){
            printf("First and last byte are the same (0x%X). Try again.\n", b1);
        }
        else {
            printf("Succeeded with %d attempt%s.\n", attempts, attempts > 1 ? "s" : "");
            break;
        }
    }
    return 0;    
}