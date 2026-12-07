#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define STATUS_MASK      UINT16_C(0x000F)
#define CHANNEL_MASK     UINT16_C(0x000F)
#define MEASUREMENT_MASK UINT16_C(0x00FF)

#define STATUS_SHIFT  12U
#define CHANNEL_SHIFT 8U

int main(void)
{
    uint8_t status = UINT8_C(0x05);
    uint8_t channel = UINT8_C(0x0A);
    uint8_t measurement = UINT8_C(0x64);

    printf("SENSOR REGISTER BIT-FIELD CONSTRUCTION\n");
    printf("=======================================\n");

    printf("Status: 0x%02" PRIX8 "\n", status);
    printf("Channel: 0x%02" PRIX8 "\n", channel);
    printf("Measurement: 0x%02" PRIX8 "\n", measurement);

    /*
     * Validate that each field fits its allocated width.
     */
    if ((status > STATUS_MASK) ||
        (channel > CHANNEL_MASK))
    {
        printf("Error: field value exceeds its allocated width.\n");
        return 1;
    }

    /*
     * Shift each field into its correct position.
     * Combine the fields using bitwise OR.
     */
    uint16_t sensor_register =
        ((uint16_t)status << STATUS_SHIFT) |
        ((uint16_t)channel << CHANNEL_SHIFT) |
        ((uint16_t)measurement);

    printf("\nCONSTRUCTED REGISTER\n");
    printf("Register: 0x%04" PRIX16 "\n", sensor_register);

    return 0;
}
