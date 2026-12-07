#include <stdio.h>

void demonstrate_storage_duration(void)
{
    int automatic_counter = 0;

    static int static_counter = 0;

    automatic_counter++;
    static_counter++;

    printf("Automatic counter: %d\n", automatic_counter);
    printf("Static counter:    %d\n", static_counter);

    printf("\n");
}

int main(void)
{
    printf("FIRST FUNCTION CALL\n");
    demonstrate_storage_duration();

    printf("SECOND FUNCTION CALL\n");
    demonstrate_storage_duration();

    printf("THIRD FUNCTION CALL\n");
    demonstrate_storage_duration();

    return 0;
}