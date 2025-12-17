#include "bin.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef bool (*func)(unsigned long long);

size_t print_menu(void) {
  printf("1. [REC] Is power of 2\n"
         "2. [NONREC] Is power of 2\n"
         "0. Exit\n"
         "Select option: ");
  size_t opt;
  scanf("%zu", &opt);
  return opt;
}

bool validate_option(size_t opt) { return opt <= 2; }

void print_error(void) { printf("\nInvalid option, try again\n\n"); }

void find_answer(func f) {
  int value;
  printf("Enter value: ");
  scanf("%d", &value);
  printf("%d power of 2: %s\n\n", value, (f(value) ? "true" : "false"));
}

int main(void) {
  while (true) {
    size_t option = print_menu();
    if (!validate_option(option)) {
      print_error();
      continue;
    }

    if (option == 0)
      break;

    find_answer(option == 1 ? is2pow_rec : is2pow);
  }
  return 0;
}
