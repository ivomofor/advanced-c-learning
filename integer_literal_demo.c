#include <stdio.h>
#include <stdint.h>

int main(void)
{
    int normal_integer = 10;
    unsigned int unsigned_integer = 10U;
    long long_integer = 10L;
    unsigned long unsigned_long_integer = 10UL;
    long long long_long_integer = 10LL;
    unsigned long long unsigned_long_long_integer = 10ULL;

    printf("INTEGER LITERAL DEMONSTRATION\n");
    printf("=============================\n");

    printf("Literal 10:     %zu bytes\n", sizeof(normal_integer));
    printf("Literal 10U:    %zu bytes\n", sizeof(unsigned_integer));
    printf("Literal 10L:    %zu bytes\n", sizeof(long_integer));
    printf("Literal 10UL:   %zu bytes\n", sizeof(unsigned_long_integer));
    printf("Literal 10LL:   %zu bytes\n", sizeof(long_long_integer));
    printf("Literal 10ULL:  %zu bytes\n", sizeof(unsigned_long_long_integer));

    /*
     * Demonstrate an unsigned constant in register manipulation.
     */
    uint32_t control_register = 0U;
    uint32_t enable_mask = 1U << 3U;

    control_register |= enable_mask;

    printf("\nREGISTER MANIPULATION\n");
    printf("Control register: 0x%08X\n",
           (unsigned int)control_register);

    printf("Enable mask: 0x%08X\n",
           (unsigned int)enable_mask);

    return 0;
}
