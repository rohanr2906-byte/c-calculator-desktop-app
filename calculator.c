#include <stdio.h>

// Addition function
float add(float a, float b)
{
    return a + b;
}

// Subtraction function
float subtract(float a, float b)
{
    return a - b;
}

// Multiplication function
float multiply(float a, float b)
{
    return a * b;
}

// Division function
float divide(float a, float b)
{
    return a / b;
}

// Main function
int main()
{
    float num1, num2, result;
    char op;

    printf("===== SIMPLE CALCULATOR =====\n");

    printf("Enter first number: ");

    if (scanf("%f", &num1) != 1)
    {
        printf("Error: Invalid first number.\n");
        return 1;
    }

    printf("Enter operator (+, -, *, /): ");

    if (scanf(" %c", &op) != 1)
    {
        printf("Error: Invalid input.\n");
        return 1;
    }

    printf("Enter second number: ");

    if (scanf("%f", &num2) != 1)
    {
        printf("Error: Invalid second number.\n");
        return 1;
    }

    switch (op)
    {
        case '+':
            result = add(num1, num2);
            break;

        case '-':
            result = subtract(num1, num2);
            break;

        case '*':
            result = multiply(num1, num2);
            break;

        case '/':
            if (num2 == 0)
            {
                printf("Error: Division by zero.\n");
                return 1;
            }

            result = divide(num1, num2);
            break;

        default:
            printf("Error: Invalid operator.\n");
            return 1;
    }

    printf("Result: %.2f\n", result);

    return 0;
}