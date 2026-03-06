#ifndef __TIMING_DELAY_H
#define __TIMING_DELAY_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "app_define.h"

void TimingTick_Increment(void);
uint32_t TimingTick_Get(void);

void Timer_Reset(uint32_t *timer);
bool Timer_IsOut(uint32_t timer, uint32_t ms);

uint32_t Timer_UserTickReset(uint32_t *timer);
uint32_t Timer_GetDetaVal(uint32_t timer);
#ifdef __cplusplus
}
#endif

#endif /* __TIMING_DELAY_H */
