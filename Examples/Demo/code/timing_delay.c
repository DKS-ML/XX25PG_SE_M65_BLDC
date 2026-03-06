#include "timing_delay.h"

#define Time_DVale(min,max)     ((max>=min)?(max-min):(0xffffffff-min + max))

volatile uint32_t TimingTick = 0;

void TimingTick_Increment()
{
    TimingTick++;
}

uint32_t TimingTick_Get(void)
{
    return TimingTick;
}

/* ---------------------------------------- */
void Timer_Reset(uint32_t *timer)
{
    *timer = TimingTick;
}

uint32_t Timer_UserTickReset(uint32_t *timer)
{
    uint32_t r = TimingTick - *timer;
    *timer = TimingTick;
    return r;
}

bool Timer_IsOut(uint32_t timer, uint32_t ms)
{
    return Time_DVale(timer,TimingTick) > ms;
}

uint32_t Timer_GetDetaVal(uint32_t timer)
{
    return Time_DVale(timer,TimingTick);
}


