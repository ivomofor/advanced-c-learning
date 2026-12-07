#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

/*
 * Illustrative peripheral register layout.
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
 * Illustrative base address.
 *
 * This is NOT a verified RP2350 address.
 */
#define PERIPHERAL_BASE UINT32_C(0x40000000)

/*
 * Verify the register offsets.
 */
_Static_assert(offsetof(peripheral_registers_t, control) == 0x00,
               "Incorrect CONTROL offset");

_Static_assert(offsetof(peripheral_registers_t, status) == 0x04,
               "Incorrect STATUS offset");

_Static_assert(offsetof(peripheral_registers_t, data) == 0x0C,
               "Incorrect DATA offset");

_Static_assert(offsetof(peripheral_registers_t, interrupt_enable) == 0x10,
               "Incorrect INTERRUPT_ENABLE offset");

int main(void)
{
    /*
     * Convert the illustrative integer address into uintptr_t.
     * We will NOT dereference it on the host computer.
     */
    uintptr_t peripheral_base = (uintptr_t)PERIPHERAL_BASE;

    printf("PERIPHERAL BASE ADDRESS DEMONSTRATION\n");
    printf("======================================\n");

    printf("\nPERIPHERAL INFORMATION\n");

    printf("Base address: 0x%08lX\n",
           (unsigned long)peripheral_base);

    printf("Register structure size: %zu bytes\n",
           sizeof(peripheral_registers_t));

    printf("\nREGISTER ADDRESSES\n");

    printf("CONTROL: 0x%08lX\n",
           (unsigned long)(peripheral_base +
               offsetof(peripheral_registers_t, control)));

    printf("STATUS: 0x%08lX\n",
           (unsigned long)(peripheral_base +
               offsetof(peripheral_registers_t, status)));

    printf("DATA: 0x%08lX\n",
           (unsigned long)(peripheral_base +
               offsetof(peripheral_registers_t, data)));

    printf("INTERRUPT_ENABLE: 0x%08lX\n",
           (unsigned long)(peripheral_base +
               offsetof(peripheral_registers_t, interrupt_enable)));

    printf("\nAll address calculations completed.\n");

    return 0;
}
