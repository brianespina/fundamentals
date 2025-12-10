#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_array(int arr[], int n) {
  for (int i = 0; i < n; i++) {
    printf("%d, ", arr[i]);
  }
  printf("\n");
}
void print_array_d(double *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%.2f, ", arr[i]);
  }
  printf("\n");
}

// max sum of window site k
int max_sum(int *arr, int n, int k) {
  int max = 0;
  int sum = 0;
  for (int i = 0; i < k; i++) {
    sum += arr[i];
  }
  max = sum;

  for (int i = k; i < n; i++) {
    sum += arr[i];
    sum -= arr[i - k];
    if (sum > max)
      max = sum;
  }

  return max;
}

// Count how many windows have sum ≥ X
int count_windows(int *arr, int n, int k, int x) {
  int count = 0;
  int sum = 0;
  for (int i = 0; i < k; i++) {
    sum += arr[i];
  }
  if (sum >= x)
    count++;

  for (int i = k; i < n; i++) {
    sum += arr[i];
    sum -= arr[i - k];
    if (sum >= x)
      count++;
  }

  return count;
}
// Find the average of each window of size k
double *average_widows(const int *arr, int n, int k, int *out) {
  double *avg = calloc(n - k + 1, sizeof *avg);
  *out = n - k + 1;
  double *base = avg;
  int sum = 0;

  for (int i = 0; i < k; i++) {
    sum += arr[i];
  }
  avg[0] = (double)sum / k;

  for (int i = k; i < n; i++) {
    sum = sum + arr[i] - arr[i - k];
    avg[i - k + 1] = (double)sum / k;
  }

  return base;
}

// Longest subarray with sum ≤ S

int longest_subarr(int *arr, int n, int s) {

  int max = 0;
  int sum = 0;
  int l = 0;

  for (int r = 0; r < n; r++) {
    sum += arr[r];

    while (sum > s) {
      sum -= arr[l];
      l++;
    }

    int curr = r - l + 1;
    if (curr > max)
      max = curr;
  }

  return max;
}

int longest_unique_substr(char *s) {
  int letters[256];
  int max = 0;
  int l = 0;
  for (int i = 0; i < 256; i++)
    letters[i] = -1;

  for (int r = 0; s[r] != '\0'; r++) {
    unsigned char c = s[r];
    if (letters[c] >= l) {
      l = letters[c] + 1;
    }

    letters[c] = r;

    int curr = r - l + 1;
    if (curr > max)
      max = curr;
  }

  return max;
}

char *shortest_substr(const char *s, const char *t) {
  int s_len = strlen(s);
  int t_len = strlen(t);

  int need[256] = {0};
  int have[256] = {0};

  int required = 0;
  for (int i = 0; t[i] != '\0'; i++) {
    unsigned long c = t[i];
    if (t[c] == 0)
      required++;
    need[c]++;
  }
  int l = 0, r = 0;
  int formed = 0;

  int best_len = INT_MAX;
  int best_l = 0;

  while (r < s_len) {
    unsigned long c = s[r];
    have[c]++;

    if (need[c] > 0 && have[c] == need[c]) {
      formed++;
    }

    while (formed == required && l <= r) {
      int current_len = r - l + 1;
      if (current_len < best_l) {
        best_len = current_len;
        best_l = l;
      }

      unsigned char c = s[l];
      if (need[c] > 0 && have[c] < need[c]) {
        formed--;
      }
      l++;
    }
    r++;
  }

  char *result = malloc(best_len + 1);
  memcpy(result, s + best_l, best_len);
  result[best_len] = '\0';
  return result;
}

int main(void) {
  int arr[] = {3, 2, 7, 1, 1, 1, 6};
  int n = 7;
  int s = 8;
  printf("%d\n", longest_subarr(arr, n, s));
  return EXIT_SUCCESS;
}
