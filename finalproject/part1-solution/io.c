#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */
#include <stdio.h>
#include <stdlib.h>

#include "hk.h"
#include "backend.h"	/* F-14: moved here from hk_monitor.c; io.c is the only caller of apply_calibration */
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */

/* Read the channel table. Returns 0 on success, -1 on failure.
 * F-13 (Rule 6): fills hk_state instead of the globals num_channels and channels.
 * F-7 (Rule 5): main calls this outside any assertion, so it runs in every build. */
int load_limits(const char *filename, hk_state *hk)
{
	if (!c_assert(filename != NULL) || !c_assert(hk != NULL)) {
		return -1;
	}
	FILE *fp = fopen(filename, "r");
	if (fp == NULL) {
		fprintf(stderr, "ERROR: could not open %s\n", filename);
		return -1;
	}
	int n = 0;
	if (fscanf(fp, "%d", &n) != 1 || n < 1 || n > MAX_CHANNELS) {
		fprintf(stderr, "ERROR: %s must start with a channel count from 1 to %d\n",
			filename, MAX_CHANNELS);
		(void)fclose(fp);
		return -1;
	}
	for (int c = 0; c < n; c++) {
		channel *ch = &hk->ch[c];
		if (fscanf(fp, "%15s %lf %lf %lf %lf", ch->name, &ch->scale, &ch->offset,
			   &ch->low, &ch->high) != 5) {
			fprintf(stderr, "ERROR: bad channel %d in %s\n", c, filename);
			(void)fclose(fp);
			return -1;
		}
	}
	hk->num_channels = n;
	(void)fclose(fp);
	return 0;
}

/* Parse one line into f. Returns 1 for a frame, 0 for a comment or blank, -1 if bad.
 * F-5: new helper, so a line is checked BEFORE any frame is taken from the pool. */
static int parse_line(const char *line, int num_channels, frame *f)
{
	if (!c_assert(line != NULL) || !c_assert(f != NULL)) {
		return -1;
	}
	if (line[0] == '#' || line[0] == '\n') {
		return 0;
	}
	int got = sscanf(line, "%d %d %d %d %d", &f->time_s,
			 &f->raw[0], &f->raw[1], &f->raw[2], &f->raw[3]);
	return (got == num_channels + 1) ? 1 : -1;
}

/* Convert raw counts to engineering units, then calibrate.
 * F-14 (Rule 9): calls apply_calibration directly; the starter called it
 *   through a function pointer chosen at run time. */
static void convert_frame(const hk_state *hk, frame *f,
			  const double cal[MAX_CHANNELS][MAX_CHANNELS])
{
	if (!c_assert(hk != NULL) || !c_assert(f != NULL) || !c_assert(cal != NULL)) {
		return;
	}
	double units[MAX_CHANNELS] = { 0.0 };
	for (int c = 0; c < hk->num_channels; c++) {
		units[c] = (double)f->raw[c] * hk->ch[c].scale + hk->ch[c].offset;
	}
	apply_calibration(cal, units, f->eng, hk->num_channels);
}

/* Read every frame. Returns the number of lines read, or -1 on a bad line.
 * F-5 (MEM31-C, Rule 3): the starter allocated a frame BEFORE parsing the line
 *   and never freed it when the line was bad (io.c:48-59). Here the line is
 *   parsed into a local scratch frame first; a node is taken from the pool
 *   only for a good data line. With the pool, no error path can leak.
 * F-8 (Rule 3): when the pool is full, the frame is REJECTED and reading
 *   continues. The starter called malloc for every frame with no limit.
 * F-10 (Rule 2): the starter's while loop is bounded by MAX_LINES. */
int load_frames(const char *filename, hk_state *hk,
		const double cal[MAX_CHANNELS][MAX_CHANNELS])
{
	if (!c_assert(filename != NULL) || !c_assert(hk != NULL) || !c_assert(cal != NULL)) {
		return -1;
	}
	FILE *fp = fopen(filename, "r");
	if (fp == NULL) {
		fprintf(stderr, "ERROR: could not open %s\n", filename);
		return -1;
	}
	char line[LINE_LEN];
	frame scratch;
	int line_num = 0;
	while (line_num < MAX_LINES && fgets(line, LINE_LEN, fp) != NULL) {	/* Rule 2 */
		line_num++;
		int kind = parse_line(line, hk->num_channels, &scratch);
		if (kind < 0) {
			fprintf(stderr, "ERROR: bad frame on line %d of %s\n", line_num, filename);
			(void)fclose(fp);
			return -1;
		}
		if (kind == 0) {
			continue;
		}
		frame *f = frame_acquire(hk);	/* F-8, F-16: was frame_alloc (malloc) */
		if (f == NULL) {	/* F-8: pool full is expected: report it and keep reading */
			fprintf(stdout, "REJECTED: frame at t=%d s, frame buffer full\n", scratch.time_s);
			continue;
		}
		*f = scratch;	/* F-5: copy the frame only after it parsed correctly */
		convert_frame(hk, f, cal);
		append_frame(hk, f);
	}
	(void)fclose(fp);
	return line_num;
}

/* Write every kept frame. Returns 0 on success, -1 on failure.
 * F-11 (Rule 4): moved out of main, which was 80 lines in the starter.
 * F-6 (ERR33-C, Rule 7): the starter never checked this fopen
 *   (hk_monitor.c:93-94), so the badpath test crashed writing to NULL. */
int write_csv(const char *filename, const hk_state *hk)
{
	if (!c_assert(filename != NULL) || !c_assert(hk != NULL)) {
		return -1;
	}
	FILE *out = fopen(filename, "w");
	if (out == NULL) {	/* F-6: check fopen before using the file */
		fprintf(stderr, "ERROR: could not open %s for writing\n", filename);
		return -1;
	}
	fprintf(out, "time_s");
	for (int c = 0; c < hk->num_channels; c++) {
		fprintf(out, ",%s", hk->ch[c].name);
	}
	fprintf(out, "\n");
	const frame *f = hk->head;
	for (int i = 0; i < MAX_FRAMES && f != NULL; i++) {	/* F-10: bounded */
		fprintf(out, "%d", f->time_s);
		for (int c = 0; c < hk->num_channels; c++) {
			fprintf(out, ",%.4f", f->eng[c]);
		}
		fprintf(out, "\n");
		f = f->next;
	}
	(void)c_assert(f == NULL);	/* stopped by the bound: the list is corrupted */
	return (fclose(out) == 0) ? 0 : -1;
}
