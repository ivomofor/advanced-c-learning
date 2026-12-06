#include <stdio.h>
#include <stdbool.h>

/* =========================================
 * LED HARDWARE CONFIGURATION
 * ========================================= */

typedef struct
{
    int gpio_pin;
    bool state;

} led_hardware_t;

/* =========================================
 * LED DRIVER INTERFACE
 * ========================================= */

typedef struct
{
    void *context;

    bool (*initialize)(void *context);
    void (*set_state)(void *context, bool state);

} led_driver_interface_t;

/* =========================================
 * LED DRIVER IMPLEMENTATION
 * ========================================= */

bool led_initialize(void *context)
{
    if (context == NULL)
    {
        return false;
    }

    led_hardware_t *hardware = context;

    hardware->state = false;

    printf("LED initialized on GPIO %d.\n",
           hardware->gpio_pin);

    return true;
}

void led_set_state(void *context, bool state)
{
    if (context == NULL)
    {
        return;
    }

    led_hardware_t *hardware = context;

    hardware->state = state;

    printf("GPIO %d: LED %s\n",
           hardware->gpio_pin,
           state ? "ON" : "OFF");
}

/* =========================================
 * BUTTON CALLBACK ARCHITECTURE
 * ========================================= */

typedef void (*button_callback_t)(int button_number,
                                  void *context);

typedef struct
{
    button_callback_t callback;
    void *context;

} button_driver_t;

/* =========================================
 * APPLICATION BUTTON CONTEXT
 * ========================================= */

typedef struct
{
    led_driver_interface_t *led;
    bool led_state;

} button_application_context_t;

/* =========================================
 * BUTTON DRIVER FUNCTIONS
 * ========================================= */

bool button_driver_register(button_driver_t *driver,
                            button_callback_t callback,
                            void *context)
{
    if (driver == NULL || callback == NULL || context == NULL)
    {
        return false;
    }

    driver->callback = callback;
    driver->context = context;

    return true;
}

void button_driver_simulate_press(button_driver_t *driver,
                                  int button_number)
{
    if (driver == NULL || driver->callback == NULL)
    {
        return;
    }

    printf("\nButton %d event detected.\n", button_number);

    driver->callback(button_number, driver->context);
}

/* =========================================
 * APPLICATION CALLBACK
 * ========================================= */

void application_button_handler(int button_number,
                                void *context)
{
    if (context == NULL)
    {
        return;
    }

    button_application_context_t *application = context;

    if (application->led == NULL ||
        application->led->set_state == NULL)
    {
        return;
    }

    application->led_state = !application->led_state;

    printf("Application: Button %d toggled its LED.\n",
           button_number);

    application->led->set_state(
        application->led->context,
        application->led_state
    );
}

/* =========================================
 * MAIN APPLICATION
 * ========================================= */

int main(void)
{
    /* Create two independent LED hardware instances */

    led_hardware_t led1_hardware =
    {
        .gpio_pin = 15,
        .state = false
    };

    led_hardware_t led2_hardware =
    {
        .gpio_pin = 16,
        .state = false
    };

    /* Connect hardware to LED driver interfaces */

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

    /* Create independent application contexts */

    button_application_context_t button1_context =
    {
        .led = &led1,
        .led_state = false
    };

    button_application_context_t button2_context =
    {
        .led = &led2,
        .led_state = false
    };

    /* Create two button driver instances */

    button_driver_t button1 = {0};
    button_driver_t button2 = {0};

    /* Initialize both LEDs */

    if (!led1.initialize(led1.context))
    {
        printf("LED 1 initialization failed.\n");
        return 1;
    }

    if (!led2.initialize(led2.context))
    {
        printf("LED 2 initialization failed.\n");
        return 1;
    }

    /* Register application callbacks */

    if (!button_driver_register(
            &button1,
            application_button_handler,
            &button1_context))
    {
        printf("Button 1 registration failed.\n");
        return 1;
    }

    if (!button_driver_register(
            &button2,
            application_button_handler,
            &button2_context))
    {
        printf("Button 2 registration failed.\n");
        return 1;
    }

    printf("\nAll drivers initialized successfully.\n");

    /* Simulate button events */

    button_driver_simulate_press(&button1, 1);
    button_driver_simulate_press(&button2, 2);

    button_driver_simulate_press(&button1, 1);
    button_driver_simulate_press(&button2, 2);

    /* Third press: Button 1 only */

    button_driver_simulate_press(&button1, 1);

    printf("\nFINAL LED STATES\n");

    printf("LED 1 (GPIO 15): %s\n",
           led1_hardware.state ? "ON" : "OFF");

    printf("LED 2 (GPIO 16): %s\n",
           led2_hardware.state ? "ON" : "OFF");

    return 0;
}