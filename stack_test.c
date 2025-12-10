#include "stack.h"
#include <stdio.h>

int tests_passed = 0;
int tests_failed = 0;

void check(int condition, const char *msg) {
  if (condition) {
    tests_passed++;
    printf("[PASS] %s\n", msg);
  } else {
    tests_failed++;
    printf("[FAIL] %s\n", msg);
  }
}

int main() {
  Stack s;
  stack_init(&s);

  // 1. Test empty stack behavior
  check(stack_is_empty(&s) == 1, "stack should be empty initially");
  check(stack_pop(&s) == INT_MIN, "pop on empty returns INT_MIN");
  check(stack_peek(&s) == INT_MIN, "peek on empty returns INT_MIN");

  // 2. Push a few values
  stack_push(&s, 10);
  stack_push(&s, 20);
  stack_push(&s, 30);

  check(stack_is_empty(&s) == 0, "stack should not be empty");
  check(stack_peek(&s) == 30, "peek returns top element");
  check(stack_pop(&s) == 30, "pop returns 30");
  check(stack_pop(&s) == 20, "pop returns 20");
  check(stack_pop(&s) == 10, "pop returns 10");

  // 3. After popping all, should be empty again
  check(stack_is_empty(&s) == 1, "stack empty after popping all values");

  // 4. Test automatic resizing
  for (int i = 0; i < 20; i++) {
    stack_push(&s, i);
  }
  check(s.capacity >= 20, "capacity should have grown");
  check(stack_peek(&s) == 19, "peek after resizing");

  // 5. Interleave ops
  check(stack_pop(&s) == 19, "pop 19");
  stack_push(&s, 99);
  check(stack_pop(&s) == 99, "pop 99");
  check(stack_pop(&s) == 18, "pop 18");

  // Clean up
  stack_free(&s);

  printf("\n==== TEST SUMMARY ====\n");
  printf("Passed: %d\n", tests_passed);
  printf("Failed: %d\n", tests_failed);

  return 0;
}
