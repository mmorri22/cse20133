#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */

#include "backend.h"
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */

/* The reference backend: a plain matrix-vector product.
 * F-14 (Rule 9): renamed from naive_calibration to apply_calibration; the
 *   Makefile links this file for make and make test. */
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
	for (int i = 0; i < n; i++) {
		double sum = 0.0;
		for (int j = 0; j < n; j++) {
			sum += cal[i][j] * in[j];
		}
		out[i] = sum;
	}
}
