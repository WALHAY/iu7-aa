#include <check.h>
#include <stdio.h>
#include <stdlib.h>

extern void add_multiplication_tests(TCase *c);

Suite *matrix_suite(void) {
  Suite *s = suite_create("Matrix");
  TCase *multiplication = tcase_create("Multiplication");
  suite_add_tcase(s, multiplication);

  add_multiplication_tests(multiplication);
  return s;
}

int main(void) {
  Suite *s = matrix_suite();
  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
