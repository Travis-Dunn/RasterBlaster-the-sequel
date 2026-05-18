#ifndef TIMER_H
#define TIMER_H

/*
 * timer.h - public interface for game code
 *
 * Game code includes this header. It exposes only what game code
 * actually needs: dt, elapsed time, and smoothed FPS. The struct
 * is opaque -- game code passes Timer pointers around but never
 * touches the internals.
 *
 * Pure C89. No platform types, no long long.
 */

typedef struct Timer Timer;

/* Call once per frame from the platform layer. */
void TimerUpdate(Timer* t);

/* Seconds elapsed since the last frame. */
float TimerDt(Timer* t);

/* Seconds elapsed since TimerCreate was called. */
float TimerElapsed(const Timer* t);

/* Smoothed frames per second (exponential moving average). */
float TimerFps(const Timer* t);

#endif /* TIMER_H */
