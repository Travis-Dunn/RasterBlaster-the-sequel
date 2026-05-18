#include <time.h>
#include <stdlib.h>
#include "timer_platform.h"

/*
 * platform_linux_timer.c - Linux timer platform layer
 *
 * Uses clock_gettime(CLOCK_MONOTONIC), available since kernel 2.6
 * and glibc 2.1. For older kernels (2.2-2.4 era), gettimeofday
 * would be the fallback, but CLOCK_MONOTONIC is preferred because
 * it isn't affected by wall-clock adjustments.
 *
 * This file is only compiled on Linux.
 */

/*
 * We store nanoseconds in the TimerTick. Frequency is fixed at
 * 1,000,000,000 (one billion nanoseconds per second).
 */

static TimerTick NsToTick(unsigned long sec, unsigned long nsec)
{
    /* Combine into a single 64-bit nanosecond count via hi/lo. */
    unsigned long long ns;
    TimerTick t;
    ns = (unsigned long long)sec * 1000000000ULL + nsec;
    t.hi = (unsigned long)(ns >> 32);
    t.lo = (unsigned long)(ns & 0xFFFFFFFF);
    return t;
}

TimerTick TimerPlatformTick(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return NsToTick((unsigned long)ts.tv_sec, (unsigned long)ts.tv_nsec);
}

Timer* TimerCreate(void)
{
    TimerTick now;
    Timer* t;

    t = (Timer*)malloc(sizeof(Timer));
    if (!t) {
        return NULL;
    }

    now = TimerPlatformTick();

    /* Frequency is 1 billion (nanoseconds per second). */
    t->frequency.hi = 0;
    t->frequency.lo = 1000000000UL;

    t->lastTick = now;
    t->startTick = now;
    t->dt = 0.0f;
    t->et = 0.0f;
    t->fpsSmoothed = 0.0f;

    return t;
}

void TimerDestroy(Timer* t)
{
    free(t);
}
