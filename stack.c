#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Stack {
  char *arr;
  int capacity;
  int top;
} Stack;

void stack_init(Stack *s) {
  s->capacity = 4;
  s->top = 0;
  s->arr = malloc(s->capacity * sizeof(char));
  if (!s->arr) {
    perror("malloc");
    s->capacity = 0;
  }
}

void stack_free(Stack *s) {
  free(s->arr);
  s->capacity = 0;
  s->arr = NULL;
  s->top = 0;
}

void stack_push(Stack *s, char val) {
  if (s->top == s->capacity) {
    s->capacity *= 2;
    char *new_arr = realloc(s->arr, s->capacity * sizeof(char));
    if (!new_arr) {
      perror("realloc");
      return;
    }
    s->arr = new_arr;
  }

  s->arr[s->top] = val;
  s->top++;
}

char stack_pop(Stack *s) {
  if (s->top == 0) {
    return '\0';
  }

  char val = s->arr[s->top - 1];
  s->top--;
  return val;
}

char stack_peek(Stack *s) {
  if (s->top == 0)
    return '\0';
  return s->arr[s->top - 1];
}

int stack_is_empty(const Stack *s) { return s->top == 0; }
int stack_size(const Stack *s) { return s->top; }
