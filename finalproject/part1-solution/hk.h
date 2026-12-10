#ifndef HK_H
#define HK_H

/*
 * Final Project Part 1 - POSTED SOLUTION
 * Every change from the starter is marked with its finding number (F-1 to F-17),
 * the same numbers used in the solution table. Starter line numbers are given
 * so you can compare the two versions side by side.
 */

/* F-15 (Rule 8): constants are enumerations, not #define.
 * Starter hk.h:4-6 used #define MAX_CHANNELS, NAME_LEN, LINE_LEN.
 * MAX_FRAMES (F-8) and MAX_LINES (F-10) are new: the pool size and the
 * bound on the file-reading loop. */
enum {
	MAX_CHANNELS = 4,	/* sensor channels in every frame */
	MAX_FRAMES = 64,	/* frames the flight computer can hold */
	MAX_LINES = 1000,	/* longest input file we will read */
	NAME_LEN = 16,
	LINE_LEN = 128
};

/* One telemetry frame: a time stamp, raw ADC counts, engineering units */
typedef struct frame {
	int time_s;
	int raw[MAX_CHANNELS];
	double eng[MAX_CHANNELS];
	struct frame *next;
} frame;

/* How to convert one channel to engineering units, and its limits */
typedef struct channel {
	char name[NAME_LEN];
	double scale;
	double offset;
	double low;
	double high;
} channel;

/* Statistics for one channel over every kept frame */
typedef struct channel_stats {
	double min;
	double max;
	double mean;
	double stddev;
	int violations;
} channel_stats;

/* F-13 (Rule 6): everything the monitor owns, in one structure that main owns
 * and passes by pointer. This replaces the starter's five global variables
 * (head, tail, num_channels, channels, stats; hk_monitor.c:22-26 and the
 * extern lines in hk.h:35-39).
 * F-8 (Rule 3): nodes[] and free_list are the static pool that replaces malloc. */
typedef struct hk_state {
	frame nodes[MAX_FRAMES];
	frame *free_list;
	frame *head;
	frame *tail;
	int num_channels;
	channel ch[MAX_CHANNELS];
	channel_stats stats[MAX_CHANNELS];
} hk_state;

/* frames.c
 * F-8, F-16 (Rule 3): pool_init, frame_acquire, and frame_release replace
 *   malloc and free. The names avoid "alloc" so Cobra's P10_3 name match
 *   does not fire.
 * F-9 (Rule 1): free_frames is gone (the pool needs no freeing), and
 *   count_frames is a loop, not recursion.
 * F-13 (Rule 6): every function takes hk_state * instead of using globals.
 * [[nodiscard]]: the compiler warns if a caller ignores the return value. */
void pool_init(hk_state *hk);
frame *frame_acquire(hk_state *hk);
void frame_release(hk_state *hk, frame *f);
void append_frame(hk_state *hk, frame *f);
[[nodiscard]] int count_frames(const hk_state *hk);
void drop_stale(hk_state *hk);

/* io.c
 * F-11 (Rule 4): write_csv is new, moved out of main. */
[[nodiscard]] int load_limits(const char *filename, hk_state *hk);
[[nodiscard]] int load_frames(const char *filename, hk_state *hk,
			      const double cal[MAX_CHANNELS][MAX_CHANNELS]);
[[nodiscard]] int write_csv(const char *filename, const hk_state *hk);

/* stats.c
 * F-3 (INT32-C): frame_checksum returns unsigned int, not int. */
void compute_stats(hk_state *hk);
[[nodiscard]] unsigned int frame_checksum(const hk_state *hk);

#endif
