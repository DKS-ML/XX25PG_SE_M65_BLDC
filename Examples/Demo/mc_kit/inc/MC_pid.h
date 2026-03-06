/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MC_PID_REGULATORS_H
#define __MC_PID_REGULATORS_H

#include "MC_type.h"

typedef const struct
{
  s16 (*pFUNC)(s16,s16,void*);
  u16 hKp_Divisor;
  u16 hKi_Divisor;
  u16 hKd_Divisor;
  s16 hLower_Limit_Output;     //Lower Limit for Output limitation
  s16 hUpper_Limit_Output;     //Lower Limit for Output limitation
  s32 wLower_Limit_Integral;   //Lower Limit for Integral term limitation
  s32 wUpper_Limit_Integral;   //Lower Limit for Integral term limitation
  
} PID_Const_t, *PPID_Const_t;

typedef struct
{
  s16 hKp_Gain;
  s16 hKi_Gain;
  s16 hKd_Gain;
  s32 wIntegral;  
  s32 wPreviousError;
  
} PID_Var_t, *PPID_Var_t;

typedef const struct
{
  PPID_Var_t 		pPID_Var;
  PPID_Const_t 	pPID_Const;
	
} PID_Struct_t, *PPID_Struct_t;


#define PI  	PI_Regulator
#define PID 	PID_Regulator

#define PID_REG(a,b,c)	(c->pPID_Const->pFUNC)(a,b,(void *)c)

#define _PID_VAR_INSTANCE(Name)                 \
  static PID_Var_t sPID_##Name##_Var =          \
  {                                             \
    (s16)(##Name##_KP),                         \
    (s16)(##Name##_KI),                         \
    (s16)(##Name##_KD),                         \
    (s32)(0),	/*integral sum*/                	\
    (s32)(0)	/*previous error*/              	\
  };

#define _PID_CONST_INSTANCE(Name)               \
  static PID_Const_t sPID_##Name##_Const =      \
  {                                             \
    &##Name##_PID_TYPE,         								\
    (u16)(##Name##_KP_DIVISOR),                 \
    (u16)(##Name##_KI_DIVISOR),                 \
    (u16)(##Name##_KD_DIVISOR),                 \
    (s16)(##Name##_OUT_MIN),                    \
    (s16)(##Name##_OUT_MAX),                    \
    (s32)(##Name##_INTERM_MIN),                 \
    (s32)(##Name##_INTERM_MAX)                  \
  };
        
#define _PID_INSTANCE(Name)                     \
  _PID_VAR_INSTANCE(Name)                       \
  _PID_CONST_INSTANCE(Name)                     \
  static PID_Struct_t sPID_##Name =             \
  {                                             \
    &sPID_##Name##_Var,                         \
    &sPID_##Name##_Const                        \
  };

s16  PI_Regulator(s16 hReference, s16 hPresentFeedback, PPID_Struct_t PID_Struct);
s16 PID_Regulator(s16 hReference, s16 hPresentFeedback, PPID_Struct_t PID_Struct);

#endif //__MC_PID_REGULATORS_H


