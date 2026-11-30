#ifndef BACKEND_H
#define BACKEND_H

#include "hk.h"

/* Two ways to compute out = cal x in, for the first n channels */
void naive_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		       const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n);
void blas_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		      const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n);

#endif
