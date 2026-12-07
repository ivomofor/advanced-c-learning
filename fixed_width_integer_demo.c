#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{
    uint8_t gpio_register = UINT8_C(0xA5);
    uint16_t sensor_reading = UINT16_C(2500);
    uint32_t timer_ticks = UINT32_C(100000);
    uint64_t timestamp = UINT64_C(5000000000);

    int8_t temperature_offset = -10;
    int16_t temperature = -250;
    int32_t measurement = -100000;
    int64_t large_measurement = -5000000000LL;

    printf("FIXED-WIDTH INTEGER DEMONSTRATION\n");
    printf("=================================\n");

    printf("GPIO register: 0x%02" PRIX8 "\n", gpio_register);
    printf("Sensor reading: %" PRIu16 "\n", sensor_reading);
    printf("Timer ticks: %" PRIu32 "\n", timer_ticks);
    printf("Timestamp: %" PRIu64 "\n", timestamp);

    printf("\nSIGNED VALUES\n");

    printf("Temperature offset: %" PRId8 "\n", temperature_offset);
    printf("Temperature: %" PRId16 "\n", temperature);
    printf("Measurement: %" PRId32 "\n", measurement);
    printf("Large measurement: %" PRId64 "\n", large_measurement);

    printf("\nTYPE SIZES\n");

    printf("uint8_t: %zu bytes\n", sizeof(uint8_t));
    printf("uint16_t: %zu bytes\n", sizeof(uint16_t));
    printf("uint32_t: %zu bytes\n", sizeof(uint32_t));
    printf("uint64_t: %zu bytes\n", sizeof(uint64_t));

    return 0;
}
