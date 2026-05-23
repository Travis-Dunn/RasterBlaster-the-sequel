#include <windows.h>
#include <stdlib.h>
#include "timer_platform.h"

/*
 * platform_win32_timer.c - Windows timer platform layer
 *
 * Uses QueryPerformanceCounter/Frequency. These are available on
 * every Windows version from 95 onward (though on Win95 they can
 * return FALSE if no hardware timer exists -- rare in practice).
 *
 * This file is only compiled on Windows. long long, __int64,
 * LARGE_INTEGER, etc. are all fine here.
 *
 * TODO: Apparently QueryPerformanceCounter can return NULL - handle this,
 * even if it's just a log and exit.
 */

static TimerTick LargeIntToTick(LARGE_INTEGER li)
{
    TimerTick t;
    t.hi = (unsigned long)(li.QuadPart >> 32);
    t.lo = (unsigned long)(li.QuadPart & 0xFFFFFFFF);
    return t;
}

TimerTick TimerPlatformTick(void)
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return LargeIntToTick(counter);
}

Timer* TimerCreate(void)
{
    LARGE_INTEGER freq;
    TimerTick now;
    Timer* t;

    if (!QueryPerformanceFrequency(&freq)) {
        return NULL;
    }

    t = (Timer*)malloc(sizeof(Timer));
    if (!t) {
        return NULL;
    }

    now = TimerPlatformTick();

    t->frequency = LargeIntToTick(freq);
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
