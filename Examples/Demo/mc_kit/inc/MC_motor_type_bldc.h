/******************************************************************************/
#ifndef __MC_BLDC_MOTOR_H
#define __MC_BLDC_MOTOR_H

#include "MC_type_bldc.h"

PBLDC_Struct_t Get_BLDC_Struct(void);
PBLDC_Var_t Get_BLDC_Var(void);
PBLDC_Const_t Get_BLDC_Const(void);

s16 MC_GetTargetrotorspeed(void);
void MC_SetTargetrotorspeed(s16 val);

s16 MC_GetMeasuredrotorspeed(void);

u8  MC_GetDutycycle(void);
void  MC_SetDutycycle(u8 val);

u16  MC_GetDutycycle_cnt(void);
void  MC_SetDutycycle_cnt(u16 val);

u16 MC_GetCurrentReference(void);
void  mC_SetCurrentReference(u16 val);

u16 MC_GetCurrentMeasured(void);
void  MC_SetCurrentMeasured(u16 val);

u8  MC_GetFallingDelay(void);
void  MC_SetFallingDelay(u8 val);

u8 	MC_GetRisingDelay(void);
void 	MC_SetRisingDelay(u8 val);

u8 MC_GetDemagTime(void);
void MC_SetDemagTime(u8 val);

u16 	MC_GetMinimumOffTime(void);
void 	MC_SetMinimumOffTime(u16 val);

s16  MC_GetSpeedKP(void);
void  MC_SetSpeedKP(s16 val);

s16  MC_GetSpeedKI(void);
void  MC_SetSpeedKI(s16 val);

s16  MC_GetSpeedKD(void);
void  MC_SetSpeedKD(s16 val);

s16 MC_GetBusVoltage(void);
void  MC_SetBusVoltage(s16 BusVoltage);

s8 MC_GetHeatsinkTemperature(void);
void MC_SetHeatsinkTemperature(s8 temp);

u8 MC_GetFastDemag(void);
void MC_SetFastDemag(u8 temp);

u8 MC_GetToggleMode(void);
void MC_SetToggleMode(u8 temp);

u8 MC_GetAutoDelay(void);
void MC_SetAutoDelay(u8 temp);

#endif /* __MC_BLDC_MOTOR_H */

