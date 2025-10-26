#include<stdio.h>
int main(){
    signed int num;
    printf("enter an integer:");
    scanf("%d",&num);
    unsigned char b1,b2,b3,b4;
    unsigned char *ptr=(unsigned char*)&num;
    b1 = num & 0xFF;//lsb
    b2 = ( num >> 8) & 0xFF;
    b3 =( num >> 16) & 0xFF;
    b4 = (num >> 24) & 0xFF;//msb

    printf("value of first byte is %d at memory location %p \n",b1,ptr);
    printf("value of second byte is %d at memory location %p \n",b2,ptr+1);
    printf("value of third byte is %d at memory location %p \n",b3,ptr+2);
    printf("value of last byte is %d at memory location %p \n",b4,ptr+3);
    return 0;
}