/*
 * Final Project Part 1 - Flight Readiness Review
 *
 * Housekeeping telemetry monitor: reads raw sensor frames, converts and
 * calibrates them, drops frames whose clock went backwards, reports
 * statistics and limit violations, and writes the calibrated frames to a CSV.
 *
 * This is ground software that a team now wants to fly. It compiles with
 * every course flag, and it usually prints the right answer. Your team's job
 * is to find out what is wrong with it, and to bring it to flight standards.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "hk.h"
#include "backend.h"

/* The monitor's data, shared by every file */
frame *head = NULL;
frame *tail = NULL;
int num_channels = 0;
channel channels[MAX_CHANNELS];
channel_stats stats[MAX_CHANNELS];

/* The backend used for calibration. main may switch it to BLAS. */
calibration_fn apply_calibration = naive_calibration;

int main(int argc, char *argv[])
{
	if (argc != 4 && argc != 5) {
		fprintf(stderr, "Usage: %s <frames_file> <limits_file> <output_csv> [naive|blas]\n", argv[0]);
		return EXIT_FAILURE;
	}

	/* Choose the calibration backend at run time */
	if (argc == 5 && strcmp(argv[4], "blas") == 0) {
		apply_calibration = blas_calibration;
	}

	/* Calibration matrix from ground testing: corrects small cross-coupling */
	const double cal[MAX_CHANNELS][MAX_CHANNELS] = {
		{  1.000, -0.002,  0.000,  0.000 },
		{ -0.010,  1.000,  0.000,  0.000 },
		{  0.000,  0.000,  1.000,  0.004 },
		{  0.000,  0.000,  0.003,  1.000 }
	};

	/* Load the channel table, and stop the program if loading fails */
	assert(load_limits(argv[2]) == 0);

	if (load_frames(argv[1], cal) < 0) {
		return EXIT_FAILURE;
	}

	int loaded = count_frames(head);
	fprintf(stdout, "Loaded %d frames from %s\n", loaded, argv[1]);
	if (loaded <= 0) {
		fprintf(stderr, "ERROR: no frames to process\n");
		return EXIT_FAILURE;
	}

	drop_stale();
	int kept = count_frames(head);
	fprintf(stdout, "Kept %d frames\n", kept);

	compute_stats();

	/* Print the statistics table */
	fprintf(stdout, "%-10s %9s %9s %9s %9s %10s\n",
		"Channel", "min", "max", "mean", "stddev", "violations");
	for (int c = 0; c <= num_channels; c++) {
		fprintf(stdout, "%-10s %9.3f %9.3f %9.3f %9.3f %10d\n",
			channels[c].name, stats[c].min, stats[c].max,
			stats[c].mean, stats[c].stddev, stats[c].violations);
	}

	/* Print the checksum */
	int checksum = frame_checksum();
	fprintf(stdout, "Checksum: %d\n", checksum);

	/* Warn the operator about any channel that left its limits */
	for (int c = 0; c < num_channels; c++) {
		if (stats[c].violations > 0) {
			fprintf(stderr, "WARNING: %s left its limits %d times\n",
				channels[c].name, stats[c].violations);
		}
	}

	/* Write every kept frame to the CSV file */
	FILE *out = fopen(argv[3], "w");
	fprintf(out, "time_s");
	for (int c = 0; c < num_channels; c++) {
		fprintf(out, ",%s", channels[c].name);
	}
	fprintf(out, "\n");
	for (const frame *f = head; f != NULL; f = f->next) {
		fprintf(out, "%d", f->time_s);
		for (int c = 0; c < num_channels; c++) {
			fprintf(out, ",%.4f", f->eng[c]);
		}
		fprintf(out, "\n");
	}
	fclose(out);
	fprintf(stdout, "Wrote %d frames to %s\n", kept, argv[3]);

	free_frames(head);
	return EXIT_SUCCESS;
}
