/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __VTIMER_H
#define __VTIMER_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include "app_define.h"

/* Exported typedef ----------------------------------------------------------*/
typedef enum {VTIM0,VTIM1,VTIM2,VTIM3,VTIM4,VTIM5,VTIM6,VTIM7,VTIM8,VTIM9,VTIM10,VTIMER_NUM} VtimerNum_t;

typedef uint16_t	timer_res_t ;

typedef struct
{
  timer_res_t msec;
  void* pCallback;
  
} Vtimer_t,*PVtimer;

/* Exported define -----------------------------------------------------------*/

/* Prototypes ----------------------------------------------------------------*/
void vtimer_init(void);
void vtimer_ConfigTimer(VtimerNum_t name,timer_res_t  msec,void* pCallback);
void vtimer_KillTimer(VtimerNum_t name);
uint8_t vtimer_IsElapsed(VtimerNum_t name);
void vtimer_HandlerOfUpdate(void);

#ifdef __cplusplus
}
#endif

#endif //__MC_VTIMER_H


