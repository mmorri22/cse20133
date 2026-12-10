#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */
#include <cblas.h>

#include "backend.h"
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */

/* The optimized backend: one call to BLAS (Reading 33-2).
 * F-14 (Rule 9): renamed from blas_calibration to apply_calibration; the
 *   Makefile links this file, and OpenBLAS, only for make blas. */
void apply_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		       const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n)
{
	/* F-12 (Rules 5 and 7): check every parameter, and recover by returning */
	if (!c_assert(cal != NULL) || !c_assert(in != NULL) || !c_assert(out != NULL)) {
		return;
	}
	if (!c_assert(n > 0 && n <= MAX_CHANNELS)) {
		return;
	}
	cblas_dgemv(CblasRowMajor, CblasNoTrans, n, n, 1.0, &cal[0][0], MAX_CHANNELS,
		    in, 1, 0.0, out, 1);
}
