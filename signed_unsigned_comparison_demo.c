#include <stdio.h>

int main(void)
{
    int temperature = -10;
    int threshold = 20;

    printf("TYPE-SAFE SIGNED COMPARISON\n");
    printf("===========================\n");

    printf("Temperature: %d\n", temperature);
    printf("Threshold: %d\n", threshold);

    printf("\nCOMPARISON RESULT\n");

    if (temperature < threshold)
    {
        printf("Temperature is below threshold.\n");
    }
    else
    {
        printf("Temperature is above threshold.\n");
    }

    return 0;
}
