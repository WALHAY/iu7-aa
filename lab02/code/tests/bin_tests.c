#include "bin.h"
#include <check.h>

START_TEST(test_rec_fail) { ck_assert(!is2pow_rec(10)); }
END_TEST

START_TEST(test_rec_success) { ck_assert(is2pow_rec(16)); }
END_TEST

START_TEST(test_nonrec_fail) { ck_assert(!is2pow(10)); }
END_TEST

START_TEST(test_nonrec_success) { ck_assert(is2pow(16)); }
END_TEST
void add_tests(TCase *c) {
  tcase_add_test(c, test_rec_fail);
  tcase_add_test(c, test_rec_success);
  tcase_add_test(c, test_nonrec_fail);
  tcase_add_test(c, test_nonrec_success);
}
