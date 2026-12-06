#include <stdint.h>

uint32_t normal_value = 0;
volatile uint32_t volatile_value = 0;

void normal_access(void)
{
    normal_value = 10;
    normal_value = 20;
}

void volatile_access(void)
{
    volatile_value = 10;
    volatile_value = 20;
}
