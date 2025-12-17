#pragma once

#include <stdlib.h>

typedef struct matrix_t {
  size_t rows;
  size_t cols;
  float **data;
} matrix_t;

int allocate_matrix(size_t rows, size_t cols, matrix_t *matrix);

void multiply_matrix(matrix_t *first, matrix_t *second, matrix_t *result);

void winograd_matrix(matrix_t *first, matrix_t *second, matrix_t *result);

void winograd_matrix_opt(matrix_t *first, matrix_t *second, matrix_t *result);

void read_matrix(matrix_t *matrix);

void print_matrix(matrix_t *matrix);

void free_matrix(matrix_t *matrix);
