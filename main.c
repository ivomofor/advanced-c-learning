#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

int main(void)
{
    volatile bool button_pressed = false;

    printf("Initial button state: %d\n", button_pressed);

    button_pressed = true;

    printf("Updated button state: %d\n", button_pressed);

    return 0;
}
