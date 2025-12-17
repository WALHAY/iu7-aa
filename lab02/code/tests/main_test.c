#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#define REPORT_FILENAME "check-report.json"
#define REPORT_FILENAME_ERROR "Failed to write report file"

extern void add_tests(TCase *c);

Suite *function_suite(void) {
  Suite *suite = suite_create("Suite");
  TCase *tcase = tcase_create("TCase");
  suite_add_tcase(suite, tcase);

  add_tests(tcase);
  return suite;
}

void genereate_json_report(SRunner *runner) {
  FILE *file = fopen(REPORT_FILENAME, "w");
  if (!file) {
    perror(REPORT_FILENAME_ERROR);
    return;
  }

  int total = srunner_ntests_run(runner);
  int failed = srunner_ntests_failed(runner);
  int passed = total - failed;
  fprintf(file,
          "{\n"
          "\t\"total\": %d,\n"
          "\t\"passed\": %d,\n"
          "\t\"failed\": %d\n"
          "}\n",
          total, passed, failed);
}

int main(void) {
  Suite *s = function_suite();
  SRunner *runner = srunner_create(s);

  srunner_run_all(runner, CK_NORMAL);

  genereate_json_report(runner);

  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
