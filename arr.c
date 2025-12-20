#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void print_array(int *arr, int len) {
  for (int i = 0; i < len; i++) {
    printf("%d, ", arr[i]);
  }
  printf("\n");
}
void print_array_w_pa(int *arr, int len) {
  int i = 0;
  while (i < len) {
    printf("%d, ", *arr);
    arr++;
    i++;
  }
  printf("\n");
}
void print_backwards(int *arr, int len) {
  for (int i = len - 1; i >= 0; i--) {
    printf("%d, ", arr[i]);
  }
  printf("\n");
}

void print_backwards_pa(int *arr, int len) {
  int *temp = arr + len - 1;
  while (temp >= arr) {
    printf("%d\n", *temp);
    temp--;
  }
}

int main(void) {
  int arr[] = {3, 2, 7, 1, 1, 1, 6};
  int len = 7;
  print_backwards(arr, len);
  print_backwards_pa(arr, len);

  return EXIT_SUCCESS;
}
