#ifndef STACK_H
#define STACK_H

#include <limits.h>
#include <stddef.h>

typedef struct Stack {
  char *arr;
  int capacity;
  int top;
} Stack;

/* --------------- PUBLIC API ---------------------- */

// Initializes the stack with a default capacity.
void stack_init(Stack *s);

// Frees any memory owned by the stack.
void stack_free(Stack *s);

// Pushes a value onto the stack.
void stack_push(Stack *s, char val);

// Pops the top value.
// Returns INT_MIN if empty.
char stack_pop(Stack *s);

// Peeks at the top value without removing it.
// Returns INT_MIN if empty.
char stack_peek(const Stack *s);

// Returns 1 if the stack is empty, else 0.
int stack_is_empty(const Stack *s);

// Returns the number of elements currently on the stack.
int stack_size(const Stack *s);

#endif
