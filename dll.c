#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
  struct Node *prev;
} node_t;

typedef struct List {
  node_t *head;
  node_t *tail;
} list_t;

node_t *create_node(int data) {
  node_t *node = malloc(sizeof *node);
  if (!node) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  node->data = data;
  node->next = NULL;
  node->prev = NULL;
  return node;
}

void insert_front(list_t *list, int data) {
  node_t *new = create_node(data);
  new->next = list->head;

  if (list->head)
    list->head->prev = new;
  else
    list->tail = new;

  list->head = new;
}

void insert_tail(list_t *list, int data) {
  node_t *new = create_node(data);
  new->prev = list->tail;

  if (list->tail)
    list->tail->next = new;
  else
    list->head = new;

  list->tail = new;
}

void print_list(list_t list) {
  if (!list.head)
    return;
  node_t *current = list.head;
  while (current != NULL) {
    printf("%d -> ", current->data);
    current = current->next;
  }
  printf("NULL\n");
}

void free_list(list_t list) {
  node_t *current = list.head;
  while (current != NULL) {
    node_t *temp = current;
    current = current->next;
    free(temp);
  }
}

void delete(list_t *list, int key) {
  node_t *current = list->head;
  while (current != NULL && key != current->data) {
    current = current->next;
  }

  if (current->prev)
    current->prev->next = current->next;
  if (current->next)
    current->next->prev = current->prev;

  if (current == list->head)
    list->head = current->next;
  if (current == list->tail)
    list->tail = current->prev;

  free(current);
}

void reverse(list_t *l) {
  node_t *curr = l->head;
  l->head = l->tail;
  l->tail = curr;
  while (curr != NULL) {
    node_t *temp_next = curr->next;
    curr->next = curr->prev;
    curr->prev = temp_next;
    curr = temp_next;
  }
}

int main(void) {
  list_t list;
  list.head = NULL;
  list.tail = NULL;
  insert_front(&list, 10);
  insert_front(&list, 20);
  insert_tail(&list, 15);
  insert_tail(&list, 25);

  if (list.head)
    printf("HEAD: %d\n", list.head->data);
  else
    printf("HEAD is NULL\n");
  if (list.tail)
    printf("TAIL: %d\n", list.tail->data);
  else
    printf("TAIL is NULL\n");

  print_list(list);
  reverse(&list);
  print_list(list);
  free_list(list);

  return 0;
}
