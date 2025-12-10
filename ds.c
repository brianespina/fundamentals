#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
} Node;

Node *create_node(int data) {
  Node *n = malloc(sizeof *n);
  if (!n) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  n->data = data;
  n->next = NULL;
  return n;
}

void insert_front(Node **head, int data) {
  Node *n = create_node(data);
  n->next = *head;
  *head = n;
}

void insert_tail(Node **head, int data) {

  Node *n = create_node(data);

  if (*head == NULL) {
    *head = n;
    return;
  }

  Node *c = *head;
  while (c->next != NULL) {
    c = c->next;
  }
  // on last node
  c->next = n;
}

void print_list(Node *head) {
  Node *c = head;
  while (c != NULL) {
    printf("%d -> ", c->data);
    c = c->next;
  }
  printf("NULL\n");
}

void free_list(Node **head) {

  Node *c = *head;
  while (c != NULL) {
    Node *t = c;
    c = c->next;
    free(t);
  }
  *head = NULL;
}

Node *search_list(Node *head, int s) {

  Node *c = head;
  while (c != NULL) {
    if (c->data == s) {
      return c;
    }
    c = c->next;
  }
  return NULL;
}

void delete_node(Node **head, int key) {
  if (!head)
    return;

  if ((*head)->data == key) {
    Node *temp = *head;
    *head = temp->next;
    free(temp);
    return;
  }

  Node *c = *head;

  while (c->next != NULL && c->next->data != key) {
    c = c->next;
  }

  if (c->next == NULL)
    return;

  Node *temp = c->next;
  c->next = temp->next;
  free(temp);
}

int main(void) {
  printf("Linked Lists\n");
  Node *head = NULL;

  insert_front(&head, 15);
  insert_tail(&head, 20);
  insert_tail(&head, 25);
  insert_tail(&head, 30);

  delete_node(&head, 20);
  print_list(head);

  free_list(&head);

  return 1;
}
