#include "backend.h"

/* The reference backend: a plain matrix-vector product */
void naive_calibration(const double cal[MAX_CHANNELS][MAX_CHANNELS],
		       const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n)
{
	for (int i = 0; i < n; i++) {
		double sum = 0.0;
		for (int j = 0; j < n; j++) {
			sum += cal[i][j] * in[j];
		}
		out[i] = sum;
	}
}
