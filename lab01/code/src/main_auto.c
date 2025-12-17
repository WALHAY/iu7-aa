#include <mx.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FUNC_COUNT 3

typedef void (*mul_func)(matrix_t *, matrix_t *, matrix_t *);

typedef struct func_desc {
  mul_func func;
  char *name;
} func_desc;

matrix_t generate_random_matrix(size_t size) {
  matrix_t matrix;
  allocate_matrix(size, size, &matrix);

  for (size_t i = 0; i < size; ++i) {
    for (size_t j = 0; j < size; ++j) {
      matrix.data[i][j] = rand();
    }
  }

  return matrix;
}

long measure_time(size_t size, size_t measures, func_desc data) {
  static char filename[FILENAME_MAX];

  snprintf(filename, FILENAME_MAX, "data/%s_%zu.txt", data.name, size);

  FILE *file = fopen(filename, "r+");
  if (!file)
    file = fopen(filename, "w");

  matrix_t first = generate_random_matrix(size);
  matrix_t second = generate_random_matrix(size);
  matrix_t result;

  allocate_matrix(size, size, &result);

  mul_func func = data.func;

  struct timespec begin, end;
  long sum_time = 0;
  for (size_t i = 0; i < measures; ++i) {
    printf("\t\rProgress: %zu%%", 100 * i / measures);
    fflush(stdout);

    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &begin);
    func(&first, &second, &result);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end);

    long cur_time =
        1e9 * (end.tv_sec - begin.tv_sec) + end.tv_nsec - begin.tv_nsec;

    if (file)
      fprintf(file, "%ld\n", cur_time);

    sum_time += cur_time;
  }

  free_matrix(&first);
  free_matrix(&second);
  free_matrix(&result);
  printf("\t\r");
  return sum_time / measures;
}

int main(int argc, char **argv) {
  func_desc funcs[FUNC_COUNT] = {{multiply_matrix, "standard"},
                                 {winograd_matrix, "winograd"},
                                 {winograd_matrix_opt, "winograd_opt"}};

  char filename[FILENAME_MAX];

  printf("Even sizes:\n");
  for (size_t func = 0; func < FUNC_COUNT; ++func) {
    func_desc f = funcs[func];
    printf("Function: %s\n", f.name);

    snprintf(filename, FILENAME_MAX, "./%s_even.txt", f.name);
    for (size_t i = 100; i <= 500; i += 100) {
      double time = measure_time(i, 10, f) / 1e6;

      printf("Size = %zu, Time: %lf ms\n", i, time);
    }
  }

  printf("\nOdd sizes:\n");
  for (size_t func = 0; func < FUNC_COUNT; ++func) {
    func_desc f = funcs[func];
    printf("Function: %s\n", f.name);

    snprintf(filename, FILENAME_MAX, "./%s_odd.txt", f.name);
    for (size_t i = 101; i <= 501; i += 100) {
      double time = measure_time(i, 10, f) / 1e6;

      printf("Size = %zu, Time: %lf ms\n", i, time);
    }
  }
  return 0;
}
