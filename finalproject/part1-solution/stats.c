#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */
#include <math.h>

#include "hk.h"
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */

/* F-2 (Rule 8): a function, not a macro. The starter's #define SQUARE(x) x * x
 * (stats.c:6) turned SQUARE(v - mean) into v - mean*v - mean, so the
 * standard deviation was wrong (-nan). A function evaluates its argument
 * once, as one value, and is type checked. */
static inline double square(double x)
{
	return x * x;
}

/* Min, max, mean, standard deviation, and limit violations for each channel.
 * F-13 (Rule 6): reads and writes hk_state instead of globals.
 * F-10 (Rule 2): both list loops are bounded by MAX_FRAMES. */
void compute_stats(hk_state *hk)
{
	if (!c_assert(hk != NULL) || !c_assert(hk->head != NULL)) {
		return;
	}
	for (int c = 0; c < hk->num_channels; c++) {
		channel_stats *s = &hk->stats[c];
		s->min = hk->head->eng[c];
		s->max = hk->head->eng[c];
		s->violations = 0;
		double sum = 0.0;
		int n = 0;
		const frame *f = hk->head;
		for (int i = 0; i < MAX_FRAMES && f != NULL; i++) {
			double v = f->eng[c];
			sum += v;
			s->min = fmin(s->min, v);
			s->max = fmax(s->max, v);
			if (v < hk->ch[c].low || v > hk->ch[c].high) {
				s->violations++;
			}
			n++;
			f = f->next;
		}
		if (!c_assert(n > 0)) {
			return;
		}
		s->mean = sum / (double)n;

		double sq = 0.0;
		f = hk->head;
		for (int i = 0; i < MAX_FRAMES && f != NULL; i++) {
			sq += square(f->eng[c] - s->mean);	/* F-2: was SQUARE(...) */
			f = f->next;
		}
		s->stddev = sqrt(sq / (double)n);
	}
}

/* A simple checksum of every raw count, so the ground can confirm the data.
 * F-3 (INT32-C): the starter used int sum = sum * 31 + raw (stats.c:41-44).
 *   That overflows, and signed overflow is undefined behavior. Unsigned
 *   arithmetic wraps by definition, so sum, 31U, the cast, and the return
 *   type are all unsigned. main prints it with %u (F-3, second half). */
unsigned int frame_checksum(const hk_state *hk)
{
	if (!c_assert(hk != NULL)) {
		return 0U;
	}
	unsigned int sum = 0U;
	const frame *f = hk->head;
	for (int i = 0; i < MAX_FRAMES && f != NULL; i++) {
		for (int c = 0; c < hk->num_channels; c++) {
			sum = sum * 31U + (unsigned int)f->raw[c];
		}
		f = f->next;
	}
	(void)c_assert(f == NULL);	/* stopped by the bound: the list is corrupted */
	return sum;
}
