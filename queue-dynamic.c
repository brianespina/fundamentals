#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int id;
  int arrival_time;
  int bust_time;
  int remaining_time;
} Job;

typedef struct {
  int capacity;
  int head;
  int tail;
  int size;
  Job *arr;
} Queue;

Job create_job(int id, int arrival, int burst, int remaining) {
  Job j;
  j.id = id;
  j.arrival_time = arrival;
  j.bust_time = burst;
  j.remaining_time = remaining;
  return j;
}

Queue create_queue() {
  Queue q;
  q.capacity = 5;
  Job *q_list = malloc(sizeof(*q_list) * q.capacity);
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

void free_queue(Queue *q) {
  free(q->arr);
  q->size = 0;
  q->tail = 0;
  q->head = 0;
  q->capacity = 0;
}

int enqueue(Queue *q, Job val) {
  if (q->size == q->capacity) {
    int old_cap = q->capacity;
    q->capacity *= 2;
    Job *old_arr = q->arr;
    Job *new_arr = malloc(sizeof(*new_arr) * q->capacity);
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

int dequeue(Queue *q, Job *val) {
  if (q->size == 0) {
    return -1;
  }
  *val = q->arr[q->head];
  q->head = (q->head + 1) % q->capacity;
  q->size--;
  return 0;
}

int queue_peek(Queue *q, Job *val) {
  if (q->size == 0)
    return -1;
  *val = q->arr[q->head];
  return 0;
}

int main() {
  Job jobs[] = {
      create_job(1, 1, 8, 8), create_job(2, 2, 4, 4), create_job(3, 3, 9, 9),
      create_job(4, 6, 5, 5), create_job(5, 7, 2, 2),
  };
  int const total_jobs = 5;
  int finished = 0;
  Queue job_q = create_queue();

  int time = 0;
  int val;
  Job job;
  Job *cpu = NULL;

  while (finished < total_jobs) {

    // enqueue time of arrival
    for (int i = 0; i < total_jobs; i++) {

      if (jobs[i].arrival_time == time) {
        printf("Queued job %d, on time %d\n", jobs[i].id, time);
        enqueue(&job_q, jobs[i]);
      }
    }
    // add job to cpu
    if (cpu == NULL && job_q.size > 0) {
      dequeue(&job_q, &job);
      cpu = &jobs[job.id - 1];
      cpu->remaining_time--;
      printf("CPU started job on %d, ID: %d\n", time, cpu->id);
    }

    if (cpu != NULL) {
      cpu->remaining_time--;

      if (cpu->remaining_time == 0) {
        printf("finished job %d, Time: %d\n", cpu->id, time);
        finished++;
        cpu = NULL;
      }
    }

    time++;
  }

  return 0;
}
