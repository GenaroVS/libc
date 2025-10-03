#pragma once

#include <stddef.h>
#include <stdlib.h>

typedef struct {
  size_t count;
  size_t capacity;
  void **data;
} Stack;

Stack *stack_new(size_t capacity);

void stack_push(Stack *stack, void *obj);

void *stack_pop(Stack *stack);

void stack_free(Stack *s);

void stack_remove_nulls(Stack *stack);
