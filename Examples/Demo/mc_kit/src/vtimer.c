/* Includes ------------------------------------------------------------------*/
#include "vtimer.h"

/* Private define ------------------------------------------------------------*/
/* Private typedef -----------------------------------------------------------*/
/* Private function-----------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
static Vtimer_t sVtimer[VTIMER_NUM];

void vtimer_init()
{
  uint8_t i;
  for (i = 0; i < VTIMER_NUM; i++)
  {
    sVtimer[i].msec = 0;
    sVtimer[i].pCallback = 0;
  }
}

void vtimer_ConfigTimer(VtimerNum_t name,timer_res_t  msec,void* pCallback)
{
  sVtimer[name].msec = msec;
  sVtimer[name].pCallback = pCallback;
}

void vtimer_KillTimer(VtimerNum_t name)
{
  sVtimer[name].msec = 0;
  sVtimer[name].pCallback = 0;
}

uint8_t vtimer_IsElapsed(VtimerNum_t name)
{
  if (sVtimer[name].msec == 0) return 1;
  else  return 0;
}

typedef void(*PFN_Callback_t)(void);

void vtimer_HandlerOfUpdate(void)
{
  //Enter each DELTAT_MS ms
  uint8_t i;
  
  for (i = 0; i < VTIMER_NUM; i++)
  {
    if (sVtimer[i].msec != 0)
    {
      sVtimer[i].msec--;
      if (sVtimer[i].pCallback != 0)
      {
        if (sVtimer[i].msec == 0) 
        {
          ((PFN_Callback_t)sVtimer[i].pCallback)();
        }
      }
    }
  }
}

