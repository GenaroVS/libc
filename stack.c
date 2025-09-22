#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include "stack.h"

Stack *stack_new(size_t capacity) {
    Stack *s = malloc(sizeof(Stack));
    if (s == NULL) {
        return NULL;
    }
    void **data = malloc(capacity * sizeof(void *));
    if (!data) {
        free(s);
        return NULL;
    }
    s->count = 0,
    s->capacity = capacity,
    s->data = data;
    return s;
};

void stack_push(Stack *stack, void *obj) {
    if (stack->count >= stack->capacity) {
       stack->capacity *= 2;
       void **data = realloc(stack->data, sizeof(*(stack->data)) * stack->capacity);
       if (data == NULL) {
            stack->capacity /= 2;
            return;
       } else {
           stack->data = data;
       }
    }

    stack->data[stack->count] = obj;
    stack->count += 1;
}

void *stack_pop(Stack *s) {
    if (s->count == 0) {
        return NULL;
    }
    s->count -= 1;
    return s->data[s->count];
}

void stack_free(Stack *s) {
    if (s == NULL) {
        return;
    }
    free(s->data);
    free(s);
}

void stack_remove_nulls(Stack *s) {
    size_t non_null_i = 0;
    for (int i = 0; i < s->count; i++) {
        if (s->data[i] != NULL) {
            s->data[non_null_i++] = obj;
        }
    }
    for (int i = non_null_i; i < s->count; i++) {
        s->data[i] == NULL;
    }
    s->count = non_null_i;
}

int main(void) {
    int arg1 = 20;
    int arg2 = 10;
    Stack *s = stack_new(10);
    stack_push(s, &arg1);
    stack_push(s, &arg2);
    int *val1 = stack_pop(s);
    int *val2 = stack_pop(s);
    printf("Val1: %d\n", *val1);
    printf("Val2: %d\n", *val2);
    stack_free(s);
}
