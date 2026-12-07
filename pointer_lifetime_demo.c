#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *value = malloc(sizeof *value);

    if (value == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    *value = 250;

    printf("Before free:\n");
    printf("Value: %d\n", *value);
    printf("Address: %p\n", (void *)value);

    free(value);

    value = NULL;

    printf("\nAfter free:\n");

    if (value == NULL)
    {
        printf("Pointer is NULL.\n");
        printf("Allocated object has been released.\n");
    }

    return 0;
}
