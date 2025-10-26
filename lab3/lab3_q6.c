#include <stdio.h>

// Function to convert Little Endian to Big Endian
unsigned int convertEndian(unsigned int num) {
    unsigned int b1 = (num & 0x000000FF) << 24;
    unsigned int b2 = (num & 0x0000FF00) << 8;
    unsigned int b3 = (num & 0x00FF0000) >> 8;
    unsigned int b4 = (num & 0xFF000000) >> 24;

    return (b1 | b2 | b3 | b4);
}

int main() {
    unsigned int num;

    printf("Enter a 32-bit unsigned integer: ");
    scanf("%u", &num);

    printf("\nOriginal Number (Little Endian assumption): 0x%X\n", num);

    unsigned int converted = convertEndian(num);
    printf("Converted Number (Big Endian format):      0x%X\n", converted);

    return 0;
}
