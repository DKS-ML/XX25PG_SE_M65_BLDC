/******************************************************************************/
#include "MC_motor_type_bldc.h"
#include "MC_MotorParameter_bldc.h"
#include "MC_DriveParameter_bldc.h"
#include "MC_pid.h"
#include "MC_PowerStageParameter.h"
#include "MC_ControlStageParameter.h" 	

/**** Private define **********************************************************/
#define ARR_CNT ((MC_FREQ_MHZ * (u32)1000000)/PWM_FREQUENCY)
#define DUTY_CYCLE_CNT (ARR_CNT * DUTY_CYCLE)/100

#define _BLDC_VAR_INSTANCE                                                      \
  static BLDC_Var_t sBLDC_Var =                                                 \
  {                                                                             \
    (speed_control_mode_t)(SPEED_CONTROL_MODE), /* bSpeed_Control_Mode */       \
    (current_control_mode_t)(CURRENT_CONTROL_MODE), /* bCurrent_Control_Mode */ \
    (s16)(MEASURED_ROTOR_SPEED), /* hMeasured_rotor_speed */                    \
    (s16)(TARGET_ROTOR_SPEED), /*Target_rotor_speed*/                           \
    (u16)(DUTY_CYCLE_CNT), /* Duty_cycle */                                     \
    (u16)(CURRENT_REFERENCE), /* Current_reference */                           \
    0, /* hCurrent_measured */                                                  \
    (u8)(FALLING_DELAY), /* Falling_Delay */                                    \
    (u8)(RISING_DELAY), /* Rising_Delay */                                      \
    (u8)(DEMAG_TIME), /* Demag_Time */                                          \
    (u16)(MINIMUM_OFF_TIME), /* hMinimumOffTime */                              \
    0, /* hBusVoltage */                                                        \
    0, /* bHeatsinkTemp */                                                      \
    FAST_DEMAG, /* bFastDemag */                                                \
    TOGGLE_MODE, /* bToggleMode */                                              \
    AUTO_DELAY /* bAutoDelay */                                                 \
  };

#if (SPEED_CONTROL_MODE == CLOSED_LOOP)
    #define _BLDC_CONST_INSTANCE                                                \
    _PID_INSTANCE(SPEED)                                                        \
    static BLDC_Const_t sBLDC_Const =                                           \
    {                                                                           \
        (u8)(MOTOR_POLE_PAIRS), /* Motor_Pole_Pairs */                          \
        (u16)(MAX_SPEED_RPM), /* Max_Speed */                                   \
        (u16)(PWM_FREQUENCY), /* PWM_Frequency */                               \
        (u8)(SPEED_PID_SAMPLING_TIME), /* Speed_PID_sampling_time */            \
        &sPID_SPEED, /* pPID_Speed */                                           \
        (u16)(CURRENT_LIMITATION), /* Current_Limitation */                     \
        (u16)(DEAD_TIME) /* hDeadTime */                                                \
    };
#endif

#define _BLDC_INSTANCE                                                          \
    /* SubFields Instances */                                                   \
    _BLDC_VAR_INSTANCE                                                          \
    _BLDC_CONST_INSTANCE                                                        \
                                                                                \
    /* Instance of the motor using default values */                            \
    static BLDC_Struct_t sBLDC_Struct=                                          \
    {                                                                           \
      &sBLDC_Var, /*pBLDC_Var*/                                                 \
      &sBLDC_Const /*pBLDC_Const*/                                              \
    };                                                                          \
                                                                                \
    static PBLDC_Struct_t const pBLDC_Struct = &sBLDC_Struct;

/**** Private instances *******************************************************/
_BLDC_INSTANCE

// Auto reload value used to compute duty cycle percentage
static const u16 hArrPwmVal = ((u16)((MC_FREQ_MHZ * (u32)1000000)/PWM_FREQUENCY));

PBLDC_Struct_t Get_BLDC_Struct(void)
{
  return pBLDC_Struct;
}

PBLDC_Var_t Get_BLDC_Var(void)
{
  return sBLDC_Struct.pBLDC_Var;
}

PBLDC_Const_t Get_BLDC_Const(void)
{
  return sBLDC_Struct.pBLDC_Const;
}

s16 MC_GetTargetrotorspeed(void)
{
  return sBLDC_Struct.pBLDC_Var->hTarget_rotor_speed;
}

void MC_SetTargetrotorspeed(s16 val)
{
  sBLDC_Struct.pBLDC_Var->hTarget_rotor_speed = val;
}

s16 MC_GetMeasuredrotorspeed(void)
{
  return sBLDC_Struct.pBLDC_Var->hMeasured_rotor_speed;
}

u8  MC_GetDutycycle(void)
{	
  return (u8)((100*(u32)(sBLDC_Struct.pBLDC_Var->hDuty_cycle))/hArrPwmVal);
}

u16  MC_GetDutycycle_cnt(void)
{	
  return sBLDC_Struct.pBLDC_Var->hDuty_cycle;
}

