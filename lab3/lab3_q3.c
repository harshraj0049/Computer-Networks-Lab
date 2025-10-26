#include<stdio.h>
int main(){
    unsigned int num=1;
    //pointer points to the first byte of the num
    char *ptr =(char*)&num;

    if(*ptr == 1)
        printf("This machine is little endian .\n");//first byte in memory -lsb
    else
        printf("this machine is big endian. \n");//first byte in memory -msb

return 0;
}