#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * Simulated 8-bit hardware control register.
 */
#define CONTROL_ENABLE           ((uint8_t)0x01U)
#define CONTROL_INTERRUPT_ENABLE ((uint8_t)0x02U)
#define CONTROL_ERROR            ((uint8_t)0x04U)
#define CONTROL_READY            ((uint8_t)0x08U)

static void print_register(uint8_t value)
{
    printf("Register value: 0x%02X\n", (unsigned int)value);
}

int main(void)
{
    uint8_t control_register = 0U;

    printf("SIMULATED HARDWARE CONTROL REGISTER\n");
    printf("====================================\n");

    printf("\nINITIAL STATE\n");
    print_register(control_register);

    /*
     * Enable the peripheral.
     */
    control_register |= CONTROL_ENABLE;

    printf("\nPERIPHERAL ENABLED\n");
    print_register(control_register);

    /*
     * Enable peripheral interrupts.
     */
    control_register |= CONTROL_INTERRUPT_ENABLE;

    printf("\nINTERRUPTS ENABLED\n");
    print_register(control_register);

    /*
     * Mark the peripheral as ready.
     */
    control_register |= CONTROL_READY;

    printf("\nPERIPHERAL READY\n");
    print_register(control_register);

    /*
     * Check individual status bits.
     */
    printf("\nSTATUS CHECK\n");

    bool peripheral_enabled =
        (control_register & CONTROL_ENABLE) != 0U;

    bool interrupts_enabled =
        (control_register & CONTROL_INTERRUPT_ENABLE) != 0U;

    bool peripheral_ready =
        (control_register & CONTROL_READY) != 0U;

    bool error_detected =
        (control_register & CONTROL_ERROR) != 0U;

    printf("Peripheral: %s\n",
           peripheral_enabled ? "ENABLED" : "DISABLED");

    printf("Interrupts: %s\n",
           interrupts_enabled ? "ENABLED" : "DISABLED");

    printf("Ready: %s\n",
           peripheral_ready ? "YES" : "NO");

    printf("Error: %s\n",
           error_detected ? "YES" : "NO");

    /*
     * Simulate an error condition.
     */
    control_register |= CONTROL_ERROR;

    printf("\nERROR CONDITION SIMULATED\n");
    print_register(control_register);

    /*
     * Clear the error flag.
     */
    control_register &= (uint8_t)~CONTROL_ERROR;

    printf("\nERROR FLAG CLEARED\n");
    print_register(control_register);

    return 0;
}