void  MC_SetDutycycle(u8 val)
{
  sBLDC_Struct.pBLDC_Var->hDuty_cycle = (u16)(((u32)(hArrPwmVal)*val)/100);
}

void  MC_SetDutycycle_cnt(u16 val)
{
  sBLDC_Struct.pBLDC_Var->hDuty_cycle = (u16)val;
}

u16 MC_GetCurrentReference(void)
{
  return sBLDC_Struct.pBLDC_Var->hCurrent_reference/100;
}

void mC_SetCurrentReference(u16 val)
{
  sBLDC_Struct.pBLDC_Var->hCurrent_reference = val * 100;
}

u16 MC_GetCurrentMeasured(void)
{
  return sBLDC_Struct.pBLDC_Var->hCurrent_measured;
}

void MC_SetCurrentMeasured(u16 val)
{
  sBLDC_Struct.pBLDC_Var->hCurrent_measured = val;
}

u8 MC_GetFallingDelay(void)
{
  return sBLDC_Struct.pBLDC_Var->bFalling_Delay;
}

void  MC_SetFallingDelay(u8 val)
{
  #ifdef RISE_FALL_DELAY_LINK
  sBLDC_Struct.pBLDC_Var->bRising_Delay = val;
  #endif
  sBLDC_Struct.pBLDC_Var->bFalling_Delay = val;
}

u8 MC_GetRisingDelay(void)
{
  return sBLDC_Struct.pBLDC_Var->bRising_Delay;
}

void MC_SetRisingDelay(u8 val)
{
  #ifdef RISE_FALL_DELAY_LINK
  sBLDC_Struct.pBLDC_Var->bFalling_Delay = val;
  #endif
  sBLDC_Struct.pBLDC_Var->bRising_Delay = val;
}

u8 MC_GetDemagTime(void)
{
  return sBLDC_Struct.pBLDC_Var->bDemag_Time;
}

void MC_SetDemagTime(u8 val)
{
  sBLDC_Struct.pBLDC_Var->bDemag_Time = val;
}

u16 MC_GetMinimumOffTime(void)
{
  return sBLDC_Struct.pBLDC_Var->hMinimumOffTime;
}

void MC_SetMinimumOffTime(u16 val)
{
  sBLDC_Struct.pBLDC_Var->hMinimumOffTime = val;
}

s16 MC_GetSpeedKP(void)
{
  #if (SPEED_CONTROL_MODE == CLOSED_LOOP)
  return sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKp_Gain;
  #else
  return 0;
  #endif
}

void  MC_SetSpeedKP(s16 val)
{
  sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKp_Gain = val;
}

s16  MC_GetSpeedKI(void)
{
  #if (SPEED_CONTROL_MODE == CLOSED_LOOP)
  return sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKi_Gain;
  #else
  return 0;
  #endif
}

void  MC_SetSpeedKI(s16 val)
{
  sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKi_Gain = val;
}

s16  MC_GetSpeedKD(void)
{
  #if (SPEED_CONTROL_MODE == CLOSED_LOOP)
  return sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKd_Gain;
  #else
  return 0;
  #endif
}

void  MC_SetSpeedKD(s16 val)
{
  sBLDC_Struct.pBLDC_Const->pPID_Speed->pPID_Var->hKd_Gain = val;
}

s16 MC_GetBusVoltage(void)
{
  return (s16)(sBLDC_Struct.pBLDC_Var->hBusVoltage);
}

void  MC_SetBusVoltage(s16 BusVoltage)
{
  sBLDC_Struct.pBLDC_Var->hBusVoltage = BusVoltage;
}

s8 MC_GetHeatsinkTemperature(void)
{
  return (s8)(sBLDC_Struct.pBLDC_Var->bHeatsinkTemp);
}

void MC_SetHeatsinkTemperature(s8 temp)
{
  sBLDC_Struct.pBLDC_Var->bHeatsinkTemp = temp;
}

u8 MC_GetFastDemag(void)
{
  return (u8)(sBLDC_Struct.pBLDC_Var->bFastDemag);
}

void MC_SetFastDemag(u8 temp)
{
  #ifdef LOWSIDE_PWM_OUTPUT_ENABLE
  sBLDC_Struct.pBLDC_Var->bFastDemag = temp;
  #else
  sBLDC_Struct.pBLDC_Var->bFastDemag = 0;
  #endif
}

u8 MC_GetToggleMode(void)
{
  return (u8)(sBLDC_Struct.pBLDC_Var->bToggleMode);
}

void MC_SetToggleMode(u8 temp)
{
  sBLDC_Struct.pBLDC_Var->bToggleMode = temp;
}

u8 MC_GetAutoDelay(void)
{
  return (u8)(sBLDC_Struct.pBLDC_Var->bAutoDelay);
}

void MC_SetAutoDelay(u8 temp)
{
  sBLDC_Struct.pBLDC_Var->bAutoDelay = temp;
}

