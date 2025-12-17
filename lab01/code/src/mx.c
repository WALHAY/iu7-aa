#include "errors.h"
#include <mx.h>
#include <stdio.h>

int allocate_matrix(size_t rows, size_t cols, matrix_t *mx) {
  float *data = malloc(rows * cols * sizeof(float));
  float **matrix = malloc(rows * sizeof(float *));
  if (data == NULL || matrix == NULL) {
    return ALLOC_FAILED;
  }

  for (int i = 0; i < rows; ++i) {
    matrix[i] = data + cols * i;
  }

  mx->data = matrix;
  mx->rows = rows;
  mx->cols = cols;
  return SUCCESS;
}

void multiply_matrix(matrix_t *first, matrix_t *second, matrix_t *result) {
  for (int i = 0; i < result->rows; ++i) {
    for (int j = 0; j < result->cols; ++j) {
      int sum = 0;
      for (int k = 0; k < second->rows; ++k) {
        sum += first->data[i][k] * second->data[k][j];
      }
      result->data[i][j] = sum;
    }
  }
}

void winograd_matrix(matrix_t *first, matrix_t *second, matrix_t *result) {
  float mulH[first->rows];
  float mulV[second->cols];

  for (size_t i = 0; i < first->rows; ++i) {
    mulH[i] = first->data[i][0] * first->data[i][1];
    for (size_t j = 1; j < first->cols / 2; ++j) {
      mulH[i] += first->data[i][2 * j - 1] * first->data[i][2 * j];
    }
  }

  for (size_t i = 0; i < second->cols; ++i) {
    mulV[i] = second->data[0][i] * second->data[1][i];
    for (size_t j = 1; j < first->cols / 2; ++j) {
      mulV[i] += second->data[2 * j - 1][i] * second->data[2 * j][i];
    }
  }

  for (size_t i = 0; i < first->rows; ++i) {
    for (size_t j = 0; j < second->cols; ++j) {
      result->data[i][j] = -mulH[i] - mulV[j];
      for (size_t k = 0; k < first->cols / 2; ++k) {
        result->data[i][j] +=
            (first->data[i][2 * k] + second->data[2 * k + 1][j]) *
            (first->data[i][2 * k + 1] + second->data[2 * k][j]);
      }
    }
  }

  if (first->cols % 2 != 0) {
    for (int i = 0; i < first->rows; i++) {
      for (int j = 0; j < second->cols; j++) {
        result->data[i][j] +=
            first->data[i][first->cols - 1] * second->data[first->cols - 1][j];
      }
    }
  }
}

void winograd_matrix_opt(matrix_t *first, matrix_t *second, matrix_t *result) {
  float mulV[second->cols];

  int a = first->rows;
  int c = second->cols;
  int d = first->cols / 2;

  for (size_t i = 0; i < c; ++i) {
    mulV[i] = second->data[0][i] * second->data[1][i];
    for (size_t j = 1; j < d; ++j) {
      mulV[i] += second->data[2 * j - 1][i] * second->data[2 * j][i];
    }
  }

  for (size_t i = 0; i < a; ++i) {
    float mulH = first->data[i][0] * first->data[i][1];
    for (size_t n = 1; n < d; ++n) {
      int tn = 2 * n;
      mulH += first->data[i][tn - 1] + first->data[i][tn];
    }

    for (size_t j = 0; j < c; ++j) {
      result->data[i][j] = -mulH - mulV[j];
      for (size_t k = 0; k < d; ++k) {
        int tk = k * 2;
        result->data[i][j] += (first->data[i][tk] + second->data[tk + 1][j]) *
                              (first->data[i][tk + 1] + second->data[tk][j]);
      }
    }
  }

  if (first->cols % 2 != 0) {
    for (int i = 0; i < first->rows; i++) {
      for (int j = 0; j < second->cols; j++) {
        int fc = first->cols - 1;
        result->data[i][j] += first->data[i][fc] * second->data[fc][j];
      }
    }
  }
}

void read_matrix(matrix_t *matrix) {
  for (size_t i = 0; i < matrix->rows; ++i) {
    printf("Enter %zu line: ", i);

    for (size_t j = 0; j < matrix->cols; ++j) {
      float value = 0;
      scanf("%f", &value);

      matrix->data[i][j] = value;
    }
  }
}

void print_matrix(matrix_t *matrix) {
  if (matrix == NULL) {
    return;
  }

  for (int i = 0; i < matrix->rows; ++i) {
    for (int j = 0; j < matrix->cols; ++j) {
      printf("%f ", matrix->data[i][j]);
    }
    printf("\n");
  }
}

void free_matrix(matrix_t *matrix) {
  if (!matrix)
    return;

  if (!matrix->data) {
    free(matrix->data);
  }
}
