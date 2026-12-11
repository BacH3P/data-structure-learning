#include <stdio.h>
#include <stdlib.h>

typedef int E;

struct Stack {
    E * array;
    int capacity;
    int top;
};

typedef struct Stack * ArrayStack;

_Bool initStack(ArrayStack stack) {
    stack -> capacity = 10;
    stack -> array = malloc(sizeof(E) * stack -> capacity);
    if (stack -> array == NULL) return 0;
    stack -> top = -1;
    return 1;
}

_Bool pushStack(ArrayStack stack, E element) {
    if (stack -> top + 1 == stack -> capacity) {
        int newCapacity = stack -> capacity + (stack -> capacity >> 1);
        E * newArray = realloc(stack -> array, sizeof(E) * newCapacity);
        if (newArray == NULL) return 0;
        stack -> capacity = newCapacity;
        stack -> array = newArray;
    }
    stack -> array[++stack -> top] = element;
    return 1;
}

_Bool isEmpty(ArrayStack stack) {
    return stack -> top == -1;
}

E popStack(ArrayStack stack) {
    return stack -> array[stack -> top --];
}

void printStack(ArrayStack stack) {
    printf("| ");
    for (int i = 0; i < stack -> top + 1; ++i) {
        printf("%d ", stack -> array[i]);
    }
    printf("\n");
}

int main() {
    struct Stack stack;
    initStack(&stack);
    for (int i = 0; i < 10; i++) {
        pushStack(&stack, i * 100);
    }
    printStack(&stack);
    return 0;
}
