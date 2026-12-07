#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 3;

    int *values = malloc(count * sizeof *values);

    if (values == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Initialize allocated elements */

    values[0] = 10;
    values[1] = 20;
    values[2] = 30;

    printf("VALID ARRAY VALUES\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("values[%zu] = %d\n", i, values[i]);
    }

    /* Check array bounds before accessing memory */

    size_t index = 3;

    printf("\nCHECKING ARRAY BOUNDS\n");

    if (index < count)
    {
        values[index] = 40;
        printf("Array element updated successfully.\n");
    }
    else
    {
        printf("Invalid index %zu: array contains only %zu elements.\n",
               index, count);
    }

    /* Release allocated memory */

    free(values);
    values = NULL;

    printf("\nMemory released successfully.\n");

    return 0;
}
