#include <stdio.h>
#include <stdlib.h>
typedef struct {
  int capacity;
  int head;
  int tail;
  int size;
  int *arr;
} Queue;

Queue create_queue() {
  Queue q;
  q.capacity = 5;
  int *q_list = malloc(sizeof(*q_list) * q.capacity);
  if (!q_list) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  q.arr = q_list;
  q.head = 0;
  q.tail = 0;
  q.size = 0;

  return q;
}

void free_queu(Queue *q) {
  free(q->arr);
  q->size = 0;
  q->tail = 0;
  q->head = 0;
  q->capacity = 0;
}

int enqueue(Queue *q, int val) {
  if (q->size == q->capacity) {
    int old_cap = q->capacity;
    q->capacity *= 2;
    int *old_arr = q->arr;
    int *new_arr = malloc(sizeof(*new_arr) * q->capacity);
    if (!new_arr) {
      perror("malloc");
      q->capacity = old_cap;
      return -1;
    }

    for (int i = 0; i < q->size; i++) {
      new_arr[i] = q->arr[(q->head + i) % old_cap];
    }
    free(old_arr);
    q->arr = new_arr;
    q->tail = q->size;
    q->head = 0;
  }
  q->arr[q->tail] = val;
  q->tail = (q->tail + 1) % q->capacity;
  q->size++;
  return 0;
}

int dequeue(Queue *q, int *val) {
  if (q->size == 0) {
    return -1;
  }
  *val = q->arr[q->head];
  q->head = (q->head + 1) % q->capacity;
  q->size--;
  return 0;
}
