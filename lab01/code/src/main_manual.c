#include <errors.h>
#include <mx.h>
#include <stdio.h>

int main(int argc, char **argv) {
  int error = SUCCESS;

  size_t cols_a, cols_b;
  size_t rows_a, rows_b;
  matrix_t a, b;
  printf("Enter first matrix dimensions:\n");
  int read = scanf("%zu%zu", &rows_a, &cols_a);
  if (read != 2) {
    printf("Error code: 1");
    return 1;
  }

  printf("Enter second matrix dimensions:\n");
  read = scanf("%zu%zu", &rows_b, &cols_b);
  if (read != 2) {
    printf("Error code: 1");
    return 1;
  }

  if (cols_a != rows_b) {
    return WRONG_MX_DIMENSION;
  }

  allocate_matrix(rows_a, cols_a, &a);
  read_matrix(&a);

  allocate_matrix(rows_b, cols_b, &b);
  read_matrix(&b);

  matrix_t res, res_wino, res_wino_opt;
  allocate_matrix(rows_a, cols_b, &res);
  allocate_matrix(rows_a, cols_b, &res_wino);
  allocate_matrix(rows_a, cols_b, &res_wino_opt);

  multiply_matrix(&a, &b, &res);
  winograd_matrix(&a, &b, &res_wino);
  winograd_matrix_opt(&a, &b, &res_wino_opt);

  printf("\nStandard result:\n");
  print_matrix(&res);
  printf("\nWinograd result:\n");
  print_matrix(&res_wino);
  printf("\nOptimized Winograd result:\n");
  print_matrix(&res_wino_opt);

  free_matrix(&a);
  free_matrix(&b);
  free_matrix(&res);
  free_matrix(&res_wino);
  free_matrix(&res_wino_opt);
  return error;
}
