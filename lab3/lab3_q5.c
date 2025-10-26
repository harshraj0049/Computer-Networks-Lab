#include<stdio.h>
int main(){
    unsigned int num;
    printf("enter an integer:");
    scanf("%u",&num);
    unsigned char b1,b2,b3,b4;
    unsigned char *ptr=(unsigned char*)&num;
    b1 = num & 0xFF;//lsb
    b2 = ( num >> 8) & 0xFF;
    b3 =( num >> 16) & 0xFF;
    b4 = (num >> 24) & 0xFF;//msb

    printf("first byte is %u at memory location %p \n",b1,ptr);
    printf("second byte is %u at memory location %p \n",b2,ptr+1);
    printf("third byte is %u at memory location %p \n",b3,ptr+2);
    printf("last byte is %u at memory location %p \n",b4,ptr+3);

    if(*ptr == (num & 0xFF)){
        printf("the architecture is little endian");
    }
    else{
        printf("the architecture is big endian");
    }
return 0;
}