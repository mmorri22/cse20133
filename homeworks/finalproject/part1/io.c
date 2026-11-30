#include <stdio.h>
#include <stdlib.h>

#include "hk.h"

/* Read the channel table. Returns 0 on success, -1 on failure. */
int load_limits(const char *filename)
{
	FILE *fp = fopen(filename, "r");
	if (fp == NULL) {
		fprintf(stderr, "ERROR: could not open %s\n", filename);
		return -1;
	}
	if (fscanf(fp, "%d", &num_channels) != 1 || num_channels < 1 || num_channels > MAX_CHANNELS) {
		fprintf(stderr, "ERROR: %s must start with a channel count from 1 to %d\n",
			filename, MAX_CHANNELS);
		fclose(fp);
		return -1;
	}
	for (int c = 0; c < num_channels; c++) {
		channel *chan = &channels[c];
		if (fscanf(fp, "%15s %lf %lf %lf %lf", chan->name, &chan->scale, &chan->offset,
			   &chan->low, &chan->high) != 5) {
			fprintf(stderr, "ERROR: bad channel %d in %s\n", c, filename);
			fclose(fp);
			return -1;
		}
	}
	fclose(fp);
	return 0;
}

/* Read every frame. Returns the number of lines read, or -1 on a bad line. */
int load_frames(const char *filename, const double cal[MAX_CHANNELS][MAX_CHANNELS])
{
	FILE *fp = fopen(filename, "r");
	if (fp == NULL) {
		fprintf(stderr, "ERROR: could not open %s\n", filename);
		return -1;
	}
	char line[LINE_LEN];
	int line_num = 0;
	while (fgets(line, LINE_LEN, fp) != NULL) {
		line_num++;
		if (line[0] == '#' || line[0] == '\n') {
			continue;
		}
		frame *f = frame_alloc();
		if (f == NULL) {
			fprintf(stderr, "ERROR: out of memory\n");
			fclose(fp);
			return -1;
		}
		int got = sscanf(line, "%d %d %d %d %d", &f->time_s,
				 &f->raw[0], &f->raw[1], &f->raw[2], &f->raw[3]);
		if (got != num_channels + 1) {
			fprintf(stderr, "ERROR: bad frame on line %d of %s\n", line_num, filename);
			fclose(fp);
			return -1;
		}
		double units[MAX_CHANNELS] = { 0.0 };
		for (int c = 0; c < num_channels; c++) {
			units[c] = (double)f->raw[c] * channels[c].scale + channels[c].offset;
		}
		apply_calibration(cal, units, f->eng, num_channels);
		append_frame(f);
	}
	fclose(fp);
	return line_num;
}
