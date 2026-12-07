#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* Allocate memory for one integer */

    int *value = malloc(sizeof *value);

    /* Check whether allocation succeeded */

    if (value == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Initialize allocated memory */

    *value = 100;

    printf("Allocated integer value: %d\n", *value);
    printf("Allocated memory size: %zu bytes\n", sizeof *value);
    printf("Allocated memory address: %p\n", (void *)value);

    /* Release allocated memory */

    free(value);
    value = NULL;

    printf("Memory released successfully.\n");

    return 0;
}
