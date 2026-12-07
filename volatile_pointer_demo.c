#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t normal_register = 0U;
    volatile uint32_t volatile_register = 0U;

    /*
     * 1. Ordinary pointer to ordinary data.
     */
    uint32_t *normal_pointer = &normal_register;

    /*
     * 2. Pointer to volatile data.
     */
    volatile uint32_t *pointer_to_volatile =
        &volatile_register;

    /*
     * 3. Volatile pointer to ordinary data.
     */
    uint32_t * volatile volatile_pointer =
        &normal_register;

    /*
     * 4. Volatile pointer to volatile data.
     */
    volatile uint32_t * volatile fully_volatile_pointer =
        &volatile_register;

    printf("VOLATILE POINTER DEMONSTRATION\n");
    printf("==============================\n");

    *normal_pointer = UINT32_C(10);
    printf("\nOrdinary pointer: %u\n",
           (unsigned int)*normal_pointer);

    *pointer_to_volatile = UINT32_C(20);
    printf("Pointer to volatile data: %u\n",
           (unsigned int)*pointer_to_volatile);

    *volatile_pointer = UINT32_C(30);
    printf("Volatile pointer: %u\n",
           (unsigned int)*volatile_pointer);

    *fully_volatile_pointer = UINT32_C(40);
    printf("Fully volatile pointer: %u\n",
           (unsigned int)*fully_volatile_pointer);

    printf("\nFINAL REGISTER VALUES\n");
    printf("Normal register: %u\n",
           (unsigned int)normal_register);

    printf("Volatile register: %u\n",
           (unsigned int)volatile_register);

    return 0;
}
