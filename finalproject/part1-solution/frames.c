#include <stdbool.h>	/* F-12: c_assert in flight_assert.h uses true and false */
#include <stddef.h>

#include "hk.h"
#include "flight_assert.h"	/* F-12: c_assert, the recovery assertion (Reading 35-1) */
/* F-8: <stdlib.h> is gone; nothing in this file calls malloc or free. */

/* F-8 (Rule 3): link every node onto the free list, once, at startup.
 * main calls this before loading any frames. */
void pool_init(hk_state *hk)
{
	if (!c_assert(hk != NULL)) {
		return;
	}
	for (int i = 0; i < MAX_FRAMES - 1; i++) {
		hk->nodes[i].next = &hk->nodes[i + 1];
	}
	hk->nodes[MAX_FRAMES - 1].next = NULL;
	hk->free_list = &hk->nodes[0];
	hk->head = NULL;
	hk->tail = NULL;
}

/* F-8, F-16 (Rule 3): replaces the starter's frame_alloc and its malloc
 * (frames.c:9). Takes a node from the pool, or returns NULL if the pool is
 * empty. An empty pool is an expected condition, not a bug, so there is NO
 * c_assert on it: the caller rejects the frame and keeps going. */
frame *frame_acquire(hk_state *hk)
{
	if (!c_assert(hk != NULL)) {
		return NULL;
	}
	if (hk->free_list == NULL) {
		return NULL;
	}
	frame *f = hk->free_list;
	hk->free_list = f->next;
	f->next = NULL;
	return f;
}

/* F-8 (Rule 3): replaces free. Puts the node back at the front of the free list. */
void frame_release(hk_state *hk, frame *f)
{
	if (!c_assert(hk != NULL) || !c_assert(f != NULL)) {
		return;
	}
	f->next = hk->free_list;
	hk->free_list = f;
}

/* Add a frame to the end of the list.
 * F-13 (Rule 6): the list lives in hk_state, not in the globals head and tail. */
void append_frame(hk_state *hk, frame *f)
{
	if (!c_assert(hk != NULL) || !c_assert(f != NULL)) {
		return;
	}
	f->next = NULL;
	if (hk->tail == NULL) {
		hk->head = f;
	}
	else {
		hk->tail->next = f;
	}
	hk->tail = f;
}

/* F-9 (Rule 1): a loop instead of the starter's recursive count_frames
 *   (frames.c:30-36).
 * F-10 (Rule 2): the loop has a fixed upper bound, MAX_FRAMES. If it reaches
 *   the bound without finding the end, the list is corrupted (too long, or a
 *   cycle), and the function returns -1.
 * F-9: the starter's recursive free_frames (frames.c:39-45) is deleted. The
 *   nodes belong to the pool inside main's hk_state, so nothing is freed. */
int count_frames(const hk_state *hk)
{
	if (!c_assert(hk != NULL)) {
		return -1;
	}
	const frame *f = hk->head;
	for (int count = 0; count <= MAX_FRAMES; count++) {
		if (f == NULL) {
			return count;
		}
		f = f->next;
	}
	return -1;
}

/* Remove every frame whose time is not later than the frame before it.
 * F-4 (Rule 3, MEM30-C): the starter called free(curr) and then read
 *   curr->next (frames.c:59, 64), a use-after-free. Here next is saved
 *   BEFORE curr goes back to the pool.
 * F-10 (Rule 2): the starter's while loop is now bounded by MAX_FRAMES. */
void drop_stale(hk_state *hk)
{
	if (!c_assert(hk != NULL) || !c_assert(hk->head != NULL)) {
		return;
	}
	frame *prev = hk->head;
	frame *curr = prev->next;
	for (int i = 0; i < MAX_FRAMES && curr != NULL; i++) {
		frame *next = curr->next;	/* save it BEFORE releasing curr */
		if (curr->time_s <= prev->time_s) {
			fprintf(stdout, "DROPPED: frame at t=%d s, time went backwards\n", curr->time_s);
			prev->next = next;
			if (hk->tail == curr) {
				hk->tail = prev;
			}
			frame_release(hk, curr);	/* F-8: was free(curr) */
		}
		else {
			prev = curr;
		}
		curr = next;
	}
}
