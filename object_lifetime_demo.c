#include <stdio.h>
#include <stdlib.h>

/* Approach 1: Caller-provided storage */

void create_value_with_caller_storage(int *destination)
{
    if (destination == NULL)
    {
        return;
    }

    *destination = 100;
}

/* Approach 2: Static storage */

int *create_value_with_static_storage(void)
{
    static int value = 200;

    return &value;
}

/* Approach 3: Dynamic allocation */

int *create_value_with_dynamic_storage(void)
{
    int *value = malloc(sizeof *value);

    if (value == NULL)
    {
        return NULL;
    }

    *value = 300;

    return value;
}

int main(void)
{
    /* Caller-provided storage */

    int caller_value = 0;

    create_value_with_caller_storage(&caller_value);

    printf("CALLER-PROVIDED STORAGE\n");
    printf("Value: %d\n", caller_value);

    /* Static storage */

    int *static_value = create_value_with_static_storage();

    printf("\nSTATIC STORAGE\n");
    printf("Value: %d\n", *static_value);

    /* Dynamic storage */

    int *dynamic_value = create_value_with_dynamic_storage();

    if (dynamic_value == NULL)
    {
        printf("Dynamic allocation failed.\n");
        return 1;
    }

    printf("\nDYNAMIC STORAGE\n");
    printf("Value: %d\n", *dynamic_value);

    /* Release dynamic allocation */

    free(dynamic_value);
    dynamic_value = NULL;

    printf("\nDynamic memory released successfully.\n");

    return 0;
}
