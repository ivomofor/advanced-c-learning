#include <stdio.h>
#include <stdint.h>

int main(void)
{
    const uint32_t temperature = 250;

    const uint32_t * const temperature_ptr = &temperature;

    printf("Temperature: %u\n", *temperature_ptr);

    return 0;
}