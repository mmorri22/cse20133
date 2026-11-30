#include <cblas.h>

#include "backend.h"

/* The optimized backend: one BLAS call. cblas_dgemv is the matrix-VECTOR
 * version of the cblas_dgemm you used in Homework 9. */
void blas_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		      const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n)
{
	cblas_dgemv(CblasRowMajor, CblasNoTrans, n, n, 1.0, &cal[0][0], MAX_CHANNELS,
		    in, 1, 0.0, out, 1);
}
