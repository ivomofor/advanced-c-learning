#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

struct sensor_data
{
    uint32_t temperature;
    uint16_t humidity;
    uint8_t status;
};

struct __attribute__((packed)) packed_sensor_data
{
    uint8_t status;
    uint32_t temperature;
    uint16_t humidity;
};

int main(void)
{
    struct sensor_data readings[3] = {0};

    printf("SENSOR DATA STRUCTURE\n");
    printf("=====================\n");

    printf("Structure size: %zu bytes\n",
           sizeof(struct sensor_data));

    printf("Structure alignment: %zu bytes\n",
           _Alignof(struct sensor_data));

    printf("\nMEMBER OFFSETS\n");
    printf("==============\n");

    printf("status offset: %zu\n",
           offsetof(struct sensor_data, status));

    printf("temperature offset: %zu\n",
           offsetof(struct sensor_data, temperature));

    printf("humidity offset: %zu\n",
           offsetof(struct sensor_data, humidity));

    printf("\nARRAY MEMORY LAYOUT\n");
    printf("===================\n");

    printf("Address of readings[0]: %p\n",
           (void *)&readings[0]);

    printf("Address of readings[1]: %p\n",
           (void *)&readings[1]);

    printf("Address of readings[2]: %p\n",
           (void *)&readings[2]);

    printf("\nARRAY ELEMENT SPACING\n");
    printf("=====================\n");

    printf("Distance between elements: %zu bytes\n",
           (size_t)((char *)&readings[1] -
                    (char *)&readings[0]));

    printf("\nPACKED STRUCTURE\n");
    printf("================\n");

    printf("Packed structure size: %zu bytes\n",
           sizeof(struct packed_sensor_data));

    printf("Packed structure alignment: %zu bytes\n",
           _Alignof(struct packed_sensor_data));

    printf("status offset: %zu\n",
           offsetof(struct packed_sensor_data, status));

    printf("temperature offset: %zu\n",
           offsetof(struct packed_sensor_data, temperature));

    printf("humidity offset: %zu\n",
           offsetof(struct packed_sensor_data, humidity));

    struct packed_sensor_data packed_packet = {0};
    packed_packet.temperature = 2500;

    uint32_t temperature = packed_packet.temperature;

    printf("\nPACKED MEMBER VALUE\n");
    printf("===================\n");

    printf("Temperature: %u\n",
           (unsigned int)temperature);

    return 0;
}