#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 5;

    int *values = calloc(count, sizeof *values);

    if (values == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("INITIAL ARRAY VALUES\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("values[%zu] = %d\n", i, values[i]);
    }

    printf("\nUPDATING ARRAY\n");

    for (size_t i = 0; i < count; i++)
    {
        values[i] = (int)((i + 1) * 10);
    }

    for (size_t i = 0; i < count; i++)
    {
        printf("values[%zu] = %d\n", i, values[i]);
    }

    free(values);
    values = NULL;

    printf("\nMemory released successfully.\n");

    return 0;
}
