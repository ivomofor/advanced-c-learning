#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * Peripheral operation error codes.
 */
typedef enum
{
    PERIPHERAL_OK = 0,
    PERIPHERAL_ERROR_INVALID_ARGUMENT,
    PERIPHERAL_ERROR_MISSING_CALLBACK,
    PERIPHERAL_ERROR_DISABLED

} peripheral_error_t;

/*
 * Simulated UART device.
 */
typedef struct
{
    bool enabled;
    uint32_t transmitted_bytes;

} uart_device_t;

/*
 * Generic UART interface.
 */
typedef struct
{
    void (*enable)(void *context);
    void (*disable)(void *context);
    peripheral_error_t (*write)(void *context, uint8_t data);

    void *context;

} uart_interface_t;

/*
 * UART driver implementation.
 */
static void uart_enable(void *context)
{
    uart_device_t *uart = context;

    if (uart != NULL)
    {
        uart->enabled = true;
        printf("UART enabled.\n");
    }
}

static void uart_disable(void *context)
{
    uart_device_t *uart = context;

    if (uart != NULL)
    {
        uart->enabled = false;
        printf("UART disabled.\n");
    }
}

static peripheral_error_t uart_write(void *context, uint8_t data)
{
    uart_device_t *uart = context;

    if (uart == NULL)
    {
        return PERIPHERAL_ERROR_INVALID_ARGUMENT;
    }

    if (!uart->enabled)
    {
        return PERIPHERAL_ERROR_DISABLED;
    }

    uart->transmitted_bytes++;

    printf("UART transmitted: 0x%02X\n",
           (unsigned int)data);

    return PERIPHERAL_OK;
}

/*
 * Convert an error code into readable text.
 */
static const char *peripheral_error_string(
    peripheral_error_t error)
{
    switch (error)
    {
        case PERIPHERAL_OK:
            return "Success";

        case PERIPHERAL_ERROR_INVALID_ARGUMENT:
            return "Invalid argument";

        case PERIPHERAL_ERROR_MISSING_CALLBACK:
            return "Missing callback";

        case PERIPHERAL_ERROR_DISABLED:
            return "Peripheral is disabled";

        default:
            return "Unknown error";
    }
}

/*
 * Generic UART operations.
 */
static peripheral_error_t peripheral_enable(
    uart_interface_t *interface)
{
    if (interface == NULL || interface->context == NULL)
    {
        return PERIPHERAL_ERROR_INVALID_ARGUMENT;
    }

    if (interface->enable == NULL)
    {
        return PERIPHERAL_ERROR_MISSING_CALLBACK;
    }

    interface->enable(interface->context);

    return PERIPHERAL_OK;
}

static peripheral_error_t peripheral_disable(
    uart_interface_t *interface)
{
    if (interface == NULL || interface->context == NULL)
    {
        return PERIPHERAL_ERROR_INVALID_ARGUMENT;
    }

    if (interface->disable == NULL)
    {
        return PERIPHERAL_ERROR_MISSING_CALLBACK;
    }

    interface->disable(interface->context);

    return PERIPHERAL_OK;
}

static peripheral_error_t peripheral_write(
    uart_interface_t *interface,
    uint8_t data)
{
    if (interface == NULL || interface->context == NULL)
    {
        return PERIPHERAL_ERROR_INVALID_ARGUMENT;
    }

    if (interface->write == NULL)
    {
        return PERIPHERAL_ERROR_MISSING_CALLBACK;
    }

    return interface->write(interface->context, data);
}

int main(void)
{
    uart_device_t uart = {
        .enabled = false,
        .transmitted_bytes = 0U
    };

    uart_interface_t interface = {
        .enable = uart_enable,
        .disable = uart_disable,
        .write = uart_write,
        .context = &uart
    };

    /*
     * Create an interface with a missing callback.
     */
    uart_interface_t invalid_interface = {
        .enable = uart_enable,
        .disable = uart_disable,
        .write = NULL,
        .context = &uart
    };

    peripheral_error_t error;

    printf("PERIPHERAL ERROR HANDLING DEMONSTRATION\n");
    printf("========================================\n");

    /*
     * TEST 1: Attempt transmission while disabled.
     */
    printf("\nTEST 1: WRITE WHILE DISABLED\n");

    error = peripheral_write(&interface, UINT8_C(0x41));

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * TEST 2: Enable UART.
     */
    printf("\nTEST 2: ENABLE UART\n");

    error = peripheral_enable(&interface);

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * TEST 3: Successful transmission.
     */
    printf("\nTEST 3: WRITE WHILE ENABLED\n");

    error = peripheral_write(&interface, UINT8_C(0x42));

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * TEST 4: Missing callback.
     */
    printf("\nTEST 4: MISSING CALLBACK\n");

    error = peripheral_write(&invalid_interface, UINT8_C(0x43));

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * TEST 5: Disable UART.
     */
    printf("\nTEST 5: DISABLE UART\n");

    error = peripheral_disable(&interface);

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * TEST 6: Invalid interface.
     */
    printf("\nTEST 6: NULL INTERFACE\n");

    error = peripheral_write(NULL, UINT8_C(0x44));

    printf("Result: %s\n",
           peripheral_error_string(error));

    /*
     * Display statistics.
     */
    printf("\nUART STATISTICS\n");

    printf("Transmitted bytes: %u\n",
           (unsigned int)uart.transmitted_bytes);

    printf("UART enabled: %s\n",
           uart.enabled ? "YES" : "NO");

    return 0;
}