#include<stdio.h>
int main(){
    unsigned int num;
    printf("enter an integer :");
    scanf("%u",&num);
    unsigned char firstByte;
    unsigned char lastByte;
    firstByte = num & 0xFF;
    lastByte = (num >> 24) & 0xFF;

    printf("first byte of the unsigned integer is:%u \n",firstByte);
    printf("last byte of the unsigned integer is :%u \n",lastByte);
}