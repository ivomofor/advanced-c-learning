#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/*
 * Simulated peripheral register block.
 */
typedef struct
{
    uint32_t control;
    uint32_t status;
    uint32_t data;
    uint32_t interrupt_enable;
} peripheral_registers_t;

/*
 * Verify the complete structure size.
 */
_Static_assert(sizeof(peripheral_registers_t) == 16,
               "Incorrect peripheral register structure size");

/*
 * Verify individual register offsets.
 */
_Static_assert(offsetof(peripheral_registers_t, control) == 0,
               "Incorrect CONTROL register offset");

_Static_assert(offsetof(peripheral_registers_t, status) == 4,
               "Incorrect STATUS register offset");

_Static_assert(offsetof(peripheral_registers_t, data) == 8,
               "Incorrect DATA register offset");

_Static_assert(offsetof(peripheral_registers_t, interrupt_enable) == 12,
               "Incorrect INTERRUPT_ENABLE register offset");

int main(void)
{
    printf("PERIPHERAL REGISTER LAYOUT VERIFICATION\n");
    printf("========================================\n");

    printf("\nSTRUCTURE INFORMATION\n");

    printf("Structure size: %zu bytes\n",
           sizeof(peripheral_registers_t));

    printf("Structure alignment: %zu bytes\n",
           _Alignof(peripheral_registers_t));

    printf("\nREGISTER OFFSETS\n");

    printf("CONTROL: %zu\n",
           offsetof(peripheral_registers_t, control));

    printf("STATUS: %zu\n",
           offsetof(peripheral_registers_t, status));

    printf("DATA: %zu\n",
           offsetof(peripheral_registers_t, data));

    printf("INTERRUPT_ENABLE: %zu\n",
           offsetof(peripheral_registers_t, interrupt_enable));

    printf("\nAll structure layout assertions passed.\n");

    return 0;
}
