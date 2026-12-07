#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>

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
 * Simulated GPIO device.
 */
typedef struct
{
    bool enabled;
    bool ready;

} gpio_device_t;

/*
 * GPIO driver operations.
 */
static void gpio_enable(void *context)
{
    gpio_device_t *gpio = context;

    gpio->enabled = true;

    printf("GPIO enabled.\n");
}

static void gpio_disable(void *context)
{
    gpio_device_t *gpio = context;

    gpio->enabled = false;

    printf("GPIO disabled.\n");
}

static bool gpio_is_ready(void *context)
{
    gpio_device_t *gpio = context;

    return gpio->ready;
}

/*
 * Validate a peripheral interface.
 */
static bool peripheral_interface_is_valid(
    const peripheral_interface_t *interface)
{
    if (interface == NULL)
    {
        return false;
    }

    if (interface->context == NULL)
    {
        return false;
    }

    if (interface->enable == NULL ||
        interface->disable == NULL ||
        interface->is_ready == NULL)
    {
        return false;
    }

    return true;
}

/*
 * Initialize an interface only when valid.
 */
static bool peripheral_interface_initialize(
    peripheral_interface_t *destination,
    const peripheral_interface_t *configuration)
{
    if (destination == NULL)
    {
        return false;
    }

    if (!peripheral_interface_is_valid(configuration))
    {
        return false;
    }

    *destination = *configuration;

    return true;
}

/*
 * Generic peripheral operations.
 */
static bool peripheral_enable(peripheral_interface_t *interface)
{
    if (!peripheral_interface_is_valid(interface))
    {
        return false;
    }

    interface->enable(interface->context);

    return true;
}

static bool peripheral_disable(peripheral_interface_t *interface)
{
    if (!peripheral_interface_is_valid(interface))
    {
        return false;
    }

    interface->disable(interface->context);

    return true;
}

static bool peripheral_is_ready(peripheral_interface_t *interface)
{
    if (!peripheral_interface_is_valid(interface))
    {
        return false;
    }

    return interface->is_ready(interface->context);
}

int main(void)
{
    gpio_device_t gpio = {
        .enabled = false,
        .ready = true
    };

    /*
     * Complete GPIO configuration.
     */
    peripheral_interface_t gpio_configuration = {
        .enable = gpio_enable,
        .disable = gpio_disable,
        .is_ready = gpio_is_ready,
        .context = &gpio
    };

    /*
     * Incomplete configuration:
     * The disable callback is missing.
     */
    peripheral_interface_t invalid_configuration = {
        .enable = gpio_enable,
        .disable = NULL,
        .is_ready = gpio_is_ready,
        .context = &gpio
    };

    peripheral_interface_t gpio_interface = {0};

    printf("PERIPHERAL INTERFACE VALIDATION\n");
    printf("================================\n");

    /*
     * Test valid configuration.
     */
    printf("\nVALID CONFIGURATION\n");

    if (peripheral_interface_initialize(
            &gpio_interface,
            &gpio_configuration))
    {
        printf("GPIO interface initialized successfully.\n");
    }
    else
    {
        printf("GPIO interface initialization failed.\n");
    }

    /*
     * Test invalid configuration.
     */
    printf("\nINVALID CONFIGURATION\n");

    peripheral_interface_t invalid_interface = {0};

    if (!peripheral_interface_initialize(
            &invalid_interface,
            &invalid_configuration))
    {
        printf("Invalid interface rejected.\n");
    }

    /*
     * Execute valid operations.
     */
    printf("\nPERIPHERAL OPERATIONS\n");

    if (peripheral_enable(&gpio_interface))
    {
        printf("Enable operation successful.\n");
    }

    printf("GPIO ready: %s\n",
           peripheral_is_ready(&gpio_interface) ? "YES" : "NO");

    if (peripheral_disable(&gpio_interface))
    {
        printf("Disable operation successful.\n");
    }

    /*
     * Test invalid operation.
     */
    printf("\nINVALID OPERATION TEST\n");

    if (!peripheral_enable(&invalid_interface))
    {
        printf("Operation rejected safely.\n");
    }

    return 0;
}
