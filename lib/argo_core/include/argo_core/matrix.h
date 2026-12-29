#ifndef ARGO_CORE_MATRIX_H
#define ARGO_CORE_MATRIX_H

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

enum {
	MATRIX_MAX_DIM = 6,
	MATRIX_MAX_ELEMENTS = MATRIX_MAX_DIM * MATRIX_MAX_DIM
};

typedef struct {
	size_t rows;
	size_t cols;
	float data[MATRIX_MAX_ELEMENTS];
} Matrix;

bool matrix_init(Matrix *m, size_t rows, size_t cols);

/* Returns false and leaves result untouched if a and b differ in shape. */
bool matrix_add(const Matrix *a, const Matrix *b, Matrix *result);

bool matrix_subtract(const Matrix *a, const Matrix *b, Matrix *result);

float matrix_get(const Matrix *m, size_t row, size_t col);

void matrix_set(Matrix *m, size_t row, size_t col, float value);

bool matrix_transpose(const Matrix *m, Matrix *result);

bool matrix_init_identity(Matrix *m, size_t size);

bool matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result);

bool matrix_inverse(const Matrix *a, Matrix *result);

#endif
