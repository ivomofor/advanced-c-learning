#include <stdio.h>
#include <stdint.h>

int main(void)
{
    printf("INTEGER NARROWING CONVERSION\n");
    printf("============================\n");

    uint16_t sensor_value = 1000;

    printf("Original sensor value: %u\n", (unsigned int)sensor_value);

    /*
     * Validate the value before converting it
     * from uint16_t to uint8_t.
     */
    if (sensor_value > UINT8_MAX)
    {
        printf("Error: sensor value exceeds 8-bit range!\n");
    }
    else
    {
        uint8_t register_value = (uint8_t)sensor_value;

        printf("Stored 8-bit value: %u\n", (unsigned int)register_value);
        printf("Sensor value fits into 8-bit range.\n");
    }

    return 0;
}