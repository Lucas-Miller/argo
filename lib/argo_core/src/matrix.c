#include <argo_core/matrix.h>
#include <string.h>

static bool is_valid_dimension(size_t dimension)
{
	return dimension > 0 && dimension <= MATRIX_MAX_DIM;
}

static bool has_matching_dimension(const Matrix *a, const Matrix *b)
{
	return a->rows == b->rows && a->cols == b->cols;
}

bool matrix_init(Matrix *m, size_t rows, size_t cols)
{

	if (!is_valid_dimension(rows) || !is_valid_dimension(cols)) {
		m->rows = 0;
		m->cols = 0;
		return false;
	}

	m->rows = rows;
	m->cols = cols;
	memset(m->data, 0, rows * cols * sizeof(float));

	return true;
}

bool matrix_add(const Matrix *a, const Matrix *b, Matrix *result)
{
	if (!has_matching_dimension(a, b)) {
		return false;
	}

	result->rows = a->rows;
	result->cols = a->cols;

	for (size_t i = 0; i < a->rows * a->cols; ++i) {
		result->data[i] = a->data[i] + b->data[i];
	}

	return true;
}

bool matrix_subtract(const Matrix *a, const Matrix *b, Matrix *result)
{
	if (!has_matching_dimension(a, b)) {
		return false;
	}

	result->rows = a->rows;
	result->cols = a->cols;

	for (size_t i = 0; i < a->rows * a->cols; ++i) {
		result->data[i] = a->data[i] - b->data[i];
	}

	return true;
}
