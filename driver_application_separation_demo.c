#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * DRIVER LAYER
 *
 * Error codes returned by driver operations.
 */
typedef enum
{
    DRIVER_OK = 0,
    DRIVER_ERROR_INVALID_ARGUMENT,
    DRIVER_ERROR_NOT_INITIALIZED,
    DRIVER_ERROR_DISABLED

} driver_error_t;

/*
 * Simulated UART hardware registers.
 */
typedef struct
{
    volatile uint32_t control;
    volatile uint32_t status;
    volatile uint32_t data;

} uart_registers_t;

/*
 * UART register bit definitions.
 */
#define UART_CONTROL_ENABLE    (UINT32_C(1) << 0U)
#define UART_STATUS_READY      (UINT32_C(1) << 0U)

/*
 * UART driver state.
 */
typedef struct
{
    uart_registers_t *registers;
    bool initialized;
    uint32_t transmitted_bytes;

} uart_driver_t;

/*
 * Initialize the UART driver.
 */
static driver_error_t uart_driver_initialize(
    uart_driver_t *driver,
    uart_registers_t *registers)
{
    if (driver == NULL || registers == NULL)
    {
        return DRIVER_ERROR_INVALID_ARGUMENT;
    }

    driver->registers = registers;
    driver->initialized = true;
    driver->transmitted_bytes = 0U;

    registers->control = 0U;
    registers->status = UART_STATUS_READY;

    return DRIVER_OK;
}

/*
 * Enable UART hardware.
 */
static driver_error_t uart_driver_enable(uart_driver_t *driver)
{
    if (driver == NULL || !driver->initialized)
    {
        return DRIVER_ERROR_NOT_INITIALIZED;
    }

    driver->registers->control |= UART_CONTROL_ENABLE;

    return DRIVER_OK;
}

/*
 * Disable UART hardware.
 */
static driver_error_t uart_driver_disable(uart_driver_t *driver)
{
    if (driver == NULL || !driver->initialized)
    {
        return DRIVER_ERROR_NOT_INITIALIZED;
    }

    driver->registers->control &= ~UART_CONTROL_ENABLE;

    return DRIVER_OK;
}

/*
 * Transmit one byte.
 */
static driver_error_t uart_driver_write(
    uart_driver_t *driver,
    uint8_t data)
{
    if (driver == NULL || !driver->initialized)
    {
        return DRIVER_ERROR_NOT_INITIALIZED;
    }

    if ((driver->registers->control & UART_CONTROL_ENABLE) == 0U)
    {
        return DRIVER_ERROR_DISABLED;
    }

    if ((driver->registers->status & UART_STATUS_READY) == 0U)
    {
        return DRIVER_ERROR_NOT_INITIALIZED;
    }

    driver->registers->data = data;
    driver->transmitted_bytes++;

    return DRIVER_OK;
}

/*
 * GENERIC INTERFACE LAYER
 *
 * Generic operations that can work with different drivers.
 */
typedef struct
{
    driver_error_t (*enable)(void *context);
    driver_error_t (*disable)(void *context);
    driver_error_t (*write)(void *context, uint8_t data);

    void *context;

} peripheral_interface_t;

/*
 * Generic interface operations.
 */
static driver_error_t peripheral_enable(
    peripheral_interface_t *interface)
{
    if (interface == NULL ||
        interface->context == NULL ||
        interface->enable == NULL)
    {
        return DRIVER_ERROR_INVALID_ARGUMENT;
    }

    return interface->enable(interface->context);
}

static driver_error_t peripheral_disable(
    peripheral_interface_t *interface)
{
    if (interface == NULL ||
        interface->context == NULL ||
        interface->disable == NULL)
    {
        return DRIVER_ERROR_INVALID_ARGUMENT;
    }

    return interface->disable(interface->context);
}

static driver_error_t peripheral_write(
    peripheral_interface_t *interface,
    uint8_t data)
{
    if (interface == NULL ||
        interface->context == NULL ||
        interface->write == NULL)
    {
        return DRIVER_ERROR_INVALID_ARGUMENT;
    }

    return interface->write(interface->context, data);
}

/*
 * ADAPTER LAYER
 *
 * Connects generic interface callbacks to the UART driver.
 */
static driver_error_t uart_enable_callback(void *context)
{
    return uart_driver_enable(context);
}

static driver_error_t uart_disable_callback(void *context)
{
    return uart_driver_disable(context);
}

static driver_error_t uart_write_callback(
    void *context,
    uint8_t data)
{
    return uart_driver_write(context, data);
}

/*
 * APPLICATION LAYER
 *
 * Application code uses only the generic interface.
 */
static void application_send_message(
    peripheral_interface_t *interface,
    const char *message)
{
    if (interface == NULL || message == NULL)
    {
        printf("Application error: invalid argument.\n");
        return;
    }

    printf("\nAPPLICATION TRANSMISSION\n");

    while (*message != '\0')
    {
        driver_error_t error =
            peripheral_write(interface, (uint8_t)*message);

        if (error != DRIVER_OK)
        {
            printf("Transmission failed with error: %d\n",
                   (int)error);

            return;
        }

        printf("Sent character: %c\n", *message);

        message++;
    }
}

/*
 * Application entry point.
 */
int main(void)
{
    /*
     * Simulated UART hardware.
     */
    uart_registers_t uart_registers = {0};

    /*
     * UART driver instance.
     */
    uart_driver_t uart_driver = {0};

    /*
     * Initialize hardware driver.
     */
    driver_error_t error =
        uart_driver_initialize(&uart_driver, &uart_registers);

    if (error != DRIVER_OK)
    {
        printf("UART driver initialization failed.\n");
        return 1;
    }

    /*
     * Configure generic interface.
     */
    peripheral_interface_t uart_interface = {
        .enable = uart_enable_callback,
        .disable = uart_disable_callback,
        .write = uart_write_callback,
        .context = &uart_driver
    };

    printf("DRIVER AND APPLICATION SEPARATION\n");
    printf("==================================\n");

    /*
     * Application enables UART through generic interface.
     */
    error = peripheral_enable(&uart_interface);

    if (error != DRIVER_OK)
    {
        printf("UART enable failed.\n");
        return 1;
    }

    printf("\nUART enabled successfully.\n");

    /*
     * Application sends a message without accessing registers.
     */
    application_send_message(
        &uart_interface,
        "HELLO");

    /*
     * Disable UART.
     */
    error = peripheral_disable(&uart_interface);

    if (error == DRIVER_OK)
    {
        printf("\nUART disabled successfully.\n");
    }

    /*
     * Display driver statistics.
     */
    printf("\nDRIVER STATISTICS\n");

    printf("Transmitted bytes: %u\n",
           (unsigned int)uart_driver.transmitted_bytes);

    printf("Control register: 0x%08X\n",
           (unsigned int)uart_registers.control);

    return 0;
}
