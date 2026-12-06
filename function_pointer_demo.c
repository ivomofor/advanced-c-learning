#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}

int subtract(int a, int b)
{
    return a - b;
}

int multiply(int a, int b)
{
    return a * b;
}

int main(void)
{
    int (*operation)(int, int);

    operation = add;
    printf("Addition: %d\n", operation(10, 5));

    operation = subtract;
    printf("Subtraction: %d\n", operation(10, 5));

    operation = multiply;
    printf("Multiplication: %d\n", operation(10, 5));

    return 0;
}
