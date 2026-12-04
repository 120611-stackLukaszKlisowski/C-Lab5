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

struct Node;

typedef struct Expression {
    char operator;
    struct Node *left;
    struct Node *right;
} Expression;

typedef enum {
    NODE_VALUE,
    NODE_EXPRESSION
} NodeType;

typedef struct Node {
    NodeType type;
    float value;
    Expression expression;
} Node;

float calculate_node(struct Node ex);

float check_type(struct Node node) {
    switch (node.type) {
        case NODE_VALUE:
            return node.value;
        case NODE_EXPRESSION: {
            struct Operation op;
            op.left = calculate_node(*node.expression.left);
            op.right = calculate_node(*node.expression.right);
            op.operator = node.expression.operator;
            return calculate_operation(op);
        }
        default:
            return 0.0f;
    }
}

float calculate_node(struct Node ex) {
    ex.value = check_type(ex);
    return ex.value;
}

int main(void) {
    Node n2 = {NODE_VALUE, 2.0f, {0, NULL, NULL}};
    Node n4 = {NODE_VALUE, 4.0f, {0, NULL, NULL}};
    Node n3 = {NODE_VALUE, 3.0f, {0, NULL, NULL}};

    Node sum_node = {NODE_EXPRESSION, 0.0f, {'+', &n4, &n3}};
    Node root = {NODE_EXPRESSION, 0.0f, {'*', &n2, &sum_node}};

    printf("result: %.4f\n", calculate_node(root));

    return 0;
}