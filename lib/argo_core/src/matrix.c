#include <argo_core/matrix.h>
#include <string.h>
#include <assert.h>
#include <math.h>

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

static bool is_square(const Matrix *m)
{
	return m->rows == m->cols;
}

static void scale_row(Matrix *m, size_t row, float factor)
{
	for (size_t col = 0; col < m->cols; ++col) {
		float value = matrix_get(m, row, col);
		value *= factor;
		matrix_set(m, row, col, value);
	}
}

static void subtract_scaled_row(Matrix *m, size_t target_row, size_t source_row, float factor)
{
	for (size_t col = 0; col < m->cols; ++col) {
		float target_row_value = matrix_get(m, target_row, col);
		float source_row_value = matrix_get(m, source_row, col);
		float value = target_row_value - factor * source_row_value;
		matrix_set(m, target_row, col, value);
	}
}

static void swap_rows(Matrix *m, size_t row_a, size_t row_b)
{
	for (size_t col = 0; col < m->cols; ++col) {
		float saved = matrix_get(m, row_a, col);
		matrix_set(m, row_a, col, matrix_get(m, row_b, col));
		matrix_set(m, row_b, col, saved);
	}
}

#define NEAR_ZERO 1e-6f

static size_t find_row_with_largest_value(const Matrix *m, size_t diagonal)
{
	size_t best_row = diagonal;

	for (size_t row = diagonal + 1; row < m->rows; ++row) {
		if (fabsf(matrix_get(m, row, diagonal)) >
		    fabsf(matrix_get(m, best_row, diagonal))) {
			best_row = row;
		}
	}

	return best_row;
}

static void move_largest_value_to_diagonal(Matrix *work, Matrix *inverse, size_t diagonal)
{
	size_t best_row = find_row_with_largest_value(work, diagonal);

	swap_rows(work, diagonal, best_row);
	swap_rows(inverse, diagonal, best_row);
}

static bool is_diagonal_nonzero(const Matrix *work, size_t diagonal)
{
	return fabsf(matrix_get(work, diagonal, diagonal)) >= NEAR_ZERO;
}

static void make_diagonal_one(Matrix *work, Matrix *inverse, size_t diagonal)
{
	float scale = 1.0f / matrix_get(work, diagonal, diagonal);

	scale_row(work, diagonal, scale);
	scale_row(inverse, diagonal, scale);
}

static void make_rest_of_column_zero(Matrix *work, Matrix *inverse, size_t diagonal)
{
	for (size_t row = 0; row < work->rows; ++row) {
		if (row == diagonal) {
			continue;
		}

		float factor = matrix_get(work, row, diagonal);
		subtract_scaled_row(work, row, diagonal, factor);
		subtract_scaled_row(inverse, row, diagonal, factor);
	}
}

bool matrix_inverse(const Matrix *a, Matrix *result)
{
	if (!is_square(a)) {
		return false;
	}

	Matrix work = *a;
	Matrix inverse;

	if (!matrix_init_identity(&inverse, a->rows)) {
		return false;
	}

	/* Turn work matrix into the identity, one column at a time. Doing the same row
	 * operations to the inverse matrix turns it into the inverse of matrix A
	 * (This is called Gauss-Jordan elimination).
	 * https://online.stat.psu.edu/statprogram/reviews/matrix-algebra/gauss-jordan-elimination
	 *
	 *   start      column 0    column 1    column 2
	 *   ? ? ?      1 ? ?       1 0 ?       1 0 0
	 *   ? ? ?      0 ? ?       0 1 ?       0 1 0
	 *   ? ? ?      0 ? ?       0 0 ?       0 0 1
	 */
	for (size_t diagonal = 0; diagonal < work.rows; ++diagonal) {
		move_largest_value_to_diagonal(&work, &inverse, diagonal);

		if (!is_diagonal_nonzero(&work, diagonal)) {
			return false;
		}

		make_diagonal_one(&work, &inverse, diagonal);
		make_rest_of_column_zero(&work, &inverse, diagonal);
	}

	*result = inverse;

	return true;
}
