#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

struct sensor_packet
{
    uint8_t sensor_id;
    bool data_ready;

    union
    {
        uint32_t raw_value;
        uint32_t error_code;
    } payload;
};

int main(void)
{
    struct sensor_packet packet =
    {
        .sensor_id = 0x42,
        .data_ready = true,
        .payload.raw_value = 0x12345678
    };

    printf("SENSOR PACKET\n");
    printf("=============\n");

    printf("Sensor ID: 0x%02X\n",
           (unsigned int)packet.sensor_id);

    printf("Data ready: %d\n",
           packet.data_ready);

    printf("Raw value: 0x%08X\n",
           (unsigned int)packet.payload.raw_value);

    printf("\nMEMORY INFORMATION\n");
    printf("==================\n");

    printf("Structure size: %zu bytes\n",
           sizeof(struct sensor_packet));

    printf("Structure alignment: %zu bytes\n",
           _Alignof(struct sensor_packet));

    printf("Sensor ID offset: %zu\n",
           offsetof(struct sensor_packet, sensor_id));

    printf("Data ready offset: %zu\n",
           offsetof(struct sensor_packet, data_ready));

    printf("Payload offset: %zu\n",
           offsetof(struct sensor_packet, payload));

    printf("\nBIG-ENDIAN SERIALIZATION\n");
    printf("========================\n");

    uint32_t value = packet.payload.raw_value;

    uint8_t bytes[4] =
    {
        (uint8_t)(value >> 24),
        (uint8_t)(value >> 16),
        (uint8_t)(value >> 8),
        (uint8_t)value
    };

    for (size_t i = 0; i < sizeof(bytes); i++)
    {
        printf("Byte %zu: 0x%02X\n",
               i,
               (unsigned int)bytes[i]);
    }

    return 0;
}