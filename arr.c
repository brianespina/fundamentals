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

int linear_search(int *arr, int len, int val) {
  for (int i = 0; i < len; i++) {
    if (arr[i] == val) {
      return i;
    }
  }
  return -1;
}

int binary_search(int *arr, int len, int val) {
  int l = 0;
  int r = len - 1;

  while (l <= r) {
    int median = l + (r - l) / 2;

    if (arr[median] == val) {
      return median;
    }

    if (arr[median] < val) {
      l = median + 1;
    } else {
      r = median - 1;
    }
  }

  return -1;
}

void prefix_sum(int const *arr, int *psum, int len) {
  int sum = 0;
  for (int i = 0; i < len; i++) {
    sum += arr[i];
    psum[i] = sum;
  }
}

// find maximum
int sw_max(int const *arr, int len, int k) {
  int max = 0;
  for (int i = 0; i < k; i++) {
    max += arr[i];
  }
  int curr = max;

  for (int i = k; i < len; i++) {
    curr = curr - arr[i - k] + arr[i];
    if (curr > max)
      max = curr;
  }
  return max;
}

void bubble_sort(int *arr, int len) {
  for (int i = 0; i < len - 1; i++) {
    for (int j = 0; j < len - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        // swap
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

void selection_sort(int *arr, int len) {
  for (int i = 0; i < len; i++) {
    int min_idx = i;
    for (int j = i + 1; j < len; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    int temp = arr[i];
    arr[i] = arr[min_idx];
    arr[min_idx] = temp;
  }
}

void insertion_sort(int *arr, int len) {
  for (int i = 1; i < len; i++) {
    int key = arr[i];
    int j = i - 1;

    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j--;
    }

    arr[j + 1] = key;
  }
}

void merge(int *arr, int l, int mid, int r) {
  int left[mid - l + 1];
  int right[r - mid];

  for (int i = 0; i < mid - l + 1; i++) {
    left[i] = arr[l + i];
  }
  for (int j = 0; j < r - mid; j++) {
    right[j] = arr[j + mid + 1];
  }

  int i = 0;
  int j = 0;
  int k = l;

  while (i < mid - l + 1 && j < r - mid) {
    if (left[i] < right[j]) {
      arr[k] = left[i];
      i++;
    } else {
      arr[k] = right[j];
      j++;
    }
    k++;
  }

  while (i < mid - l + 1) {
    arr[k] = left[i];
    i++;
    k++;
  }

  while (j < r - mid) {
    arr[k] = right[j];
    j++;
    k++;
  }
}

void mergeSort(int *arr, int l, int r) {
  if (l < r) {
    int mid = l + (r - l) / 2;

    mergeSort(arr, l, mid);
    mergeSort(arr, mid + 1, r);
    merge(arr, l, mid, r);
  }
}

int partition(int *arr, int low, int high) {
  int pivot = arr[high];
  int i = low - 1;

  for (int j = low; j < high; j++) {
    if (arr[j] <= pivot) {
      i++;
      int temp = arr[i];
      arr[i] = arr[j];
      arr[j] = temp;
    }
  }

  i++;
  int temp = arr[i];
  arr[i] = pivot;
  arr[high] = temp;

  return i;
}

void quick_sort(int *arr, int low, int high) {
  if (low < high) {
    int pivot = partition(arr, low, high);
    quick_sort(arr, low, pivot - 1);
    quick_sort(arr, pivot + 1, high);
  }
}

int main(void) {
  int arr[] = {5, 2, 8, 1, 9, 3};
  quick_sort(arr, 0, 5);
  print_array(arr, 6);

  return EXIT_SUCCESS;
}
