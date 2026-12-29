#include <zephyr/ztest.h>
#include <argo_core/matrix.h>
#include <string.h>

ZTEST_SUITE(matrix, NULL, NULL, NULL, NULL, NULL);

ZTEST(matrix, test_init_sets_dimensions)
{
	Matrix m;

	bool succeeded = matrix_init(&m, 2, 3);

	zassert_true(succeeded, "2x3 should be a valid matrix size.");

	zassert_equal(m.rows, 2, "rows should be 2");
	zassert_equal(m.cols, 3, "cols should be 3");
}

ZTEST(matrix, test_init_rejects_0_rows)
{
	Matrix m;

	bool succeeded = matrix_init(&m, 0, 3);

	zassert_false(succeeded, "0x3 should not be a valid matrix size because of 0 rows.");
}

ZTEST(matrix, test_init_rejects_0_cols)
{
	Matrix m;

	bool succeeded = matrix_init(&m, 3, 0);

	zassert_false(succeeded, "3x0 should not be a valid matrix size because of 0 cols.");
}

ZTEST(matrix, test_init_rejects_too_many_rows)
{
	Matrix m;

	bool succeeded = matrix_init(&m, MATRIX_MAX_DIM + 1, 3);

	zassert_false(succeeded,
		      "(MATRIX_MAX_DIM + 1)x3 should not be a valid matrix size, too many rows.");
}

ZTEST(matrix, test_init_rejects_too_many_cols)
{
	Matrix m;

	bool succeeded = matrix_init(&m, 2, MATRIX_MAX_DIM + 1);

	zassert_false(succeeded,
		      "2x(MATRIX_MAX_DIM + 1) should not be a valid matrix size, too many cols.");
}

ZTEST(matrix, test_init_accepts_max_dimension)
{
	Matrix m;

	bool succeeded = matrix_init(&m, MATRIX_MAX_DIM, MATRIX_MAX_DIM);

	zassert_true(succeeded, "Max size should be valid.");
}

ZTEST(matrix, test_rejected_init_zeros_matrix)
{
	Matrix m;

	memset(&m, 0xFF, sizeof(m));

	bool succeeded = matrix_init(&m, 0, 3);

	zassert_false(succeeded, "0x3 should not be a valid matrix size because of 0 rows.");

	zassert_equal(m.rows, 0, "Rows should be zerod after reject");

	zassert_equal(m.cols, 0, "Cols should be zerod after reject");
}

ZTEST(matrix, test_successful_init_zeros_data)
{
	Matrix m;

	memset(&m, 0xFF, sizeof(m));

	bool succeeded = matrix_init(&m, 2, 3);

	bool non_zero_found = false;
	for (int i = 0; i < m.rows * m.cols; ++i) {
		if (m.data[i] != 0.0f) {
			non_zero_found = true;
			break;
		}
	}

	zassert_true(succeeded, "2x3 should be a valid matrix size.");
	zassert_false(non_zero_found, "Matrix data was not zerod out.");
}

static void fill_matrix(Matrix *m, size_t rows, size_t cols, const float *values)
{
	zassert_true(matrix_init(m, rows, cols), "%zux%zu is not a valid test matrix size", rows,
		     cols);
	memcpy(m->data, values, rows * cols * sizeof(float));
}

static void assert_matrix_equals(const Matrix *actual, size_t rows, size_t cols,
				 const float *expected)
{
	zassert_equal(actual->rows, rows, "expected %zu rows, got %zu", rows, actual->rows);
	zassert_equal(actual->cols, cols, "expected %zu cols, got %zu", cols, actual->cols);

	for (size_t i = 0; i < rows * cols; ++i) {
		zassert_equal(actual->data[i], expected[i], "wrong value at index %zu", i);
	}
}

ZTEST(matrix, test_add_sums_each_element)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 2, 3, values_two);

	bool succeeded = matrix_add(&m_one, &m_two, &m_result);

	zassert_true(succeeded, "matrix_add failed.");

	const float expected[] = {11.0f, 22.0f, 33.0f, 44.0f, 55.0f, 66.0f};

	assert_matrix_equals(&m_result, 2, 3, expected);
}

ZTEST(matrix, test_add_rejects_mismatched_rows)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	matrix_init(&m_one, 2, 2);
	matrix_init(&m_two, 3, 2);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_add(&m_one, &m_two, &m_result);

	zassert_false(succeeded, "should reject mismatched rows.");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_add_rejects_mismatched_cols)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	matrix_init(&m_one, 2, 2);
	matrix_init(&m_two, 2, 3);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_add(&m_one, &m_two, &m_result);

	zassert_false(succeeded, "should reject mismatched cols.");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_add_allows_result_to_be_an_input)
{
	Matrix m_one;
	Matrix m_two;

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 2, 3, values_two);

	bool succeeded = matrix_add(&m_one, &m_two, &m_one);

	zassert_true(succeeded, "matrix_add failed.");

	const float expected[] = {11.0f, 22.0f, 33.0f, 44.0f, 55.0f, 66.0f};

	assert_matrix_equals(&m_one, 2, 3, expected);
}

