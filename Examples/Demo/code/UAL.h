#ifndef __UAL_H_
#define __UAL_H_

/* Includes ------------------------------------------------------------------ */
#include "app_define.h"

/* Exported define ----------------------------------------------------------- */	
#define KEY_ON_Read()						PORT_GetBit(PORT2,PIN6)
#define KEY_R1_Read()						PORT_GetBit(PORT2,PIN5)
#define KEY_R2_Read()						PORT_GetBit(PORT2,PIN3)

#define IN_CHECK()							PORT_GetBit(PORT2,PIN6)
#define CHG_STATE()							PORT_GetBit(PORT0,PIN0)
#define CHG_ON()								PORT_SetBit(PORT2,PIN7)
#define CHG_OFF()								PORT_ClrBit(PORT2,PIN7)

#define PWR_ON()								PORT_SetBit(PORT0,PIN2)
#define PWR_OFF()								PORT_ClrBit(PORT0,PIN2)


/* Exported enum ------------------------------------------------------------- */
//typedef enum {FUNCTION_RUNNING, FUNCTION_ENDED, FUNCTION_ERROR} MC_FuncRetVal_t;
#include "mc_type.h"
/* Exported typedef ---------------------------------------------------------- */

/* Exported constants -------------------------------------------------------- */
/* Exported macro ------------------------------------------------------------ */
void StateMachineExec(void);
void vtimer_HandlerOfUpdate(void);
MC_FuncRetVal_t devChkHWErr(void);

void User_setpwm(s8 duty);
s16 MC_GetBusVoltage(void);
u16 MC_GetCurrentMeasured(void);
s8 MC_GetHeatsinkTemperature(void);
/* Exported variables -------------------------------------------------------- */
/* Exported functions -------------------------------------------------------- */

void UAL_StateExec(void);
void ReadSysPara(void);
#endif


