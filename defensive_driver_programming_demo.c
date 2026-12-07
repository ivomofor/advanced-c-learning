#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*
 * UART operating states.
 */
typedef enum
{
    UART_STATE_UNINITIALIZED,
    UART_STATE_DISABLED,
    UART_STATE_ENABLED,
    UART_STATE_ERROR

} uart_state_t;

/*
 * Driver error codes.
 */
typedef enum
{
    UART_OK = 0,
    UART_ERROR_INVALID_ARGUMENT,
    UART_ERROR_INVALID_STATE,
    UART_ERROR_INVALID_BAUD_RATE

} uart_error_t;

/*
 * UART configuration.
 */
typedef struct
{
    uint32_t baud_rate;

} uart_config_t;

/*
 * Simulated UART driver.
 */
typedef struct
{
    uart_state_t state;
    uart_config_t configuration;
    uint32_t transmitted_bytes;

} uart_driver_t;

/*
 * Initialize the UART driver.
 */
static uart_error_t uart_initialize(
    uart_driver_t *driver,
    const uart_config_t *configuration)
{
    if (driver == NULL || configuration == NULL)
    {
        return UART_ERROR_INVALID_ARGUMENT;
    }

    /*
     * Validate configuration.
     */
    if (configuration->baud_rate == 0U ||
        configuration->baud_rate > 1000000U)
    {
        return UART_ERROR_INVALID_BAUD_RATE;
    }

    /*
     * Initialize driver state.
     */
    driver->configuration = *configuration;
    driver->transmitted_bytes = 0U;
    driver->state = UART_STATE_DISABLED;

    return UART_OK;
}

/*
 * Enable UART.
 */
static uart_error_t uart_enable(uart_driver_t *driver)
{
    if (driver == NULL)
    {
        return UART_ERROR_INVALID_ARGUMENT;
    }

    if (driver->state == UART_STATE_UNINITIALIZED ||
        driver->state == UART_STATE_ERROR)
    {
        return UART_ERROR_INVALID_STATE;
    }

    driver->state = UART_STATE_ENABLED;

    return UART_OK;
}

/*
 * Disable UART.
 */
static uart_error_t uart_disable(uart_driver_t *driver)
{
    if (driver == NULL)
    {
        return UART_ERROR_INVALID_ARGUMENT;
    }

    if (driver->state != UART_STATE_ENABLED)
    {
        return UART_ERROR_INVALID_STATE;
    }

    driver->state = UART_STATE_DISABLED;

    return UART_OK;
}

/*
 * Transmit one byte.
 */
static uart_error_t uart_write(
    uart_driver_t *driver,
    uint8_t data)
{
    if (driver == NULL)
    {
        return UART_ERROR_INVALID_ARGUMENT;
    }

    if (driver->state != UART_STATE_ENABLED)
    {
        return UART_ERROR_INVALID_STATE;
    }

    driver->transmitted_bytes++;

    printf("Transmitted byte: 0x%02X\n",
           (unsigned int)data);

    return UART_OK;
}

/*
 * Convert error codes into readable messages.
 */
static const char *uart_error_string(uart_error_t error)
{
    switch (error)
    {
        case UART_OK:
            return "Success";

        case UART_ERROR_INVALID_ARGUMENT:
            return "Invalid argument";

        case UART_ERROR_INVALID_STATE:
            return "Invalid driver state";

        case UART_ERROR_INVALID_BAUD_RATE:
            return "Invalid baud rate";

        default:
            return "Unknown error";
    }
}

/*
 * Display driver state.
 */
static const char *uart_state_string(uart_state_t state)
{
    switch (state)
    {
        case UART_STATE_UNINITIALIZED:
            return "UNINITIALIZED";

        case UART_STATE_DISABLED:
            return "DISABLED";

        case UART_STATE_ENABLED:
            return "ENABLED";

        case UART_STATE_ERROR:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}

int main(void)
{
    uart_driver_t uart = {
        .state = UART_STATE_UNINITIALIZED,
        .configuration = {0},
        .transmitted_bytes = 0U
    };

    uart_config_t configuration = {
        .baud_rate = 115200U
    };

    uart_config_t invalid_configuration = {
        .baud_rate = 0U
    };

    uart_error_t error;

    printf("DEFENSIVE DRIVER PROGRAMMING\n");
    printf("=============================\n");

    /*
     * TEST 1: Reject transmission before initialization.
     */
    printf("\nTEST 1: WRITE BEFORE INITIALIZATION\n");

    error = uart_write(&uart, UINT8_C(0x41));

    printf("Result: %s\n", uart_error_string(error));

    /*
     * TEST 2: Reject invalid configuration.
     */
    printf("\nTEST 2: INVALID CONFIGURATION\n");

    error = uart_initialize(&uart, &invalid_configuration);

    printf("Result: %s\n", uart_error_string(error));

    printf("Driver state: %s\n",
           uart_state_string(uart.state));

    /*
     * TEST 3: Successful initialization.
     */
    printf("\nTEST 3: VALID INITIALIZATION\n");

    error = uart_initialize(&uart, &configuration);

    printf("Result: %s\n", uart_error_string(error));

    printf("Baud rate: %u\n",
           (unsigned int)uart.configuration.baud_rate);

    printf("Driver state: %s\n",
           uart_state_string(uart.state));

    /*
     * TEST 4: Enable UART.
     */
    printf("\nTEST 4: ENABLE UART\n");

    error = uart_enable(&uart);

    printf("Result: %s\n", uart_error_string(error));

    printf("Driver state: %s\n",
           uart_state_string(uart.state));

    /*
     * TEST 5: Transmit data.
     */
    printf("\nTEST 5: TRANSMIT DATA\n");

    error = uart_write(&uart, UINT8_C(0x55));

    printf("Result: %s\n", uart_error_string(error));

    /*
     * TEST 6: Disable UART.
     */
    printf("\nTEST 6: DISABLE UART\n");

    error = uart_disable(&uart);

    printf("Result: %s\n", uart_error_string(error));

    printf("Driver state: %s\n",
           uart_state_string(uart.state));

    /*
     * TEST 7: Reject transmission after disabling.
     */
    printf("\nTEST 7: WRITE AFTER DISABLING\n");

    error = uart_write(&uart, UINT8_C(0xAA));

    printf("Result: %s\n", uart_error_string(error));

    /*
     * Final statistics.
     */
    printf("\nFINAL DRIVER STATISTICS\n");

    printf("Transmitted bytes: %u\n",
           (unsigned int)uart.transmitted_bytes);

    printf("Final driver state: %s\n",
           uart_state_string(uart.state));

    return 0;
}
