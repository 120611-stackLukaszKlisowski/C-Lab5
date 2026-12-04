#include <stdio.h>

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point first;
    Point second;
} Rectangle;

typedef struct Expression {
    char operator;
    struct Expression *left;
    struct Expression *right;
} Expression;

int main(void) {
    Rectangle rectangle = {{0.0f, 0.0f}, {4.0f, 3.0f}};

    Expression n2 = {'2', NULL, NULL};
    Expression n0 = {'0', NULL, NULL};
    Expression n4 = {'4', NULL, NULL};
    Expression n3 = {'3', NULL, NULL};

    Expression left_expr = {'+', &n2, &n0};
    Expression right_expr = {'+', &n4, &n3};
    Expression root = {'*', &left_expr, &right_expr};

    printf("rectangle first.x: %.2f\n", rectangle.first.x);
    printf("root operator: %c\n", root.operator);

    return 0;
}