#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * Generic peripheral interface.
 */
typedef struct
{
    void (*enable)(void *context);
    void (*disable)(void *context);
    bool (*is_ready)(void *context);

    void *context;

} peripheral_interface_t;

/*
 * Simulated GPIO peripheral.
 */
typedef struct
{
    bool enabled;
    bool ready;

} gpio_device_t;

/*
 * Simulated UART peripheral.
 */
typedef struct
{
    bool enabled;
    bool ready;

} uart_device_t;

/*
 * GPIO driver operations.
 */
static void gpio_enable(void *context)
{
    gpio_device_t *gpio = context;

    if (gpio != NULL)
    {
        gpio->enabled = true;
        printf("GPIO enabled.\n");
    }
}

static void gpio_disable(void *context)
{
    gpio_device_t *gpio = context;

    if (gpio != NULL)
    {
        gpio->enabled = false;
        printf("GPIO disabled.\n");
    }
}

static bool gpio_is_ready(void *context)
{
    gpio_device_t *gpio = context;

    if (gpio == NULL)
    {
        return false;
    }

    return gpio->ready;
}

/*
 * UART driver operations.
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

static bool uart_is_ready(void *context)
{
    uart_device_t *uart = context;

    if (uart == NULL)
    {
        return false;
    }

    return uart->ready;
}

/*
 * Generic interface operations.
 */
static void peripheral_enable(peripheral_interface_t *peripheral)
{
    if (peripheral != NULL && peripheral->enable != NULL)
    {
        peripheral->enable(peripheral->context);
    }
}

static void peripheral_disable(peripheral_interface_t *peripheral)
{
    if (peripheral != NULL && peripheral->disable != NULL)
    {
        peripheral->disable(peripheral->context);
    }
}

static bool peripheral_is_ready(peripheral_interface_t *peripheral)
{
    if (peripheral == NULL || peripheral->is_ready == NULL)
    {
        return false;
    }

    return peripheral->is_ready(peripheral->context);
}

int main(void)
{
    gpio_device_t gpio = {
        .enabled = false,
        .ready = true
    };

    uart_device_t uart = {
        .enabled = false,
        .ready = false
    };

    /*
     * Create GPIO interface.
     */
    peripheral_interface_t gpio_interface = {
        .enable = gpio_enable,
        .disable = gpio_disable,
        .is_ready = gpio_is_ready,
        .context = &gpio
    };

    /*
     * Create UART interface.
     */
    peripheral_interface_t uart_interface = {
        .enable = uart_enable,
        .disable = uart_disable,
        .is_ready = uart_is_ready,
        .context = &uart
    };

    printf("GENERIC PERIPHERAL INTERFACE DEMONSTRATION\n");
    printf("===========================================\n");

    /*
     * Operate GPIO through the generic interface.
     */
    printf("\nGPIO OPERATIONS\n");

    peripheral_enable(&gpio_interface);

    printf("GPIO ready: %s\n",
           peripheral_is_ready(&gpio_interface) ? "YES" : "NO");

    peripheral_disable(&gpio_interface);

    /*
     * Operate UART through the same interface.
     */
    printf("\nUART OPERATIONS\n");

    peripheral_enable(&uart_interface);

    printf("UART ready: %s\n",
           peripheral_is_ready(&uart_interface) ? "YES" : "NO");

    peripheral_disable(&uart_interface);

    return 0;
}
