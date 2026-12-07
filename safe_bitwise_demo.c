#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BIT_0 ((uint8_t)0x01U)
#define BIT_1 ((uint8_t)0x02U)
#define BIT_2 ((uint8_t)0x04U)
#define BIT_3 ((uint8_t)0x08U)

int main(void)
{
    uint8_t register_value = 0x00U;

    printf("SAFE BITWISE OPERATIONS\n");
    printf("=======================\n");

    printf("Initial register: 0x%02X\n",
           (unsigned int)register_value);

    /*
     * Operation 1: Set bit 0.
     */
    register_value |= BIT_0;

    printf("\nAfter setting bit 0: 0x%02X\n",
           (unsigned int)register_value);

    /*
     * Operation 2: Set bit 2.
     */
    register_value |= BIT_2;

    printf("After setting bit 2: 0x%02X\n",
           (unsigned int)register_value);

    /*
     * Operation 3: Clear bit 0.
     */
    register_value &= (uint8_t)~BIT_0;

    printf("After clearing bit 0: 0x%02X\n",
           (unsigned int)register_value);

    /*
     * Operation 4: Toggle bit 1.
     */
    register_value ^= BIT_1;

    printf("After toggling bit 1: 0x%02X\n",
           (unsigned int)register_value);

    /*
     * Operation 5: Check whether bit 2 is set.
     */
    bool bit_2_is_set = (register_value & BIT_2) != 0U;

    printf("\nBIT CHECK\n");
    printf("Bit 2 is %s\n", bit_2_is_set ? "SET" : "CLEAR");

    return 0;
}
