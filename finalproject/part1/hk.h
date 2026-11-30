#ifndef HK_H
#define HK_H

#define MAX_CHANNELS 4		/* sensor channels in every frame */
#define NAME_LEN 16
#define LINE_LEN 128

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

/* The monitor's data, shared by every file (defined in hk_monitor.c) */
extern frame *head;
extern frame *tail;
extern int num_channels;
extern channel channels[MAX_CHANNELS];
extern channel_stats stats[MAX_CHANNELS];

/* The calibration backend, chosen when the program runs */
typedef void (*calibration_fn)(const double cal[MAX_CHANNELS][MAX_CHANNELS],
			       const double in[MAX_CHANNELS], double out[MAX_CHANNELS], int n);
extern calibration_fn apply_calibration;

/* frames.c */
frame *frame_alloc(void);
void append_frame(frame *f);
int count_frames(const frame *f);
void free_frames(frame *f);
void drop_stale(void);

/* io.c */
int load_limits(const char *filename);
int load_frames(const char *filename, const double cal[MAX_CHANNELS][MAX_CHANNELS]);

/* stats.c */
void compute_stats(void);
int frame_checksum(void);

#endif
