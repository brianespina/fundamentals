#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void reverse_arr(int arr[], int len) {
  int left = 0;
  int right = len - 1;
  while (left < right) {
    int ltemp = arr[left];
    arr[left] = arr[right];
    arr[right] = ltemp;
    left++;
    right--;
  }
}

void rotate_arr(int arr[], int len, int offset) {
  offset %= len;
  if (offset == 0)
    return;

  reverse_arr(arr, offset);
  reverse_arr(arr + offset, len - offset);
  reverse_arr(arr, len);
}

int *insert_arr(int *arr, int *len, int pos, int val) {

  if (pos < 0 || pos > *len)
    return arr;

  int *temp = realloc(arr, (*len + 1) * sizeof *temp);
  if (!temp) {
    perror("realloc");
    return arr;
  }
  temp[*len] = val;
  (*len)++;
  // move to the right
  for (int i = *len - 1; i > pos; i--) {
    temp[i] = temp[i - 1];
  }
  temp[pos] = val;
  return temp;
}

int *delete(int arr[], int *len, int pos) {
  for (int i = pos; i < *len - 1; i++) {
    arr[i] = arr[i + 1];
  }
  int *temp = realloc(arr, (*len - 1) * sizeof *temp);
  (*len)--;
  return temp;
}

int bstrlen(char *s) {
  size_t count = 0;
  while (*s != '\0') {
    count++;
    s++;
  }
  return count;
}

char *bstrcpy(char *dest, const char *source) {
  char *og_dest = dest;

  while (*source != '\0') {
    *dest = *source;
    source++;
    dest++;
  }
  *dest = '\0';

  return og_dest;
}

bool palind(char *s) {
  if (!s) {
    return false;
  }
  int len = bstrlen(s);
  if (!len) {
    return false;
  }
  int left = 0;
  int right = len - 1;

  while (left < right) {
    if (s[left] != s[right]) {
      return false;
    }
    left++;
    right--;
  }

  return true;
}

int main() {
  char *name = "brian espina";
  int nlen = bstrlen(name) + 1;
  char name_copy[50];
  palind("en");

  bstrcpy(name_copy, name);
  printf("%s\n", name_copy);

  printf("%d\n", nlen);

  int len = 6;
  int *data = malloc(len * sizeof *data);
  if (!data) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < len; i++) {
    data[i] = i + 1;
  }

  data = insert_arr(data, &len, 6, 50);

  data = delete(data, &len, 3);

  for (int i = 0; i < len; i++) {
    printf("%d\n", data[i]);
  }
  free(data);
  return 1;
}
