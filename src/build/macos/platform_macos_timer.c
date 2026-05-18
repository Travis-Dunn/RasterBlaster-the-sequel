#include <mach/mach_time.h>
#include <stdlib.h>
#include "timer_platform.h"

/*
 * platform_macos_timer.c - macOS timer platform layer
 *
 * Uses mach_absolute_time(), available since OS X 10.0. This is
 * the native high-resolution monotonic timer on macOS.
 *
 * mach_absolute_time returns ticks in an architecture-dependent
 * unit. mach_timebase_info gives a fraction (numer/denom) to
 * convert to nanoseconds. On Intel Macs numer/denom is typically
 * 1/1. On Apple Silicon it may differ.
 *
 * We store raw mach ticks (not nanoseconds) in TimerTick, and
 * encode the frequency as ticks-per-second derived from the
 * timebase info.
 *
 * This file is only compiled on macOS.
 */

static TimerTick Uint64ToTick(unsigned long long v)
{
    TimerTick t;
    t.hi = (unsigned long)(v >> 32);
    t.lo = (unsigned long)(v & 0xFFFFFFFF);
    return t;
}

TimerTick TimerPlatformTick(void)
{
    return Uint64ToTick((unsigned long long)mach_absolute_time());
}

Timer* TimerCreate(void)
{
    mach_timebase_info_data_t info;
    unsigned long long freqHz;
    TimerTick now;
    Timer* t;

    if (mach_timebase_info(&info) != KERN_SUCCESS) {
        return NULL;
    }

    /*
     * Timebase converts ticks to nanoseconds:
     *   ns = ticks * numer / denom
     *
     * So ticks per second = 1e9 * denom / numer.
     */
    freqHz = (1000000000ULL * (unsigned long long)info.denom)
             / (unsigned long long)info.numer;

    t = (Timer*)malloc(sizeof(Timer));
    if (!t) {
        return NULL;
    }

    now = TimerPlatformTick();

    t->frequency = Uint64ToTick(freqHz);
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
