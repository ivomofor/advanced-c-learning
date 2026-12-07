#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define STATUS_MASK      UINT16_C(0xF000)
#define CHANNEL_MASK     UINT16_C(0x0F00)
#define MEASUREMENT_MASK UINT16_C(0x00FF)

#define STATUS_SHIFT      12U
#define CHANNEL_SHIFT     8U

int main(void)
{
    uint16_t sensor_register = UINT16_C(0xA35C);

    printf("SENSOR REGISTER BIT-FIELD EXTRACTION\n");
    printf("====================================\n");

    printf("Original register: 0x%04" PRIX16 "\n",
           sensor_register);

    /*
     * Extract the 4-bit status field.
     */
    uint8_t status = (uint8_t)(
        (sensor_register & STATUS_MASK) >> STATUS_SHIFT
    );

    /*
     * Extract the 4-bit channel field.
     */
    uint8_t channel = (uint8_t)(
        (sensor_register & CHANNEL_MASK) >> CHANNEL_SHIFT
    );

    /*
     * Extract the 8-bit measurement field.
     */
    uint8_t measurement = (uint8_t)(
        sensor_register & MEASUREMENT_MASK
    );

    printf("\nEXTRACTED FIELDS\n");

    printf("Status: 0x%02" PRIX8 " (%" PRIu8 ")\n",
           status, status);

    printf("Channel: 0x%02" PRIX8 " (%" PRIu8 ")\n",
           channel, channel);

    printf("Measurement: 0x%02" PRIX8 " (%" PRIu8 ")\n",
           measurement, measurement);

    return 0;
}
