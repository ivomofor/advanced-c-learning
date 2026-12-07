#include <stdio.h>
#include <stdint.h>

int main(void)
{
    /*
     * Simulated hardware register in ordinary RAM.
     */
    volatile uint32_t simulated_register = 0U;

    /*
     * Pointer to the simulated register.
     */
    volatile uint32_t *register_address = &simulated_register;

    printf("TYPE-SAFE REGISTER ACCESS DEMONSTRATION\n");
    printf("========================================\n");

    /*
     * Write to the register.
     */
    *register_address = UINT32_C(0x00000001);

    printf("\nREGISTER WRITE\n");
    printf("Written value: 0x%08X\n",
           (unsigned int)*register_address);

    /*
     * Read the register.
     */
    uint32_t register_value = *register_address;

    printf("\nREGISTER READ\n");
    printf("Read value: 0x%08X\n",
           (unsigned int)register_value);

    /*
     * Set bit 3.
     */
    *register_address |= UINT32_C(1) << 3U;

    printf("\nBIT MANIPULATION\n");
    printf("After setting bit 3: 0x%08X\n",
           (unsigned int)*register_address);

    /*
     * Clear bit 0.
     */
    *register_address &= ~(UINT32_C(1) << 0U);

    printf("After clearing bit 0: 0x%08X\n",
           (unsigned int)*register_address);

    return 0;
}
