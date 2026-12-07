#include <stdio.h>
#include <stddef.h>

#define SENSOR_BUFFER_SIZE 10

static int sensor_buffer[SENSOR_BUFFER_SIZE];

int main(void)
{
    for (size_t index = 0; index < SENSOR_BUFFER_SIZE; index++)
    {
        sensor_buffer[index] = (int)(index * 100);
    }

    for (size_t index = 0; index < SENSOR_BUFFER_SIZE; index++)
    {
        printf("Sensor reading %zu: %d\n",
               index,
               sensor_buffer[index]);
    }

    return 0;
}