ZTEST(matrix, test_subtract_diffs_each_element)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 2, 3, values_two);

	bool succeeded = matrix_subtract(&m_one, &m_two, &m_result);

	zassert_true(succeeded, "matrix_subtract failed.");

	const float expected[] = {-9.0f, -18.0f, -27.0f, -36.0f, -45.0f, -54.0f};

	assert_matrix_equals(&m_result, 2, 3, expected);
}

ZTEST(matrix, test_subtract_rejects_mismatched_rows)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	matrix_init(&m_one, 2, 2);
	matrix_init(&m_two, 3, 2);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_subtract(&m_one, &m_two, &m_result);

	zassert_false(succeeded, "should reject mismatched rows.");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_subtract_rejects_mismatched_cols)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	matrix_init(&m_one, 2, 2);
	matrix_init(&m_two, 2, 3);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_subtract(&m_one, &m_two, &m_result);

	zassert_false(succeeded, "should reject mismatched cols.");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_subtract_allows_result_to_be_an_input)
{
	Matrix m_one;
	Matrix m_two;

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 2, 3, values_two);

	bool succeeded = matrix_subtract(&m_one, &m_two, &m_two);

	zassert_true(succeeded, "matrix_subtract failed.");

	const float expected[] = {-9.0f, -18.0f, -27.0f, -36.0f, -45.0f, -54.0f};

	assert_matrix_equals(&m_two, 2, 3, expected);
}

ZTEST(matrix, test_get_returns_element_at_row_and_col)
{
	Matrix m;

	const float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};

	fill_matrix(&m, 2, 3, values);

	float value = matrix_get(&m, 1, 1);

	zassert_equal(value, 5.0f, "(1, 1) should be 5");

	value = matrix_get(&m, 0, 2);

	zassert_equal(value, 3.0f, "(0, 2) should be 3");

	value = matrix_get(&m, 1, 0);

	zassert_equal(value, 4.0f, "(1, 0) should be 4");
}

ZTEST(matrix, test_set_assigns_value_at_row_and_col)
{
	Matrix m;

	matrix_init(&m, 2, 3);

	matrix_set(&m, 1, 2, 7.0f);

	const float expected[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 7.0f};

	assert_matrix_equals(&m, 2, 3, expected);
}

ZTEST(matrix, test_transpose_swaps_rows_and_cols)
{

	Matrix m;
	Matrix m_result;

	const float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float expected[] = {1.0f, 4.0f, 2.0f, 5.0f, 3.0f, 6.0f};

	fill_matrix(&m, 2, 3, values);
	memset(&m_result, 0xFF, sizeof(m_result));

	bool succeeded = matrix_transpose(&m, &m_result);

	zassert_true(succeeded, "transpose should succeed");
	assert_matrix_equals(&m_result, 3, 2, expected);
}

ZTEST(matrix, test_transpose_twice_returns_original)
{
	Matrix m;
	Matrix m_transposed;
	Matrix m_result;

	const float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};

	fill_matrix(&m, 2, 3, values);

	zassert_true(matrix_transpose(&m, &m_transposed), "first transpose should succeed");
	zassert_true(matrix_transpose(&m_transposed, &m_result), "second transpose should succeed");

	assert_matrix_equals(&m_result, 2, 3, values);
}

ZTEST(matrix, test_transpose_allows_result_to_be_the_input)
{
	Matrix m;

	const float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float expected[] = {1.0f, 4.0f, 2.0f, 5.0f, 3.0f, 6.0f};

	fill_matrix(&m, 2, 3, values);

	bool succeeded = matrix_transpose(&m, &m);

	zassert_true(succeeded, "transpose should succeed");
	assert_matrix_equals(&m, 3, 2, expected);
}

ZTEST(matrix, test_init_identity_sets_ones_on_diagonal)
{
	Matrix m;

	memset(&m, 0xFF, sizeof(m));

	const float expected[] = {
		1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
	};

	bool succeeded = matrix_init_identity(&m, 3);

	zassert_true(succeeded, "identity init should succeed");
	assert_matrix_equals(&m, 3, 3, expected);
}

ZTEST(matrix, test_init_identity_rejects_invalid_size)
{
	Matrix m;

	memset(&m, 0xFF, sizeof(m));

	bool succeeded = matrix_init_identity(&m, 0);

	zassert_false(succeeded, "identity init with size 0 should fail");

	succeeded = matrix_init_identity(&m, MATRIX_MAX_DIM + 1);

	zassert_false(succeeded, "identity init with size MATRIX_MAX_DIM + 1 should fail");
}

