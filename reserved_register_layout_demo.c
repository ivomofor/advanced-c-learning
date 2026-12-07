#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/*
 * Simulated hardware peripheral register block.
 */
typedef struct
{
    volatile uint32_t control;             /* 0x00 */
    volatile uint32_t status;              /* 0x04 */
    uint32_t reserved;                     /* 0x08 */
    volatile uint32_t data;                /* 0x0C */
    volatile uint32_t interrupt_enable;   /* 0x10 */
} peripheral_registers_t;

/*
 * Verify the expected register offsets.
 */
_Static_assert(offsetof(peripheral_registers_t, control) == 0x00,
               "Incorrect CONTROL offset");

_Static_assert(offsetof(peripheral_registers_t, status) == 0x04,
               "Incorrect STATUS offset");

_Static_assert(offsetof(peripheral_registers_t, reserved) == 0x08,
               "Incorrect RESERVED offset");

_Static_assert(offsetof(peripheral_registers_t, data) == 0x0C,
               "Incorrect DATA offset");

_Static_assert(offsetof(peripheral_registers_t, interrupt_enable) == 0x10,
               "Incorrect INTERRUPT_ENABLE offset");

/*
 * Verify the complete register block size.
 */
_Static_assert(sizeof(peripheral_registers_t) == 20,
               "Incorrect peripheral register block size");

int main(void)
{
    printf("RESERVED REGISTER LAYOUT DEMONSTRATION\n");
    printf("=======================================\n");

    printf("\nREGISTER OFFSETS\n");

    printf("CONTROL: %zu\n",
           offsetof(peripheral_registers_t, control));

    printf("STATUS: %zu\n",
           offsetof(peripheral_registers_t, status));

    printf("RESERVED: %zu\n",
           offsetof(peripheral_registers_t, reserved));

    printf("DATA: %zu\n",
           offsetof(peripheral_registers_t, data));

    printf("INTERRUPT_ENABLE: %zu\n",
           offsetof(peripheral_registers_t, interrupt_enable));

    printf("\nSTRUCTURE INFORMATION\n");

    printf("Structure size: %zu bytes\n",
           sizeof(peripheral_registers_t));

    printf("Structure alignment: %zu bytes\n",
           _Alignof(peripheral_registers_t));

    printf("\nAll reserved register layout assertions passed.\n");

    return 0;
}
