#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /*
     * Simulated hardware registers in ordinary RAM.
     */
    volatile uint32_t hardware_status_register =
        UINT32_C(0x00000001);

    volatile uint32_t hardware_control_register = 0U;

    /*
     * Read-only access to the status register.
     */
    const volatile uint32_t *status_register =
        &hardware_status_register;

    /*
     * Read/write access to the control register.
     */
    volatile uint32_t *control_register =
        &hardware_control_register;

    printf("CONST VOLATILE REGISTER DEMONSTRATION\n");
    printf("======================================\n");

    /*
     * Read the hardware status.
     */
    uint32_t status = *status_register;

    printf("\nHARDWARE STATUS\n");
    printf("Status register: 0x%08X\n",
           (unsigned int)status);

    if ((status & UINT32_C(0x01)) != 0U)
    {
        printf("Peripheral is READY.\n");
    }
    else
    {
        printf("Peripheral is NOT READY.\n");
    }

    /*
     * Write to the control register.
     */
    *control_register = UINT32_C(0x00000003);

    printf("\nHARDWARE CONTROL\n");
    printf("Control register: 0x%08X\n",
           (unsigned int)*control_register);

    /*
     * Simulate hardware changing its status register.
     *
     * In this host demonstration, the C program
     * performs the assignment.
     */
    hardware_status_register = UINT32_C(0x00000000);

    printf("\nUPDATED HARDWARE STATUS\n");
    printf("Status register: 0x%08X\n",
           (unsigned int)*status_register);

    if ((*status_register & UINT32_C(0x01)) == 0U)
    {
        printf("Peripheral is NOT READY.\n");
    }

    return 0;
}