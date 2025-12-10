#include <stdio.h>
#include <stdlib.h>
typedef struct Queue {
  int capacity;
  int head;
  int tail;
  int size;
  int q[5];
} Queue;

Queue queue_init() {
  Queue q;
  q.capacity = 5;
  q.head = 0;
  q.tail = 0;
  q.size = 0;
  return q;
}

int is_empty(Queue *q) { return q->size == 0; }
int is_full(Queue *q) { return q->size == q->capacity; }

void enqueue(Queue *q, int val) {
  if (is_full(q)) {
    printf("queue overflow\n");
    exit(EXIT_FAILURE);
  }
  q->q[q->tail] = val;
  q->tail = (q->tail + 1) % q->capacity;
  q->size++;
}

int dequeue(Queue *q) {
  if (is_empty(q)) {
    printf("queue underflow\n");
    exit(EXIT_FAILURE);
  }
  int ret = q->q[q->head];
  q->head = (q->head + 1) % q->capacity;
  q->size--;
  return ret;
}

int peek(Queue *q) { return q->q[q->head]; }

int main() {
  Queue q = queue_init();

  return 1;
}
