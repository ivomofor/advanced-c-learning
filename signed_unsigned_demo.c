#include <stdio.h>
#include <limits.h>

int main(void)
{
    int temperature = -10;

    unsigned int unsigned_temperature = temperature;

    printf("SIGNED AND UNSIGNED CONVERSIONS\n");
    printf("================================\n");

    printf("Original signed value: %d\n", temperature);

    printf("Converted unsigned value: %u\n",
           unsigned_temperature);

    printf("\nINTEGER TYPE INFORMATION\n");

    printf("sizeof(int): %zu bytes\n", sizeof(int));

    printf("UINT_MAX: %u\n", UINT_MAX);

    printf("\nUNSIGNED CONVERSION\n");

    printf("-10 converted to unsigned int: %u\n",
           unsigned_temperature);

    return 0;
}
