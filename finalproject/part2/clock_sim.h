#ifndef CLOCK_SIM_H
#define CLOCK_SIM_H

/*
 * Simulated spacecraft clock hardware. Do not modify this file or clock_sim.c.
 *
 * The 64-bit millisecond counter and interrupt_point() are declared in
 * mission_clock.h, exactly as in In-Class Lecture 36.
 */

/* Set the counter from the downlink-time argument, and choose how the timer
 * interrupt behaves:
 *     mode_text NULL      the interrupt never fires during a read
 *     mode_text "tear"    it fires once, at the worst possible moment
 *     mode_text "broken"  the high half changes on every read
 * Returns 0 on success, or -1 if either argument is not valid. */
[[nodiscard]] int clock_sim_start(const char *now_text, const char *mode_text);

#endif
