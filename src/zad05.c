#include <stdio.h>

union ExampleData {
    unsigned char character;
    float number;
};

struct ExampleStruct {
    unsigned char character;
    float number;
};

typedef union {
    int integer;
    float real;
} NumberData;

typedef enum {
    NUMBER_INTEGER,
    NUMBER_REAL
} NumberType;

typedef struct {
    NumberType type;
    NumberData data;
} Number;

void print_number(Number number) {
    switch (number.type) {
        case NUMBER_INTEGER:
            printf("integer: %d\n", number.data.integer);
            break;
        case NUMBER_REAL:
            printf("real: %.4f\n", number.data.real);
            break;
    }
}

int main(void) {
    union ExampleData example_union;
    example_union.character = 'A';
    example_union.number = 3.14f;

    printf("sizeof(unsigned char): %zu\n", sizeof(unsigned char));
    printf("sizeof(float): %zu\n", sizeof(float));
    printf("sizeof(union ExampleData): %zu\n", sizeof(example_union));
    printf("sizeof(struct ExampleStruct): %zu\n", sizeof(struct ExampleStruct));

    Number num;
    num.type = NUMBER_INTEGER;
    num.data.integer = 12;
    print_number(num);

    num.type = NUMBER_REAL;
    num.data.real = 2.5f;
    print_number(num);

    return 0;
}