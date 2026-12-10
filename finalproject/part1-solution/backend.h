#ifndef BACKEND_H
#define BACKEND_H

#include "hk.h"

/* out = cal x in, for the first n channels.
 * F-14 (Rule 9): there is ONE name for this function. The Makefile chooses
 * which file provides it: backend_naive.c (make, make test) or
 * backend_blas.c (make blas). The starter's calibration_fn typedef and the
 * apply_calibration function pointer (hk.h:42-44, hk_monitor.c:29, 39-41)
 * are gone, so the backend is chosen when the program is BUILT, not when it
 * runs. This header is now included only by io.c, the only caller. */
void apply_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		       const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n);

#endif
