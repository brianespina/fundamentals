#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node *next;
} Node;

typedef struct StackLL {
  Node *head;
  int size;
} StackLL;

void stackll_init(StackLL *s) {
  s->size = 0;
  s->head = NULL;
}

int stackll_pop(StackLL *s) {
  if (!s->head)
    return INT_MIN;
  int value = s->head->value;
  Node *toPop = s->head;
  s->head = s->head->next;
  s->size--;
  free(toPop);

  return value;
}

int stackll_peek(const StackLL *s) {
  if (!s->head)
    return INT_MIN;
  return s->head->value;
}

int stackll_is_empty(const StackLL *s) { return s->head == NULL; }

void stackll_push(StackLL *s, int val) {
  Node *n = malloc(sizeof *n);
  if (!n) {
    perror("malloc");
    return;
  }
  Node *prevHead = s->head;

  n->next = prevHead;
  n->value = val;

  s->head = n;
  s->size++;
}

void stackll_free(StackLL *s) {
  Node *current = s->head;

  while (current != NULL) {
    Node *next = current->next;
    free(current);
    current = next;
  }

  s->size = 0;
  s->head = NULL;
}
