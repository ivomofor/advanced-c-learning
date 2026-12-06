#include <stdio.h>
#include <stdint.h>

int main(void)
{
    volatile uint32_t gpio_register = 0;

    volatile uint32_t *gpio_register_ptr = &gpio_register;

    printf("Initial GPIO register: 0x%08X\n",
           (unsigned int)*gpio_register_ptr);

    *gpio_register_ptr = 1;

    printf("After setting GPIO: 0x%08X\n",
           (unsigned int)*gpio_register_ptr);

    *gpio_register_ptr = 0;

    printf("After clearing GPIO: 0x%08X\n",
           (unsigned int)*gpio_register_ptr);

    return 0;
}
