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

typedef union {
    float value;
    Expression expression;
} NodeData;

typedef struct Node {
    NodeType type;
    NodeData data;
} Node;

float calculate_node(Node node) {
    switch (node.type) {
        case NODE_VALUE:
            return node.data.value;
        case NODE_EXPRESSION: {
            struct Operation op;
            op.left = calculate_node(*node.data.expression.left);
            op.right = calculate_node(*node.data.expression.right);
            op.operator = node.data.expression.operator;
            return calculate_operation(op);
        }
        default:
            return 0.0f;
    }
}

int main(void) {
    /* 2 * (4 + 3) */
    Node n2 = {.type = NODE_VALUE, .data.value = 2.0f};
    Node n4 = {.type = NODE_VALUE, .data.value = 4.0f};
    Node n3 = {.type = NODE_VALUE, .data.value = 3.0f};

    Node sum_node = {.type = NODE_EXPRESSION, .data.expression = {'+', &n4, &n3}};
    Node expr1 = {.type = NODE_EXPRESSION, .data.expression = {'*', &n2, &sum_node}};

    /* (7 - 1) / 2 */
    Node n7 = {.type = NODE_VALUE, .data.value = 7.0f};
    Node n1 = {.type = NODE_VALUE, .data.value = 1.0f};
    Node n2_div = {.type = NODE_VALUE, .data.value = 2.0f};

    Node sub_node = {.type = NODE_EXPRESSION, .data.expression = {'-', &n7, &n1}};
    Node expr2 = {.type = NODE_EXPRESSION, .data.expression = {'/', &sub_node, &n2_div}};

    printf("result: %.4f\n", calculate_node(expr1));
    printf("result: %.4f\n", calculate_node(expr2));

    return 0;
}