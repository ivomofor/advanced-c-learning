#include <stdio.h>
#include <limits.h>

int main(void)
{
    printf("SIGNED INTEGER OVERFLOW CHECKS\n");
    printf("==============================\n");

    int signed_value;
    int increment;

    /*
     * Test 1: Positive overflow.
     */
    signed_value = INT_MAX - 5;
    increment = 10;

    printf("\nTEST 1: POSITIVE OVERFLOW\n");
    printf("Current value: %d\n", signed_value);
    printf("Increment: %d\n", increment);

    if ((increment > 0 && signed_value > INT_MAX - increment) ||
        (increment < 0 && signed_value < INT_MIN - increment))
    {
        printf("Warning: signed addition would overflow!\n");
    }
    else
    {
        signed_value += increment;
        printf("Result: %d\n", signed_value);
    }

    /*
     * Test 2: Negative overflow.
     */
    signed_value = INT_MIN + 5;
    increment = -10;

    printf("\nTEST 2: NEGATIVE OVERFLOW\n");
    printf("Current value: %d\n", signed_value);
    printf("Increment: %d\n", increment);

    if ((increment > 0 && signed_value > INT_MAX - increment) ||
        (increment < 0 && signed_value < INT_MIN - increment))
    {
        printf("Warning: signed addition would overflow!\n");
    }
    else
    {
        signed_value += increment;
        printf("Result: %d\n", signed_value);
    }

    return 0;
}