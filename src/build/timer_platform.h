#ifndef TIMER_PLATFORM_H
#define TIMER_PLATFORM_H

#include "timer.h"

/*
 * timer_platform.h - interface between the timer and platform layers
 *
 * Only platform layer code (platform_win32.c, platform_linux.c, etc.)
 * and timer.c include this header. Game code never sees it.
 *
 * Platform layers must implement TimerCreate, which allocates and
 * initializes a Timer using platform-specific tick sources.
 *
 * Platform layers must also implement TimerPlatformTick, which the
 * timer logic calls from TimerUpdate to get the current tick count.
 */

/*
 * Ticks are stored as two unsigned longs so the header stays C89
 * and doesn't need long long or platform-specific types. Each
 * platform packs its native 64-bit counter into hi/lo halves.
 */
typedef struct {
    unsigned long hi;
    unsigned long lo;
} TimerTick;

/*
 * The full Timer struct. Defined here (not in timer.h) so that
 * game code only ever sees an opaque pointer.
 */
struct Timer {
    TimerTick frequency;    /* ticks per second, set once at init */
    TimerTick lastTick;     /* tick count at end of previous frame */
    TimerTick startTick;    /* tick count at init, for elapsed time */
    float dt;               /* delta time in seconds */
    float et;               /* elapsed time in seconds */
    float fpsSmoothed;      /* exponential moving average fps */
};

/*
 * Create and return a fully initialized Timer. The platform layer
 * implements this, because only it knows how to query the tick
 * source and frequency. Returns NULL on failure.
 */
Timer* TimerCreate(void);

/*
 * Destroy a timer created with TimerCreate.
 */
void TimerDestroy(Timer* t);

/*
 * Return the current tick count. Called by TimerUpdate.
 * Each platform implements this.
 */
TimerTick TimerPlatformTick(void);

#endif /* TIMER_PLATFORM_H */
