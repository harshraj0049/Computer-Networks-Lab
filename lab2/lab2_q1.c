#include<stdio.h>

int swap_2_numbers(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
    printf("a:%d b:%d",*a,*b);
}
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <num1> <num2>\n", argv[0]);
        return 1;
    }
    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);
    printf("Before swapping: num1 = %d, num2 = %d\n", num1, num2);
    swap_2_numbers(&num1, &num2);
    printf("After swapping: num1 = %d, num2 = %d\n", num1, num2);
    return 0;
}