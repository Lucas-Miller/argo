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
