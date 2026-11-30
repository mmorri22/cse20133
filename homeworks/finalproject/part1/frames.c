#include <stdio.h>
#include <stdlib.h>

#include "hk.h"

/* Get memory for one new frame */
frame *frame_alloc(void)
{
	frame *f = (frame *)malloc(sizeof(frame));
	if (f != NULL) {
		f->next = NULL;
	}
	return f;
}

/* Add a frame to the end of the list */
void append_frame(frame *f)
{
	f->next = NULL;
	if (tail == NULL) {
		head = f;
	}
	else {
		tail->next = f;
	}
	tail = f;
}

/* Count the frames in the list */
int count_frames(const frame *f)
{
	if (f == NULL) {
		return 0;
	}
	return 1 + count_frames(f->next);
}

/* Free every frame in the list */
void free_frames(frame *f)
{
	if (f != NULL) {
		free_frames(f->next);
		free(f);
	}
}

/* Remove every frame whose time is not later than the frame before it */
void drop_stale(void)
{
	frame *prev = head;
	frame *curr = head->next;
	while (curr != NULL) {
		if (curr->time_s <= prev->time_s) {
			fprintf(stdout, "DROPPED: frame at t=%d s, time went backwards\n", curr->time_s);
			prev->next = curr->next;
			if (tail == curr) {
				tail = prev;
			}
			free(curr);
		}
		else {
			prev = curr;
		}
		curr = curr->next;
	}
}
