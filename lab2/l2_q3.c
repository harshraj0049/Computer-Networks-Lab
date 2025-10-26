#include <stdio.h>

int main() {
    unsigned int num;
    printf("Enter a number: ");
    scanf("%u", &num);
    unsigned char byte1, byte2, byte3, byte4;

    byte1 = (num & 0x000000FF);//lsb
    byte2 = (num & 0x0000FF00) >> 8;
    byte3 = (num & 0x00FF0000) >> 16;
    byte4 = (num & 0xFF000000) >> 24;//msb
    printf("\nExtracted Bytes (Decimal Values):\n");
    printf("Byte 1 (LSB): %u\n", byte1);
    printf("Byte 2:       %u\n", byte2);
    printf("Byte 3:       %u\n", byte3);
    printf("Byte 4 (MSB): %u\n", byte4);

    return 0;
}
