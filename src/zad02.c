#include <stdio.h>

struct Operation {
    float left;
    float right;
    char operator;
};

float add(float a, float b) {
    return a + b;
}

float subtract(float a, float b) {
    return a - b;
}

float multiply(float a, float b) {
    return a * b;
}

float divide(float a, float b) {
    return a / b;
}

float calculate_operation(struct Operation operation) {
    switch (operation.operator) {
        case '+':
            return add(operation.left, operation.right);
        case '-':
            return subtract(operation.left, operation.right);
        case '*':
            return multiply(operation.left, operation.right);
        case '/':
            return divide(operation.left, operation.right);
        default:
            return 0.0f;
    }
}

int main(void) {
    struct Operation op1 = {2.5f, 3.25f, '+'};
    struct Operation op2 = {15.5f, 4.25f, '-'};
    struct Operation op3 = {9.0f, 4.0f, '/'};
    struct Operation op4 = {2.5f, 4.0f, '*'};

    printf("result: %.4f\n", calculate_operation(op1));
    printf("result: %.4f\n", calculate_operation(op2));
    printf("result: %.4f\n", calculate_operation(op3));
    printf("result: %.4f\n", calculate_operation(op4));

    return 0;
}