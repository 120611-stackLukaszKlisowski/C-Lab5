#include <assert.h>
#include <stdio.h>

struct Operation {
    float left;
    float right;
    char operator;
};

int main(void) {
    struct Operation op = {15.5f, 4.25f, '-'};

    printf("left: %.4f\n", op.left);
    printf("right: %.4f\n", op.right);
    printf("operator: %c\n", op.operator);

    assert(op.left == 15.5f);
    assert(op.right == 4.25f);
    assert(op.operator == '-');

    return 0;
}