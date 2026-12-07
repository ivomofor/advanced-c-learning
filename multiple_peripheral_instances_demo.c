#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*
 * Simulated UART device.
 */
typedef struct
{
    uint32_t baud_rate;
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
    void (*write)(void *context, uint8_t data);

    void *context;

} uart_interface_t;

/*
 * Shared UART driver implementation.
 */
static void uart_enable(void *context)
{
    uart_device_t *uart = context;

    if (uart == NULL)
    {
        return;
    }

    uart->enabled = true;

    printf("UART enabled at %u baud.\n",
           (unsigned int)uart->baud_rate);
}

static void uart_disable(void *context)
{
    uart_device_t *uart = context;

    if (uart == NULL)
    {
        return;
    }

    uart->enabled = false;

    printf("UART disabled.\n");
}

static void uart_write(void *context, uint8_t data)
{
    uart_device_t *uart = context;

    if (uart == NULL)
    {
        return;
    }

    if (!uart->enabled)
    {
        printf("UART write rejected: device disabled.\n");
        return;
    }

    uart->transmitted_bytes++;

    printf("UART transmitted: 0x%02X\n",
           (unsigned int)data);
}

/*
 * Generic interface operations.
 */
static void peripheral_enable(uart_interface_t *interface)
{
    if (interface == NULL || interface->enable == NULL)
    {
        return;
    }

    interface->enable(interface->context);
}

static void peripheral_disable(uart_interface_t *interface)
{
    if (interface == NULL || interface->disable == NULL)
    {
        return;
    }

    interface->disable(interface->context);
}

static void peripheral_write(
    uart_interface_t *interface,
    uint8_t data)
{
    if (interface == NULL || interface->write == NULL)
    {
        return;
    }

    interface->write(interface->context, data);
}

int main(void)
{
    /*
     * Create two independent UART devices.
     */
    uart_device_t uart1 = {
        .baud_rate = 9600U,
        .enabled = false,
        .transmitted_bytes = 0U
    };

    uart_device_t uart2 = {
        .baud_rate = 115200U,
        .enabled = false,
        .transmitted_bytes = 0U
    };

    /*
     * Connect both devices to the same driver.
     */
    uart_interface_t uart1_interface = {
        .enable = uart_enable,
        .disable = uart_disable,
        .write = uart_write,
        .context = &uart1
    };

    uart_interface_t uart2_interface = {
        .enable = uart_enable,
        .disable = uart_disable,
        .write = uart_write,
        .context = &uart2
    };

    printf("MULTIPLE PERIPHERAL INSTANCES\n");
    printf("==============================\n");

    /*
     * Operate UART1.
     */
    printf("\nUART1 OPERATIONS\n");

    peripheral_enable(&uart1_interface);

    peripheral_write(&uart1_interface, UINT8_C(0x41));
    peripheral_write(&uart1_interface, UINT8_C(0x42));

    /*
     * Operate UART2.
     */
    printf("\nUART2 OPERATIONS\n");

    peripheral_enable(&uart2_interface);

    peripheral_write(&uart2_interface, UINT8_C(0x55));
    peripheral_write(&uart2_interface, UINT8_C(0xAA));

    peripheral_write(&uart2_interface, UINT8_C(0xFF));

    /*
     * Disable UART1.
     */
    printf("\nDISABLING UART1\n");

    peripheral_disable(&uart1_interface);

    /*
     * UART1 must reject further writes.
     */
    peripheral_write(&uart1_interface, UINT8_C(0x33));

    /*
     * UART2 should remain operational.
     */
    printf("\nUART2 STILL OPERATIONAL\n");

    peripheral_write(&uart2_interface, UINT8_C(0x77));

    /*
     * Display independent device states.
     */
    printf("\nUART DEVICE STATISTICS\n");

    printf("UART1 baud rate: %u\n",
           (unsigned int)uart1.baud_rate);

    printf("UART1 transmitted bytes: %u\n",
           (unsigned int)uart1.transmitted_bytes);

    printf("UART1 enabled: %s\n",
           uart1.enabled ? "YES" : "NO");

    printf("\nUART2 baud rate: %u\n",
           (unsigned int)uart2.baud_rate);

    printf("UART2 transmitted bytes: %u\n",
           (unsigned int)uart2.transmitted_bytes);

    printf("UART2 enabled: %s\n",
           uart2.enabled ? "YES" : "NO");

    return 0;
}
