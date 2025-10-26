#include<stdio.h>
int main(){
    unsigned int num;
    printf("enter an integer :");
    scanf("%u",&num);
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    
    b1 = num & 0xFF;//lsb
    b2 = ( num >> 8) & 0xFF;
    b3 =( num >> 16) & 0xFF;
    b4 = (num >> 24) & 0xFF;//msb

    printf("first byte of the unsigned integer is:%u \n",b1);
    printf("second byte of the unsigned integer is:%u \n",b2);
    printf("third byte of the unsigned integer is:%u \n",b3);
    printf("last byte of the unsigned integer is :%u \n",b4);
}