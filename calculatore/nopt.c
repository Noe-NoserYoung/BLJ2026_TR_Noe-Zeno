#include <stdio.h>

void runNopt(void) {
    double firstNum, secondNum, result;
    char op;

    printf("Enter calculation [+, -, *, /](mit ' ' getrennt): ");

    // Reads two numbers and the operator in between (ignores whitespace)
    if (scanf("%lf %c %lf", &firstNum, &op, &secondNum) != 3) {
        printf("Invalid input format.\n");
        while (getchar() != '\n'); // Clears invalid input from buffer
        return;
    }

    switch (op) {
        case '+':
            result = firstNum + secondNum;
            printf("= %g\n", result);
            break;

        case '-':
            result = firstNum - secondNum;
            printf("= %g\n", result);
            break;

        case '*':
            result = firstNum * secondNum;
            printf("= %g\n", result);
            break;

        case '/':
            if (secondNum == 0) {
                printf("Error: Division by zero is not allowed.\n");
                return;
            }
            result = firstNum / secondNum;
            printf("= %g\n", result);
            break;

        default:
            printf("Unknown operator '%c'. Please use +, -, *, or /.\n", op);
            break;
    }
}