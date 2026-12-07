#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/*
 * Verify fixed-width integer assumptions.
 */
_Static_assert(sizeof(uint8_t) == 1,
               "uint8_t must occupy 1 byte");

_Static_assert(sizeof(uint16_t) == 2,
               "uint16_t must occupy 2 bytes");

_Static_assert(sizeof(uint32_t) == 4,
               "uint32_t must occupy 4 bytes");

/*
 * Simulated hardware register definition.
 */
typedef struct
{
    uint32_t control;
    uint32_t status;
    uint32_t data;
} peripheral_registers_t;

/*
 * Verify the expected register layout.
 */
_Static_assert(sizeof(peripheral_registers_t) == 12,
               "Peripheral register structure must be 12 bytes");

/*
 * Verify the integer value range.
 */
_Static_assert(UINT32_MAX == UINT32_C(4294967295),
               "uint32_t must support the expected range");

int main(void)
{
    printf("STATIC ASSERT DEMONSTRATION\n");
    printf("===========================\n");

    printf("\nINTEGER TYPE SIZES\n");
    printf("uint8_t: %zu byte(s)\n", sizeof(uint8_t));
    printf("uint16_t: %zu byte(s)\n", sizeof(uint16_t));
    printf("uint32_t: %zu byte(s)\n", sizeof(uint32_t));

    printf("\nPERIPHERAL REGISTER STRUCTURE\n");
    printf("Structure size: %zu bytes\n",
           sizeof(peripheral_registers_t));

    printf("\nAll compile-time assertions passed.\n");

    return 0;
}
