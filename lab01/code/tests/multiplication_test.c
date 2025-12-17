#include "mx.h"
#include <check.h>

START_TEST(test_standard_multiplication) {
  matrix_t a, b, c;
  allocate_matrix(2, 2, &a);
  allocate_matrix(2, 2, &b);
  allocate_matrix(2, 2, &c);

  float first[] = {1, 2, 3, 4};
  memcpy(a.data[0], first, sizeof(first));
  float second[] = {5, 6, 7, 8};
  memcpy(b.data[0], second, sizeof(second));
  multiply_matrix(&a, &b, &c);

  float expected[] = {19, 22, 43, 50};

  for (size_t i = 0; i < 4; ++i) {
    ck_assert_float_eq(*(c.data[0] + i), expected[i]);
  }

  free_matrix(&a);
  free_matrix(&b);
  free_matrix(&c);
}
END_TEST

START_TEST(test_winograd_multiplication) {
  matrix_t a, b, c;
  allocate_matrix(2, 2, &a);
  allocate_matrix(2, 2, &b);
  allocate_matrix(2, 2, &c);

  float first[] = {1, 2, 3, 4};
  memcpy(a.data[0], first, sizeof(first));
  float second[] = {5, 6, 7, 8};
  memcpy(b.data[0], second, sizeof(second));
  winograd_matrix(&a, &b, &c);

  float expected[] = {19, 22, 43, 50};

  for (size_t i = 0; i < 4; ++i) {
    ck_assert_float_eq(*(c.data[0] + i), expected[i]);
  }

  free_matrix(&a);
  free_matrix(&b);
  free_matrix(&c);
}
END_TEST

START_TEST(test_winograd_optimized_multiplication) {
  matrix_t a, b, c;
  allocate_matrix(2, 2, &a);
  allocate_matrix(2, 2, &b);
  allocate_matrix(2, 2, &c);

  float first[] = {1, 2, 3, 4};
  memcpy(a.data[0], first, sizeof(first));
  float second[] = {5, 6, 7, 8};
  memcpy(b.data[0], second, sizeof(second));
  winograd_matrix_opt(&a, &b, &c);

  float expected[] = {19, 22, 43, 50};

  for (size_t i = 0; i < 4; ++i) {
    ck_assert_float_eq(*(c.data[0] + i), expected[i]);
  }

  free_matrix(&a);
  free_matrix(&b);
  free_matrix(&c);
}
END_TEST

void add_multiplication_tests(TCase *c) {
  tcase_add_test(c, test_standard_multiplication);
  tcase_add_test(c, test_winograd_multiplication);
  tcase_add_test(c, test_winograd_optimized_multiplication);
}
