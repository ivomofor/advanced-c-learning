#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t sensor_a = 200;
    uint8_t sensor_b = 100;

    /* Integer promotion occurs during addition. */
    int promoted_result = sensor_a + sensor_b;

    /* Conversion back to uint8_t occurs during assignment. */
    uint8_t stored_result = sensor_a + sensor_b;

    printf("INTEGER PROMOTION DEMONSTRATION\n");
    printf("===============================\n");

    printf("Sensor A: %u\n", (unsigned int)sensor_a);
    printf("Sensor B: %u\n", (unsigned int)sensor_b);

    printf("\nPROMOTED RESULT\n");
    printf("Result: %d\n", promoted_result);
    printf("Expression size: %zu bytes\n",
           sizeof(sensor_a + sensor_b));

    printf("\n8-BIT RESULT\n");
    printf("Stored result: %u\n", (unsigned int)stored_result);

    return 0;
}
