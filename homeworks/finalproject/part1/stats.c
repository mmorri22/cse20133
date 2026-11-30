#include <stddef.h>
#include <math.h>

#include "hk.h"

#define SQUARE(x) x * x

/* Min, max, mean, standard deviation, and limit violations for each channel */
void compute_stats(void)
{
	for (int c = 0; c < num_channels; c++) {
		channel_stats *s = &stats[c];
		s->min = head->eng[c];
		s->max = head->eng[c];
		s->violations = 0;
		double sum = 0.0;
		int n = 0;
		for (const frame *f = head; f != NULL; f = f->next) {
			double v = f->eng[c];
			sum += v;
			s->min = fmin(s->min, v);
			s->max = fmax(s->max, v);
			if (v < channels[c].low || v > channels[c].high) {
				s->violations++;
			}
			n++;
		}
		s->mean = sum / (double)n;

		double sq = 0.0;
		for (const frame *f = head; f != NULL; f = f->next) {
			sq += SQUARE(f->eng[c] - s->mean);
		}
		s->stddev = sqrt(sq / (double)n);
	}
}

/* A simple checksum of every raw count, so the ground can confirm the data */
int frame_checksum(void)
{
	int sum = 0;
	for (const frame *f = head; f != NULL; f = f->next) {
		for (int c = 0; c < num_channels; c++) {
			sum = sum * 31 + f->raw[c];
		}
	}
	return sum;
}