ZTEST(matrix, test_multiply_computes_row_by_column_sums)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 3, 2, values_two);

	bool succeeded = matrix_multiply(&m_one, &m_two, &m_result);

	zassert_true(succeeded, "matrix_multiply failed.");

	const float expected[] = {58.0f, 64.0f, 139.0f, 154.0f};

	assert_matrix_equals(&m_result, 2, 2, expected);
}

ZTEST(matrix, test_multiply_rejects_incompatible_shapes)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
	const float values_two[] = {7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f};

	fill_matrix(&m_one, 2, 3, values_one);
	fill_matrix(&m_two, 2, 3, values_two);

	Matrix before = m_result;

	bool succeeded = matrix_multiply(&m_one, &m_two, &m_result);

	zassert_false(succeeded, "matrix_multiply should fail due to mismatched dimensions.");

	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_multiply_by_identity_returns_original)
{
	Matrix m_one;
	Matrix m_two;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};

	fill_matrix(&m_one, 2, 3, values);

	bool identity_created = matrix_init_identity(&m_two, 3);
	zassert_true(identity_created, "matrix_init_identity failed.");

	bool succeeded = matrix_multiply(&m_one, &m_two, &m_result);
	zassert_true(succeeded, "matrix_multiply failed.");

	assert_matrix_equals(&m_result, 2, 3, values);
}

ZTEST(matrix, test_multiply_allows_result_to_be_an_input)
{
	Matrix m_one;
	Matrix m_two;

	const float values_one[] = {1.0f, 2.0f, 3.0f, 4.0f};
	const float values_two[] = {5.0f, 6.0f, 7.0f, 8.0f};

	fill_matrix(&m_one, 2, 2, values_one);
	fill_matrix(&m_two, 2, 2, values_two);

	bool succeeded = matrix_multiply(&m_one, &m_two, &m_one);

	zassert_true(succeeded, "matrix_multiply failed.");

	const float expected[] = {19.0f, 22.0f, 43.0f, 50.0f};

	assert_matrix_equals(&m_one, 2, 2, expected);
}

// Division leaves tiny rounding errors so assert_matrix_equals will be too strict
// so we use assert_matrix_near instead
static void assert_matrix_near(const Matrix *actual, size_t rows, size_t cols,
			       const float *expected)
{
	zassert_equal(actual->rows, rows, "expected %zu rows, got %zu", rows, actual->rows);
	zassert_equal(actual->cols, cols, "expected %zu cols, got %zu", cols, actual->cols);

	for (size_t i = 0; i < rows * cols; ++i) {
		zassert_within(actual->data[i], expected[i], 1e-4f, "wrong value at index %zu", i);
	}
}

ZTEST(matrix, test_inverse_of_known_matrix)
{
	Matrix m_one;
	Matrix m_result;

	memset(&m_result, 0xFF, sizeof(m_result));

	const float values[] = {2.0f, 1.0f, 5.0f, 3.0f};

	fill_matrix(&m_one, 2, 2, values);

	bool succeeded = matrix_inverse(&m_one, &m_result);

	zassert_true(succeeded, "inverse should succeed");

	const float expected[] = {3.0f, -1.0f, -5.0f, 2.0f};

	assert_matrix_near(&m_result, 2, 2, expected);
}

ZTEST(matrix, test_inverse_handles_zero_pivot)
{
	Matrix m;
	Matrix m_result;

	const float values[] = {0.0f, 1.0f, 1.0f, 0.0f};

	fill_matrix(&m, 2, 2, values);
	memset(&m_result, 0xFF, sizeof(m_result));

	bool succeeded = matrix_inverse(&m, &m_result);

	zassert_true(succeeded, "inverse should succeed");
	assert_matrix_near(&m_result, 2, 2, values);
}

ZTEST(matrix, test_inverse_rejects_singular_matrix)
{
	Matrix m;
	Matrix m_result;

	const float values[] = {1.0f, 2.0f, 2.0f, 4.0f};

	fill_matrix(&m, 2, 2, values);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_inverse(&m, &m_result);

	zassert_false(succeeded, "should reject a singular matrix");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_inverse_rejects_non_square_matrix)
{
	Matrix m;
	Matrix m_result;

	matrix_init(&m, 2, 3);
	memset(&m_result, 0xFF, sizeof(m_result));

	Matrix before = m_result;

	bool succeeded = matrix_inverse(&m, &m_result);

	zassert_false(succeeded, "should reject a non-square matrix");
	zassert_mem_equal(&m_result, &before, sizeof(before), "result should be untouched");
}

ZTEST(matrix, test_inverse_allows_result_to_be_the_input)
{
	Matrix m;

	const float values[] = {2.0f, 1.0f, 5.0f, 3.0f};
	const float expected[] = {3.0f, -1.0f, -5.0f, 2.0f};

	fill_matrix(&m, 2, 2, values);

	bool succeeded = matrix_inverse(&m, &m);

	zassert_true(succeeded, "inverse should succeed");
	assert_matrix_near(&m, 2, 2, expected);
}
