#include <stdio.h>
#include <stdlib.h>

int *create_sensor_buffer(size_t count)
{
    printf("Creating sensor buffer...\n");

    int *buffer = malloc(count * sizeof *buffer);

    if (buffer == NULL)
    {
        printf("Sensor buffer allocation failed.\n");
        return NULL;
    }

    for (size_t i = 0; i < count; i++)
    {
        buffer[i] = (int)((i + 1) * 100);
    }

    printf("Sensor buffer created successfully.\n");

    return buffer;
}

void process_sensor_buffer(const int *buffer, size_t count)
{
    if (buffer == NULL)
    {
        return;
    }

    printf("\nSENSOR DATA\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("Reading %zu: %d\n", i, buffer[i]);
    }
}

void destroy_sensor_buffer(int *buffer)
{
    if (buffer == NULL)
    {
        return;
    }

    printf("\nReleasing sensor buffer...\n");

    free(buffer);
}

int main(void)
{
    size_t sensor_count = 5;

    /* Allocate memory */

    int *sensor_buffer = create_sensor_buffer(sensor_count);

    if (sensor_buffer == NULL)
    {
        return 1;
    }

    /* Process allocated memory */

    process_sensor_buffer(sensor_buffer, sensor_count);

    /* Release allocated memory */

    destroy_sensor_buffer(sensor_buffer);
    sensor_buffer = NULL;

    printf("Sensor buffer released successfully.\n");

    return 0;
}
