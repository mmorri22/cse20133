/*
 * Final Project Part 1 - Flight Readiness Review
 * POSTED SOLUTION
 *
 * Housekeeping telemetry monitor: reads raw sensor frames, converts and
 * calibrates them, drops frames whose clock went backwards, reports
 * statistics and limit violations, and writes the calibrated frames to a CSV.
 *
 * HOW TO READ THIS SOLUTION
 *   Every change from the starter is marked with its finding number, F-1 to
 *   F-17, in every file. Starter line numbers are given so you can compare.
 *   F-1   hk_monitor.c  report loop read one channel past the end
 *   F-2   stats.c       SQUARE macro replaced by a function
 *   F-3   stats.c, hk_monitor.c   checksum overflow: unsigned math, %u
 *   F-4   frames.c      use-after-free in drop_stale
 *   F-5   io.c          leak: frame taken before the line was checked
 *   F-6   io.c          output fopen never checked
 *   F-7   hk_monitor.c  load_limits inside assert(), removed by -DNDEBUG
 *   F-8   frames.c, io.c, hk.h   static pool of 64 frames replaces malloc
 *   F-9   frames.c      recursion removed
 *   F-10  every file    every loop has a fixed upper bound
 *   F-11  hk_monitor.c, io.c   main shortened to under 75 lines
 *   F-12  every file    c_assert checks with recovery; flight_assert.h included
 *   F-13  hk.h, every file   globals replaced by one hk_state that main owns
 *   F-14  backend.h, Makefile   backend chosen at build time, not run time
 *   F-15  hk.h          #define constants replaced by an enum
 *   F-16  frames.c      pool functions not named "alloc" (Cobra false positive)
 *   F-17  below         deviation D-1 for Cobra's Rule 5 count
 *   Your team's fixes may look different and still be correct, as long as
 *   every test, sanitizer, valgrind, -fanalyzer, and Cobra result is clean.
 *
 * F-17: DEVIATION D-1
 *   Rule:      Power of Ten Rule 5 (Cobra finding P10_5)
 *   Finding:   Cobra reports 0 assertions in every function.
 *   Why:       Cobra's rule set counts only tokens named exactly "assert".
 *              This program uses c_assert, the recovery assertion from
 *              Holzmann's paper, because assert() aborts the program and
 *              disappears under -DNDEBUG (Reading 35-1).
 *   Evidence:  grep -o "c_assert(" *.c | wc -l
 *   Reviewed:  (teammate name)
 */

#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */
#include <stdio.h>
#include <stdlib.h>

#include "hk.h"
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */
/* F-7: <assert.h> is gone; assert() is not used anywhere (Rule 5).
 * F-14: "backend.h" is no longer included here. main does not choose the
 *   backend any more; io.c, the only caller of apply_calibration, includes it.
 *   (Leaving the include here as well would be harmless.)
 * F-14: <string.h> is gone; strcmp was only used to switch backends. */

/* Print the statistics table and the checksum.
 * F-11 (Rule 4): moved out of main, which was 80 lines in the starter. */
static void print_report(const hk_state *hk)
{
	if (!c_assert(hk != NULL)) {
		return;
	}
	if (!c_assert(hk->num_channels > 0 && hk->num_channels <= MAX_CHANNELS)) {
		return;
	}
	fprintf(stdout, "%-10s %9s %9s %9s %9s %10s\n",
		"Channel", "min", "max", "mean", "stddev", "violations");
	/* F-1 (ARR30-C): the starter's loop was c <= num_channels (hk_monitor.c:74),
	 * which printed a fifth, garbage row from past the end of the array. */
	for (int c = 0; c < hk->num_channels; c++) {
		const channel_stats *s = &hk->stats[c];
		fprintf(stdout, "%-10s %9.3f %9.3f %9.3f %9.3f %10d\n",
			hk->ch[c].name, s->min, s->max, s->mean, s->stddev, s->violations);
	}
	fprintf(stdout, "Checksum: %u\n", frame_checksum(hk));	/* F-3: %u for unsigned, not %d */

	/* Warn the operator about any channel that left its limits */
	for (int c = 0; c < hk->num_channels; c++) {
		if (hk->stats[c].violations > 0) {
			fprintf(stderr, "WARNING: %s left its limits %d times\n",
				hk->ch[c].name, hk->stats[c].violations);
		}
	}
}

int main(int argc, char *argv[])
{
	/* F-14 (Rule 9): exactly three arguments. The optional fourth argument
	 * (naive|blas) is gone, because the backend is chosen by the Makefile. */
	if (!c_assert(argv != NULL) || argc != 4) {
		fprintf(stderr, "Usage: %s <frames_file> <limits_file> <output_csv>\n", argv[0]);
		return EXIT_FAILURE;
	}

	/* Calibration matrix from ground testing: corrects small cross-coupling */
	const double cal[MAX_CHANNELS][MAX_CHANNELS] = {
		{  1.000, -0.002,  0.000,  0.000 },
		{ -0.010,  1.000,  0.000,  0.000 },
		{  0.000,  0.000,  1.000,  0.004 },
		{  0.000,  0.000,  0.003,  1.000 }
	};

	/* F-13 (Rule 6): main owns all of the monitor's data, and passes &hk to
	 * every function that needs it. There are no global variables. */
	hk_state hk;
	pool_init(&hk);	/* F-8 (Rule 3): set up the pool of 64 frames once */

	/* F-7 (Rule 5): the starter had assert(load_limits(argv[2]) == 0)
	 * (hk_monitor.c:52). Under -DNDEBUG (make release) the whole assert,
	 * including the call, disappeared, so the limits were never loaded.
	 * The call is NOT inside an assertion here, so it always runs. */
	if (load_limits(argv[2], &hk) != 0) {
		return EXIT_FAILURE;
	}
	if (load_frames(argv[1], &hk, cal) < 0) {
		return EXIT_FAILURE;
	}

	int loaded = count_frames(&hk);
	fprintf(stdout, "Loaded %d frames from %s\n", loaded, argv[1]);
	if (loaded <= 0) {
		fprintf(stderr, "ERROR: no frames to process\n");
		return EXIT_FAILURE;
	}

	drop_stale(&hk);
	int kept = count_frames(&hk);
	fprintf(stdout, "Kept %d frames\n", kept);

	compute_stats(&hk);
	print_report(&hk);

	/* F-6, F-11: writing the CSV moved into write_csv (io.c), which checks fopen */
	if (write_csv(argv[3], &hk) != 0) {
		return EXIT_FAILURE;
	}
	fprintf(stdout, "Wrote %d frames to %s\n", kept, argv[3]);
	/* F-5, F-9: the starter's free_frames(head) is gone. Nothing was taken
	 * from the heap, so no path out of main can leak. */
	return EXIT_SUCCESS;
}
