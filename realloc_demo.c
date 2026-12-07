#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t old_count = 5;
    size_t new_count = 10;

    /* Allocate memory for five integers */

    int *values = malloc(old_count * sizeof *values);

    if (values == NULL)
    {
        printf("Initial allocation failed.\n");
        return 1;
    }

    /* Initialize the original array */

    printf("INITIAL ARRAY\n");

    for (size_t i = 0; i < old_count; i++)
    {
        values[i] = (int)((i + 1) * 10);

        printf("values[%zu] = %d\n", i, values[i]);
    }

    /* Resize the allocation */

    int *temporary = realloc(
        values,
        new_count * sizeof *values
    );

    if (temporary == NULL)
    {
        printf("\nMemory resizing failed.\n");

        free(values);
        return 1;
    }

    values = temporary;

    printf("\nARRAY AFTER REALLOCATION\n");

    /* Check that original values were preserved */

    for (size_t i = 0; i < old_count; i++)
    {
        printf("values[%zu] = %d\n", i, values[i]);
    }

    /* Initialize the additional elements */

    printf("\nNEW ARRAY ELEMENTS\n");

    for (size_t i = old_count; i < new_count; i++)
    {
        values[i] = (int)((i + 1) * 10);

        printf("values[%zu] = %d\n", i, values[i]);
    }

    /* Release memory */

    free(values);
    values = NULL;

    printf("\nMemory released successfully.\n");

    return 0;
}
