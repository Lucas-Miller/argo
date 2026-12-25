#include <argo_core/matrix.h>
#include <string.h>

static bool is_valid_dimension(size_t dimension)
{
	return dimension > 0 && dimension <= MATRIX_MAX_DIM;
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
