#include "timer_platform.h"

/*
 * timer.c - timer logic
 *
 * Pure C89. Platform-agnostic. The only platform interaction is
 * calling TimerPlatformTick(), which each platform layer provides.
 */

#define FPS_SMOOTHING 0.05f
#define MIN_DELTA_TICKS 1UL

/*
 * Convert a TimerTick (hi/lo pair) to double for arithmetic.
 * We use double here because the tick values can be very large
 * (performance counters on Windows can be in the trillions after
 * hours of uptime), and float only has ~7 digits of precision.
 * The final results (dt, et) are stored as float, which is fine
 * for frame-scale values.
 */
static double TickToDouble(TimerTick t)
{
    return (double)t.hi * 4294967296.0 + (double)t.lo;
}

static TimerTick TickSub(TimerTick a, TimerTick b)
{
    TimerTick result;
    if (a.lo >= b.lo) {
        result.lo = a.lo - b.lo;
        result.hi = a.hi - b.hi;
    } else {
        result.lo = (0xFFFFFFFFUL - b.lo) + a.lo + 1UL;
        result.hi = a.hi - b.hi - 1UL;
    }
    return result;
}

void TimerUpdate(Timer* t)
{
    TimerTick now;
    TimerTick delta;
    double deltaSec;
    float fps;

    now = TimerPlatformTick();
    delta = TickSub(now, t->lastTick);

    /* Clamp to minimum 1 tick to avoid division by zero. */
    if (delta.hi == 0 && delta.lo < MIN_DELTA_TICKS) {
        delta.lo = MIN_DELTA_TICKS;
    }

    t->lastTick = now;

    deltaSec = TickToDouble(delta) / TickToDouble(t->frequency);
    t->dt = (float)deltaSec;
    t->et = (float)(TickToDouble(TickSub(now, t->startTick))
                     / TickToDouble(t->frequency));

    /* Exponential moving average for FPS. */
    fps = 1.0f / t->dt;
    if (t->fpsSmoothed < 1.0f) {
        t->fpsSmoothed = fps;
    } else {
        t->fpsSmoothed += FPS_SMOOTHING * (fps - t->fpsSmoothed);
    }
}

float TimerDt(Timer* t)
{
    return t->dt;
}

float TimerElapsed(const Timer* t)
{
    return t->et;
}

float TimerFps(const Timer* t)
{
    return t->fpsSmoothed;
}
