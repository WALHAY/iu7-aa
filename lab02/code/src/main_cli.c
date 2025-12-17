#include "bin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATA_FILENAME "data.txt"
#define MODE_SIZE 8
#define WRONG_MODE "Wrong CLI Mode"

typedef bool (*func)(unsigned long long);

long measure_time(unsigned long long value, size_t measures, func f) {
  struct timespec begin, end;
  long sum_time = 0;
  for (size_t i = 0; i < measures; ++i) {
    printf("\t\rProgress: %zu%%", 100 * i / measures);
    fflush(stdout);

    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &begin);
    f(value);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &end);

    long cur_time =
        1e9 * (end.tv_sec - begin.tv_sec) + end.tv_nsec - begin.tv_nsec;

    sum_time += cur_time;
  }

  long time = sum_time / measures;

  FILE *file = fopen(DATA_FILENAME, "a");

  if (file) {
    fprintf(file, "%llu,%ld\n", value, time);
    fclose(file);
  }

  printf("\t\r");
  return time;
}

int main(void) {
  char type[MODE_SIZE];
  scanf("%s", type);

  func f;
  if (!strncasecmp(type, "REC", MODE_SIZE)) {
    f = is2pow_rec;
  } else if (!strncasecmp(type, "NONREC", MODE_SIZE)) {
    f = is2pow;
  } else {
    printf(WRONG_MODE);
    return 1;
  }

  printf("input dataflow\nk=");
  size_t measures;
  scanf("%zu", &measures);

  printf("output dataflow\n");
  short powl = sizeof(unsigned long long) * 8 - 2;
  for (short i = 1; i < powl; ++i) {
    long time = measure_time((1ULL << i), measures, f);

    printf("Value: 2^%d, Time: %ld\n", i, time);
  }

  for (short i = 1; i < powl; ++i) {
    unsigned long long value = 1ULL << i;
    value += random() % value + 1;
    long time = measure_time(value, measures, f);

    printf("Value: 2^%d + RAND(), Time: %ld\n", i, time);
  }

  return 0;
}
