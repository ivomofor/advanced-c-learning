#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/*
 * Simulated peripheral register block.
 */
typedef struct
{
    volatile uint32_t control;             /* 0x00 */
    volatile uint32_t status;              /* 0x04 */

    uint32_t reserved[3];                  /* 0x08 - 0x13 */

    volatile uint32_t data;                /* 0x14 */
    volatile uint32_t interrupt_enable;   /* 0x18 */

} peripheral_registers_t;

/*
 * Verify individual register offsets.
 */
_Static_assert(offsetof(peripheral_registers_t, control) == 0x00,
               "Incorrect CONTROL offset");

_Static_assert(offsetof(peripheral_registers_t, status) == 0x04,
               "Incorrect STATUS offset");

_Static_assert(offsetof(peripheral_registers_t, reserved) == 0x08,
               "Incorrect RESERVED offset");

_Static_assert(offsetof(peripheral_registers_t, data) == 0x14,
               "Incorrect DATA offset");

_Static_assert(offsetof(peripheral_registers_t, interrupt_enable) == 0x18,
               "Incorrect INTERRUPT_ENABLE offset");

/*
 * Verify the reserved array size.
 */
_Static_assert(sizeof(((peripheral_registers_t *)0)->reserved) == 12,
               "Reserved region must occupy 12 bytes");

/*
 * Verify the complete structure size.
 */
_Static_assert(sizeof(peripheral_registers_t) == 28,
               "Incorrect peripheral register block size");

int main(void)
{
    printf("ARRAY-BASED RESERVED REGISTER DEMONSTRATION\n");
    printf("============================================\n");

    printf("\nREGISTER OFFSETS\n");

    printf("CONTROL: %zu\n",
           offsetof(peripheral_registers_t, control));

    printf("STATUS: %zu\n",
           offsetof(peripheral_registers_t, status));

    printf("RESERVED ARRAY: %zu\n",
           offsetof(peripheral_registers_t, reserved));

    printf("DATA: %zu\n",
           offsetof(peripheral_registers_t, data));

    printf("INTERRUPT_ENABLE: %zu\n",
           offsetof(peripheral_registers_t, interrupt_enable));

    printf("\nRESERVED ARRAY INFORMATION\n");

    printf("Array size: %zu bytes\n",
           sizeof(((peripheral_registers_t *)0)->reserved));

    printf("Array elements: %zu\n",
           sizeof(((peripheral_registers_t *)0)->reserved) /
           sizeof(uint32_t));

    printf("\nSTRUCTURE INFORMATION\n");

    printf("Structure size: %zu bytes\n",
           sizeof(peripheral_registers_t));

    printf("Structure alignment: %zu bytes\n",
           _Alignof(peripheral_registers_t));

    printf("\nAll register layout assertions passed.\n");

    return 0;
}
