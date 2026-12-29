#include <argo_core/matrix.h>
#include <string.h>
#include <assert.h>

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

static size_t element_index(const Matrix *m, size_t row, size_t col)
{
	assert(row < m->rows);
	assert(col < m->cols);

	return row * m->cols + col;
}

float matrix_get(const Matrix *m, size_t row, size_t col)
{
	return m->data[element_index(m, row, col)];
}

void matrix_set(Matrix *m, size_t row, size_t col, float value)
{
	m->data[element_index(m, row, col)] = value;
}

bool matrix_transpose(const Matrix *m, Matrix *result)
{
	Matrix local;
	bool init_successful = matrix_init(&local, m->cols, m->rows);

	if (!init_successful) {
		return false;
	}

	for (size_t row = 0; row < m->rows; ++row) {
		for (size_t col = 0; col < m->cols; ++col) {
			float value = matrix_get(m, row, col);
			matrix_set(&local, col, row, value);
		}
	}

	*result = local;

	return true;
}

bool matrix_init_identity(Matrix *m, size_t size)
{
	bool init_successful = matrix_init(m, size, size);

	if (!init_successful) {
		return false;
	}

	for (size_t i = 0; i < size; ++i) {
		matrix_set(m, i, i, 1.0f);
	}

	return true;
}

static bool can_multiply(const Matrix *a, const Matrix *b)
{
	return a->cols == b->rows;
}

bool matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result)
{
	if (!can_multiply(a, b)) {
		return false;
	}

	Matrix local;

	bool init_successful = matrix_init(&local, a->rows, b->cols);

	if (!init_successful) {
		return false;
	}

	for (size_t row = 0; row < local.rows; ++row) {
		for (size_t col = 0; col < local.cols; ++col) {
			float sum = 0.0f;

			for (size_t k = 0; k < a->cols; ++k) {
				sum += matrix_get(a, row, k) * matrix_get(b, k, col);
			}

			matrix_set(&local, row, col, sum);
		}
	}

	*result = local;

	return true;
}
