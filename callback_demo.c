#include <stdio.h>

typedef void (*button_callback_t)(int button_number,
                                  void *context);

typedef struct
{
    button_callback_t callback;
    void *context;

} button_driver_t;

void button_driver_register(button_driver_t *driver,
                            button_callback_t callback,
                            void *context)
{
    driver->callback = callback;
    driver->context = context;

    printf("Button driver registered.\n");
}

void button_driver_unregister(button_driver_t *driver)
{
    if (driver == NULL)
    {
        return;
    }

    driver->callback = NULL;
    driver->context = NULL;

    printf("Button driver unregistered.\n");
}

void button_driver_simulate_press(button_driver_t *driver,
                                  int button_number)
{
    printf("Button %d event detected.\n", button_number);

    if (driver->callback != NULL)
    {
        driver->callback(button_number, driver->context);
    }
}

void application_button_handler(int button_number,
                                void *context)
{
    int *counter = context;

    (*counter)++;

    printf("Application: Button %d handled. Counter: %d\n",
           button_number, *counter);
}

int main(void)
{
    int counter1 = 0;
    int counter2 = 0;

    button_driver_t button1 = {0};
    button_driver_t button2 = {0};

    button_driver_register(&button1,
                           application_button_handler,
                           &counter1);

    button_driver_register(&button2,
                           application_button_handler,
                           &counter2);

    printf("\n");

    button_driver_simulate_press(&button1, 1);
    button_driver_simulate_press(&button2, 2);
    button_driver_simulate_press(&button1, 1);
    button_driver_simulate_press(&button2, 2);

    printf("\n");

    button_driver_unregister(&button1);

    button_driver_simulate_press(&button1, 1);
    button_driver_simulate_press(&button2, 2);

    printf("\nFINAL COUNTERS\n");
    printf("Button 1 counter: %d\n", counter1);
    printf("Button 2 counter: %d\n", counter2);

    return 0;
}