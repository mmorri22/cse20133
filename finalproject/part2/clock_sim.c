/*
 * Simulated spacecraft clock hardware. Do not modify this file.
 *
 * On a real spacecraft, a hardware timer updates the two halves of the
 * 64-bit millisecond counter from an interrupt service routine (Reading 36-2).
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "mission_clock.h"
#include "clock_sim.h"
#include "flight_assert.h"

/* Shared with the timer ISR, so it cannot be local to one function */
volatile uint32_t ticks_hi = 0;
volatile uint32_t ticks_lo = 0;

enum { INTERRUPT_NEVER, INTERRUPT_ONCE, INTERRUPT_ALWAYS };
static int interrupt_mode = INTERRUPT_NEVER;

/* The timer ISR. In ALWAYS mode, it simulates a broken timer whose high
 * half changes on every read. */
static void timer_isr(void)
{
	if (interrupt_mode == INTERRUPT_ALWAYS) {
		ticks_hi = ticks_hi + 1U;
		return;
	}
	ticks_lo = ticks_lo + 1U;
	if (ticks_lo == 0U) {
		ticks_hi = ticks_hi + 1U;
	}
}

void interrupt_point(void)
{
	if (!c_assert(interrupt_mode >= INTERRUPT_NEVER && interrupt_mode <= INTERRUPT_ALWAYS)) {
		return;
	}
	if (interrupt_mode == INTERRUPT_ONCE) {
		interrupt_mode = INTERRUPT_NEVER;
		timer_isr();
	}
	else if (interrupt_mode == INTERRUPT_ALWAYS) {
		timer_isr();
	}
}

int clock_sim_start(const char *now_text, const char *mode_text)
{
	if (!c_assert(now_text != NULL)) {
		return -1;
	}
	char *end = NULL;
	errno = 0;
	unsigned long long now = strtoull(now_text, &end, 10);
	if (errno != 0 || end == now_text || *end != '\0' || now_text[0] == '-') {
		return -1;
	}

	int mode = INTERRUPT_NEVER;
	if (mode_text != NULL) {
		if (strcmp(mode_text, "tear") == 0) {
			mode = INTERRUPT_ONCE;
		}
		else if (strcmp(mode_text, "broken") == 0) {
			mode = INTERRUPT_ALWAYS;
		}
		else {
			return -1;
		}
	}

	ticks_hi = (uint32_t)((uint64_t)now >> 32);
	ticks_lo = (uint32_t)((uint64_t)now & 0xFFFFFFFFU);
	interrupt_mode = mode;
	return 0;
}
