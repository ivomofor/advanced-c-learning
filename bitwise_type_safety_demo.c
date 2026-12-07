#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t status = 0x80;

    printf("BITWISE INTEGER PROMOTION\n");
    printf("=========================\n");

    printf("Original status: 0x%02X\n", (unsigned int)status);

    /*
     * uint8_t is promoted to int before shifting.
     */
    int promoted_result = status << 1;

    printf("Promoted result: %d\n", promoted_result);

    /*
     * Conversion back to uint8_t.
     */
    uint8_t truncated_result = (uint8_t)promoted_result;

    printf("8-bit result: 0x%02X\n", (unsigned int)truncated_result);

    return 0;
}
