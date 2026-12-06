#include <stdio.h>
#include <stdbool.h>

/* Hardware-specific configuration */

typedef struct
{
    int gpio_pin;

} led_hardware_t;

/* Generic LED driver interface */

typedef struct
{
    void *context;

    bool (*initialize)(void *context);
    void (*set_state)(void *context, bool state);

} led_driver_interface_t;

/* Hardware implementation */

bool led_initialize(void *context)
{
    led_hardware_t *hardware = context;

    printf("Initializing LED on GPIO %d.\n",
           hardware->gpio_pin);

    return true;
}

void led_set_state(void *context, bool state)
{
    led_hardware_t *hardware = context;

    printf("GPIO %d: LED %s\n",
           hardware->gpio_pin,
           state ? "ON" : "OFF");
}

/* Driver interface validation */

bool led_driver_is_valid(const led_driver_interface_t *driver)
{
    if (driver == NULL)
    {
        return false;
    }

    if (driver->context == NULL)
    {
        return false;
    }

    if (driver->initialize == NULL)
    {
        return false;
    }

    if (driver->set_state == NULL)
    {
        return false;
    }

    return true;
}

/* Application layer */

int main(void)
{
    led_hardware_t led1_hardware =
    {
        .gpio_pin = 15
    };

    led_hardware_t led2_hardware =
    {
        .gpio_pin = 16
    };

    led_driver_interface_t led1 =
    {
        .context = &led1_hardware,
        .initialize = led_initialize,
        .set_state = led_set_state
    };

    led_driver_interface_t led2 =
    {
        .context = &led2_hardware,
        .initialize = led_initialize,
        .set_state = led_set_state
    };

    /* Deliberately invalid driver for validation testing */

    led_driver_interface_t invalid_led =
    {
        .context = NULL,
        .initialize = NULL,
        .set_state = NULL
    };

    /* Validate the invalid configuration */

    if (!led_driver_is_valid(&invalid_led))
    {
        printf("Invalid LED driver correctly rejected.\n");
    }

    /* Validate LED 1 */

    if (!led_driver_is_valid(&led1))
    {
        printf("LED 1 driver configuration is invalid.\n");
        return 1;
    }

    /* Validate LED 2 */

    if (!led_driver_is_valid(&led2))
    {
        printf("LED 2 driver configuration is invalid.\n");
        return 1;
    }

    /* Initialize LED 1 and check the result */

    if (!led1.initialize(led1.context))
    {
        printf("LED 1 initialization failed.\n");
        return 1;
    }

    /* Initialize LED 2 and check the result */

    if (!led2.initialize(led2.context))
    {
        printf("LED 2 initialization failed.\n");
        return 1;
    }

    printf("\n");

    /* Control both LEDs */

    led1.set_state(led1.context, true);
    led2.set_state(led2.context, true);

    led1.set_state(led1.context, false);
    led2.set_state(led2.context, false);

    return 0;
}