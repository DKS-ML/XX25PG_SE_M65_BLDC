/* Includes ******************************************************/
#include "MC_drive_type_bldc.h"
#include "MC_PlatformParameter_bldc.h"

#include "MC_Faults.h"

#include "vtimer.h" 						
#include "MC_timers_type_bldc.h"
#include "MC_motor_type_bldc.h"				
#include "MC_MotorParameter_bldc.h"  
#include "MC_DriveParameter_bldc.h"  
#include "MC_PowerStageParameter.h" 	
#include "MC_ControlStageParameter.h" 	
#include "MC_HallParameter.h" 

#include "MC_bldc_tyep_config.h"  // Include sensor configuration

/*private prototypes ******************************************************/
MC_Struct_t		MC_Attr;
ADC_Struct_t  ADC_Attr;
ACMP_Struct_t ACMP_Attr;
Accelerator_Struct_t Acce_Attr;

static const u16 hArrPwmVal = ((u16)((MC_FREQ_MHZ * (u32)1000000)/PWM_FREQUENCY));
static const u16 hMaxDutyCnt = hArrPwmVal - (((u32)MC_FREQ_MHZ * MINIMUM_OFF_TIME)/1000);

const uint32_t PhaseSteps_CW[ NUMBER_PHASE_STEPS ] =
{
	MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD3,	//A-PWM B-LOWSIDE C-OFF
	MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD5,	//A-PWM B-OFF C-LOWSIDE
	MASKEN0|MASKEN1|MASKEN4|MASKEN5|MASKD5,	//A-OFF B-PWM C-LOWSIDE
	MASKEN0|MASKEN1|MASKEN4|MASKEN5|MASKD1,	//A-LOWSIDE B-PWM C-OFF
	MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKD1,	//A-LOWSIDE B-OFF C-PWM
	MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKD3	//A-OFF B-LOWSIDE C-PWM
};

const uint32_t PhaseSteps_CCW[ NUMBER_PHASE_STEPS ] =
{
	MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD3,	//A-PWM B-LOWSIDE C-OFF
	MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKD3,	//A-OFF B-LOWSIDE C-PWM
	MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKD1,	//A-LOWSIDE B-OFF C-PWM
	MASKEN0|MASKEN1|MASKEN4|MASKEN5|MASKD1,	//A-LOWSIDE B-PWM C-OFF
	MASKEN0|MASKEN1|MASKEN4|MASKEN5|MASKD5,	//A-OFF B-PWM C-LOWSIDE
  MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD5	//A-PWM B-OFF C-LOWSIDE
};


#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)

#define LS_A    BIT0
#define LS_B    BIT1
#define LS_C    BIT2

#define LS_NOSW	BIT0
#define LS_A_B	BIT1
#define LS_A_C	BIT2
#define LS_B_A	BIT3
#define LS_B_C	BIT4
#define LS_C_A	BIT5
#define LS_C_B	BIT6

const u8 LS_Steps_CW[ NUMBER_PHASE_STEPS ] =
{
    LS_B,
    LS_C,
    LS_C,
    LS_A,
    LS_A,
    LS_B
};

const u8 LS_Steps_SW_CW[ NUMBER_PHASE_STEPS ] =
{
    LS_NOSW,
    LS_B_C,
    LS_NOSW,
    LS_C_A,
    LS_NOSW,
    LS_A_B
};
	
const u8 LS_Steps_CCW[ NUMBER_PHASE_STEPS ] =
{
    LS_B,
    LS_B,
    LS_A,
    LS_A,
    LS_C,
    LS_C
};

const u8 LS_Steps_SW_CCW[ NUMBER_PHASE_STEPS ] =
{
    LS_C_B,
    LS_NOSW,
    LS_B_A,
    LS_NOSW,
    LS_A_C,
    LS_NOSW
};
	
u8* LS_Steps = (u8*)LS_Steps_CW;
u8* LS_Steps_SW = (u8*)LS_Steps_SW_CW;
u8  LS_Conf; 
#endif

//Phase_Step_s* PhaseSteps = (Phase_Step_s*)PhaseSteps_CW;
uint32_t* PhaseSteps = (uint32_t*)PhaseSteps_CW;

const BEMF_Step_s BEMFSteps_CW[ NUMBER_PHASE_STEPS ] =
{
	{BEMF_LEVEL_FALLING, PHASE_C_BEMF_ADC_CHAN},
  {BEMF_LEVEL_RISING,  PHASE_B_BEMF_ADC_CHAN},
  {BEMF_LEVEL_FALLING, PHASE_A_BEMF_ADC_CHAN},
  {BEMF_LEVEL_RISING,  PHASE_C_BEMF_ADC_CHAN},
  {BEMF_LEVEL_FALLING, PHASE_B_BEMF_ADC_CHAN},
  {BEMF_LEVEL_RISING,  PHASE_A_BEMF_ADC_CHAN}
};

BEMF_Step_s* BEMFSteps = (BEMF_Step_s*)BEMFSteps_CW;

const BEMF_Step_s BEMFSteps_CCW[ NUMBER_PHASE_STEPS ] =
{
	{BEMF_LEVEL_RISING,  PHASE_C_BEMF_ADC_CHAN},
  {BEMF_LEVEL_FALLING, PHASE_A_BEMF_ADC_CHAN},
  {BEMF_LEVEL_RISING,  PHASE_B_BEMF_ADC_CHAN},
  {BEMF_LEVEL_FALLING, PHASE_C_BEMF_ADC_CHAN},
  {BEMF_LEVEL_RISING,  PHASE_A_BEMF_ADC_CHAN},
  {BEMF_LEVEL_FALLING, PHASE_B_BEMF_ADC_CHAN}
};

const u16 RAMP_TABLE[ STEP_RAMP_SIZE ] = 
{
	RAMP_VALUE0,
	RAMP_VALUE1,
	RAMP_VALUE2,
	RAMP_VALUE3,
	RAMP_VALUE4,
	RAMP_VALUE5,
	RAMP_VALUE6,
	RAMP_VALUE7,
	RAMP_VALUE8,
	RAMP_VALUE9,
	RAMP_VALUE10,
	RAMP_VALUE11,
	RAMP_VALUE12,
	RAMP_VALUE13,
	RAMP_VALUE14,
	RAMP_VALUE15,
	RAMP_VALUE16,
	RAMP_VALUE17,
	RAMP_VALUE18,
	RAMP_VALUE19,
	RAMP_VALUE20,
	RAMP_VALUE21,
	RAMP_VALUE22,
	RAMP_VALUE23,
	RAMP_VALUE24,
	RAMP_VALUE25,
	RAMP_VALUE26,
	RAMP_VALUE27,
	RAMP_VALUE28,
	RAMP_VALUE29,
	RAMP_VALUE30,
	RAMP_VALUE31,
	RAMP_VALUE32,
	RAMP_VALUE33,
	RAMP_VALUE34,
	RAMP_VALUE35,
	RAMP_VALUE36,
	RAMP_VALUE37,
	RAMP_VALUE38,
	RAMP_VALUE39,
	RAMP_VALUE40,
	RAMP_VALUE41,
	RAMP_VALUE42,
	RAMP_VALUE43,
	RAMP_VALUE44,
	RAMP_VALUE45,
	RAMP_VALUE46,
	RAMP_VALUE47,
	RAMP_VALUE48,
	RAMP_VALUE49,
	RAMP_VALUE50,
	RAMP_VALUE51,
	RAMP_VALUE52,
	RAMP_VALUE53,
	RAMP_VALUE54,
	RAMP_VALUE55,
	RAMP_VALUE56,
	RAMP_VALUE57,
	RAMP_VALUE58,
	RAMP_VALUE59,
	RAMP_VALUE60,
	RAMP_VALUE61,
	RAMP_VALUE62,
	RAMP_VALUE63
};


#ifdef  HALL
	u8 bHallStartStep;

	const u8 bHallSteps_CW[8] = {
		HALL_SENSOR_STEPS_CW_000,
		HALL_SENSOR_STEPS_CW_001,
		HALL_SENSOR_STEPS_CW_010,
		HALL_SENSOR_STEPS_CW_011,
		HALL_SENSOR_STEPS_CW_100,
		HALL_SENSOR_STEPS_CW_101,
		HALL_SENSOR_STEPS_CW_110,
		HALL_SENSOR_STEPS_CW_111
	};

	const u8 bHallSteps_CCW[8] = {
		HALL_SENSOR_STEPS_CCW_000,
		HALL_SENSOR_STEPS_CCW_001,
		HALL_SENSOR_STEPS_CCW_010,
		HALL_SENSOR_STEPS_CCW_011,
		HALL_SENSOR_STEPS_CCW_100,
		HALL_SENSOR_STEPS_CCW_101,
		HALL_SENSOR_STEPS_CCW_110,
		HALL_SENSOR_STEPS_CCW_111
	};

	u8* bHallSteps = (u8*)bHallSteps_CW;
#endif
	

void dev_driveInit(void)
{
		MC_Attr.StartUpStatus = STARTUP_IDLE;
    MC_Attr.pBLDC_Struct = Get_BLDC_Struct();
    MC_Attr.pMotorVar = MC_Attr.pBLDC_Struct->pBLDC_Var;
		MC_Attr.pMotorConst = MC_Attr.pBLDC_Struct->pBLDC_Const;
		MC_Attr.MT_Speed.bHztoRPM = (u8)(60 / MC_Attr.pBLDC_Struct->pBLDC_Const->bMotor_Pole_Pairs);
    MC_Attr.hCntDeadDtime = (u16)(((u32)MC_Attr.pBLDC_Struct->pBLDC_Const->hDeadTime * MC_FREQ_MHZ )/1000);

    Init_TIM1();
    Init_ADC();

    vtimer_ConfigTimer(VTIM_ADC_SAMPLE,ADC_SAMPLE_TIMEOUT,(void*)&ADC_AppManager);
    vtimer_ConfigTimer(VTIM_BLDC_CONTROL, MC_Attr.pMotorConst->bSpeed_PID_sampling_time, (void*)&MC_Drive);
		
}

void dev_driveIdle(void)
{
   MC_Attr.DriveState = DRIVE_IDLE;
}

MC_FuncRetVal_t dev_driveStartUpInit(void)
{
	MC_Attr.DriveState = DRIVE_STARTINIT;
	MC_Attr.bValidatedMeasuredSpeed = 0;
	MC_Attr.OpenLoopNum = 0;

	#if (SPEED_CONTROL_MODE == CLOSED_LOOP)
	MC_Attr.pMotorConst->pPID_Speed->pPID_Var->wIntegral = 0;
	#endif
	
	MC_Attr.MT_Speed.DutyCycle_Start = 0;
	
	MC_Attr.COMM_t.Com_Cnt = 0;
	
  // Set the correct Step table
  if (MC_Attr.pBLDC_Struct->pBLDC_Var->hTarget_rotor_speed > 0)
  {
      BEMFSteps  = (BEMF_Step_s*)BEMFSteps_CW;
      PhaseSteps = (uint32_t*)PhaseSteps_CW;
      
      #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
      LS_Steps = (u8*)LS_Steps_CW;
      LS_Steps_SW = (u8*)LS_Steps_SW_CW;
      #endif
		
			#ifdef HALL
			bHallSteps = (u8*)bHallSteps_CW;
			#endif
  }
  else
  {
      BEMFSteps = (BEMF_Step_s*)BEMFSteps_CCW;
      PhaseSteps = (uint32_t*)PhaseSteps_CCW;
      
      #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
      LS_Steps = (u8*)LS_Steps_CCW;
      LS_Steps_SW = (u8*)LS_Steps_SW_CCW;
      #endif
		
			#ifdef HALL
			bHallSteps = (u8*)bHallSteps_CCW;
			#endif
  }

  MC_Attr.StartUpStatus = STARTUP_BOOTSTRAP;
  vtimer_ConfigTimer(VTIM_MC_ALIGN_RAMP,5,0);

  return FUNCTION_ENDED;
}

MC_FuncRetVal_t dev_driveStartUp(void)
{
	MC_Attr.DriveState = DRIVE_START;
	
  switch (MC_Attr.StartUpStatus)
  {
    case STARTUP_IDLE:
      break;

    case STARTUP_BOOTSTRAP:
      if (BootStrap() == true)
      {
        MC_Attr.Align_t.Align_State = ALIGN_IDLE;
				
				#ifdef SENSORLESS
				MC_Attr.StartUpStatus = STARTUP_ALIGN;
				#endif
	
				#ifdef HALL
				//TIM2_InitCapturePolarity();
				
				//preload next step
				MC_Attr.Current_Step = bHallStartStep;
				
				TIM1->CCMR1 = PhaseSteps[MC_Attr.Current_Step].CCMR_1 + (PhaseSteps[MC_Attr.Current_Step].CCMR_2 <<8);
				TIM1->CCMR2&= 0xFFFFFF00;
				TIM1->CCMR2|= PhaseSteps[MC_Attr.Current_Step].CCMR_3;
				TIM1->CCER  = PhaseSteps[MC_Attr.Current_Step].CCER_1 + (PhaseSteps[MC_Attr.Current_Step].CCER_2 <<8);

				MC_Attr.ZC_Attr.Previous_Zero_Cross_Time = 0;
				MC_Attr.Zero_Detection_Type = Zero_DetectOfPWMOn;

				MC_Attr.StartUpStatus = STARTUP_START;
				#endif
				
        MC_Attr.MT_Speed.first_cap = 0;
      }
      break;

    case STARTUP_ALIGN:
      if( AlignRotor() )
      {
        MC_Attr.StartUpStatus = STARTUP_START;
      }
      break;

    case STARTUP_START:
      
      MC_Attr.MTC_Status |= MC_StepMode;
      MC_Attr.MTC_Status &= (u8)(~(MC_StartupFailed|MC_OverCurrentFailed|MC_ForcedStepAtLast|MC_MotorStalled));
      
      // Reset software threshold
      MC_Attr.COMM_t.hTim_Th = 0;

      StartMotor();

      // Reset software counter
      MC_Attr.COMM_t.hTim_Cnt = 0;

      // Enable update interrupt
			//MC_TIM_ENABLE_UPDATE_IT();
			EPWM_EnableZeroInt(EPWM_CH_0_MSK);

			#ifdef SENSORLESS
			MC_Attr.StartUpStatus = STARTUP_RAMPING;
			#endif
			#ifdef HALL
			vtimer_ConfigTimer(VTIM_DEV_DUTY_UPDATE,SPEED_PID_SAMPLING_TIME,&dev_driveUpdate);
			MC_Attr.StartUpStatus = STARTUP_IDLE;
			return FUNCTION_ENDED;
			#endif
      break;

    case STARTUP_RAMPING:
      if( (MC_Attr.MTC_Status & MC_StepMode) == 0 )
      {
        vtimer_ConfigTimer(VTIM_DEV_DUTY_UPDATE,SPEED_PID_SAMPLING_TIME,&dev_driveUpdate);
        MC_Attr.StartUpStatus = STARTUP_IDLE;
        return FUNCTION_ENDED;
      }
      else
      {
        if( MC_Attr.MTC_Status & (MC_StartupFailed|MC_OverCurrentFailed) )
        {
          MC_Attr.StartUpStatus = STARTUP_IDLE;
          dev_driveStop();
					
          return FUNCTION_ERROR;
        }
      }
      break;
  }
  return FUNCTION_RUNNING;
}


MC_FuncRetVal_t dev_driveRun(void)
{
	MC_Attr.DriveState = DRIVE_RUN;
		
  if( ((MC_Attr.MTC_Status & MC_OverCurrentFailed) == MC_OverCurrentFailed) ||
			((MC_Attr.MTC_Status & MC_MotorStalled		) == MC_MotorStalled) )
  {
    dev_driveStop();
          
    return FUNCTION_ERROR;
  }
  return FUNCTION_RUNNING;
}

MC_FuncRetVal_t dev_driveStop(void)
{
	MC_Attr.DriveState = DRIVE_STOP;
	
  vtimer_KillTimer(VTIM_DEV_DUTY_UPDATE);
  StopMotor();

	MC_Attr.MT_Speed.Counter_reg = 0;
	ADC_Attr.ADC_Buffer[ADC_IndexOfCurrent] = 0;

  // Check toggle mode
  if (MC_Attr.pBLDC_Struct->pBLDC_Var->bToggleMode)
  {
    MC_Attr.pBLDC_Struct->pBLDC_Var->hTarget_rotor_speed = -MC_Attr.pBLDC_Struct->pBLDC_Var->hTarget_rotor_speed;
  }
  return FUNCTION_ENDED;
}

MC_FuncRetVal_t dev_driveWait(void)
{
  static u8 st_tim = 0;
  
	MC_Attr.DriveState = DRIVE_WAIT;
	
  if (st_tim == 0)
  {
		#ifdef SENSORLESS
		vtimer_ConfigTimer(VTIM_MC_ALIGN_RAMP,BRAKE_DURATION,0);
		#else
		vtimer_ConfigTimer(VTIM_MC_ALIGN_RAMP,200,0);
		#endif
    st_tim = 1;
    
    #ifdef ACTIVE_BRAKE
    BrakeMotor();
    #endif
  }
  
  if (vtimer_IsElapsed(VTIM_MC_ALIGN_RAMP))
  {
    st_tim = 0;
    StopMotor();
    return FUNCTION_ENDED;
  } else
  {
    return FUNCTION_RUNNING;
  }
  
}


MC_FuncRetVal_t dev_driveFault(void)
{
    return FUNCTION_ENDED;
}

MC_FuncRetVal_t devChkHWErr(void)
{
  MC_FuncRetVal_t a;
  
  if (MC_Attr.HWerrorOccurred_reg == 0)
  {
    a = FUNCTION_ENDED;
  } else
  {
    a = FUNCTION_ERROR;
  }
  
  return a;
}

MC_FuncRetVal_t devChkHWErrEnd(void)
{
  MC_FuncRetVal_t a;
  
  if (MC_Attr.HWerrorActual_reg == 0)
  {
    a = FUNCTION_ENDED;
  } else
  {
    a = FUNCTION_ERROR;
  }
  
  return a;
}

void devChkHWErrClr(void)
{
  MC_Attr.HWerrorOccurred_reg = 0;
}

void StopMotor( void )
{	
    //Disable update interrupt
		EPWM_DisableZeroInt(EPWM_CH_0_MSK);
	
		#ifdef HALL
		// Disable Input Capture Interrupt
		TIM2->IER = 0;
		
		if(MC_Attr.MT_Mode == MT_Mode_Hall)
		{
			EXTI->IMR &= ~(0x00000700);
		}
		#endif
    
		EPWM->LOCK = EPWM_LOCK_P1B_WRITE_KEY;	
		EPWM->MASK = MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKEN4|MASKEN5;
		EPWM->LOCK = 0x0;	
	
    #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
    LS_GPIO_OFF();
    #endif
            
    Enable_SampleOfUserSync();

}

void BrakeMotor( void )
{
    u16 brake_pwm_cnt;
	
    brake_pwm_cnt = (u16)(((u32)hArrPwmVal * BRAKE_DUTY) / 100);
	
		EPWM_ConfigChannelSymDuty(EPWM0, brake_pwm_cnt);					/*EPWM0通道的占空比 = 0%*/
		EPWM_ConfigChannelSymDuty(EPWM2, brake_pwm_cnt);					/*EPWM0通道的占空比 = 0%*/
		EPWM_ConfigChannelSymDuty(EPWM4, brake_pwm_cnt);					/*EPWM0通道的占空比 = 0%*/

    //Disable update interrupt
		EPWM_DisableZeroInt(EPWM_CH_0_MSK);
    
		//刹车
		EPWM->LOCK = EPWM_LOCK_P1B_WRITE_KEY;	
//		EPWM->MASK = MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD3|MASKD5;
		EPWM->MASK = MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD3|MASKD5;
		EPWM->LOCK = 0x0;	
	
    #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
    LS_GPIO_BRAKE();
    #endif
}

u8 BootStrap(void)
{
		EPWM->LOCK = EPWM_LOCK_P1B_WRITE_KEY;	
		EPWM->MASK = MASKEN0|MASKEN1|MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD1|MASKD3|MASKD5;
		EPWM->LOCK = 0x0;	
    
    #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
    LS_GPIO_BOOT();
    #endif
    
    return (vtimer_IsElapsed(VTIM_MC_ALIGN_RAMP));
}

u8 AlignRotor( void )
{
  u8 status;
  u16 temp;
  u32 temp32;

  status = 0;
  switch( MC_Attr.Align_t.Align_State )
  {
    default:
		
    case ALIGN_IDLE:
		EPWM->LOCK = EPWM_LOCK_P1B_WRITE_KEY;	
		EPWM->MASK = MASKEN1|MASKEN2|MASKEN3|MASKEN4|MASKEN5|MASKD3|MASKD5;
		EPWM->LOCK = 0x0;	
		
		EPWM_ConfigChannelSymDuty(EPWM0, 0);					/*EPWM0通道的占空比 = 0%*/
		EPWM_ConfigChannelSymDuty(EPWM2, 0);					/*EPWM0通道的占空比 = 0%*/
		EPWM_ConfigChannelSymDuty(EPWM4, 0);					/*EPWM0通道的占空比 = 0%*/
		
    MC_Attr.Align_t.Align_Target = ALIGN_DUTY_CYCLE;
    MC_Attr.Align_t.Align_Index = 0;

    vtimer_ConfigTimer(VTIM_MC_ALIGN_RAMP,ALIGN_SLOPE,0);
    vtimer_ConfigTimer(VTIM_MC_ALIGN,ALIGN_DURATION,0);

    #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
    LS_GPIO_BRAKE();
    #endif

    //preload next step
    MC_Attr.Current_Step = 0;
		//预加载
		MC_Attr.tmp_MASK = PhaseSteps[MC_Attr.Current_Step];

    ADC_Attr.BEMF_t.BEMF_FactorOfFalling = BEMF_FALL_DELAY_FACTOR;
    ADC_Attr.BEMF_t.BEMF_FactorOfRising  = BEMF_RISE_DELAY_FACTOR;

		//set dead time 
//		BDTR |= MC_Attr.hCntDeadDtime & 0xFF;
//		TIM1->BDTR = BDTR;
		EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
												EPWM_CH_2_MSK | EPWM_CH_3_MSK |
												EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
												(MC_Attr.hCntDeadDtime & 0x3FF)); /*开启死区*/

    MC_Attr.Align_t.Align_State = ALIGN_RAMP;
    break;

    case ALIGN_RAMP:
    if (vtimer_IsElapsed(VTIM_MC_ALIGN_RAMP))
    {
      if( MC_Attr.Align_t.Align_Index < MC_Attr.Align_t.Align_Target )
      {
          MC_Attr.Align_t.Align_Index += 1;
          temp32 = ((u32)MC_Attr.Align_t.Align_Index * (u16)hArrPwmVal);
          temp32 = temp32/(u16)100;
          temp = (u16)temp32;

					EPWM_ConfigChannelSymDuty(EPWM0, temp);					/*EPWM0通道的占空比 = 0%*/
					EPWM_ConfigChannelSymDuty(EPWM2, temp);					/*EPWM0通道的占空比 = 0%*/
					EPWM_ConfigChannelSymDuty(EPWM4, temp);					/*EPWM0通道的占空比 = 0%*/
      }
      vtimer_ConfigTimer(VTIM_MC_ALIGN_RAMP,ALIGN_SLOPE,0);
    }                     

    if (vtimer_IsElapsed(VTIM_MC_ALIGN))
    {
      MC_Attr.Align_t.Align_State = ALIGN_DONE;
      status = 1;
    } 
    break;

    case ALIGN_DONE:
    status = 1;
    break;
  } 		
  return( status );
}

void StartMotor( void )
{
  u32 data;

  MC_Attr.ZC_Attr.Zero_Cross_Count=0;
  MC_Attr.ZC_Attr.Last_Zero_Cross_Count=0;
  MC_Attr.Ramp_Step=0;
  MC_Attr.COMM_t.Commutation_Time = RAMP_TABLE[ MC_Attr.Ramp_Step ];
	MC_Attr.Ramp_Step++;

  //force update of output states
  //MC_TIM_GenerateComEvent();
	
  #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
  LS_GPIO_MANAGE();
  #endif
  
  MC_Attr.Current_BEMF 				 = BEMFSteps[MC_Attr.Current_Step].BEMF_Level;
  MC_Attr.Current_BEMF_Channel = BEMFSteps[MC_Attr.Current_Step].ADC_Channel;
  
	//开启反电动势采样
  Enable_SampleOfBEMF();
	
	ACMP_ConfigPositive(ACMP0,MC_Attr.Current_BEMF_Channel);
	ACMP_ConfigEventAndIntMode(ACMP0,MC_Attr.Current_BEMF);
	MC_Attr.ZC_Attr.Zero_Sample_Count = 0;
	ACMP_Attr.ACMP_BemfState = ACMP_BEMF_SAMPLE;
  
  //preload next step
  if( ++MC_Attr.Current_Step >= NUMBER_PHASE_STEPS ) MC_Attr.Current_Step = 0;
  //预加载
	MC_Attr.tmp_MASK = PhaseSteps[MC_Attr.Current_Step];
	
  //load commutation time into timer
  MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.Commutation_Time;
	
  data = (u32)RAMP_DUTY_CYCLE_START * hArrPwmVal /100;
 
  // Set Startup Duty
	Set_Duty(data);
	MC_Attr.MT_Speed.DutyCycle_Start = data;
	
//	ACMP_Stop(ACMP0);
//	if(MC_GetBusVoltage() < 9500) {
//		ACMP_EnableHYS( ACMP0 ,ACMP_HYS_BOUTH, ACMP_HYS_S_10);
//	} else {
//		ACMP_EnableHYS( ACMP0 ,ACMP_HYS_BOUTH, ACMP_HYS_S_20);
//	}
//	ACMP_Start(ACMP0);
  
  MC_Attr.Phase_State = PHASE_ZERO; 
}



// Get rotor speed express in 0.1 Hz
u16 MC_GetSpeed(void)
{
    u16 speedHz10;
    u32 hTemp;
    u32 wTemp;
    
    if ( MC_Attr.MT_Speed.Counter_reg == 0 ) return 0;
    
		hTemp = MC_FREQ_MHZ*1000000;
    wTemp = (u32)(hTemp) * 10;
    wTemp /= (MC_Attr.MT_Speed.Counter_reg);
    speedHz10 = (u16)(wTemp);
    return speedHz10;
}


void MC_Drive(void)
{
    u16 hSpeed_01HZ;
    #if (SPEED_CONTROL_MODE == CLOSED_LOOP)
    u16 outPid;
    #endif
    s16 hTargetSpeed;
    u16 hMeasuredSpeed;
    
    vtimer_ConfigTimer(VTIM_BLDC_CONTROL, MC_Attr.pMotorConst->bSpeed_PID_sampling_time, (void*)&MC_Drive);

    // Update measured speed
    hSpeed_01HZ = MC_GetSpeed();
	
		#ifdef SENSORLESS
		if (hSpeed_01HZ > MIN_SPEED_01HZ)
		{
			if ( MC_Attr.DriveState == DRIVE_RUN )
				MC_Attr.bValidatedMeasuredSpeed = 1;
		}
		#endif
		
    hMeasuredSpeed = (u16)(((u32)MC_Attr.MT_Speed.bHztoRPM * hSpeed_01HZ)/10);
    hTargetSpeed = MC_Attr.pMotorVar->hTarget_rotor_speed;
		
    if (hTargetSpeed < 0)
    {
        hTargetSpeed = -hTargetSpeed;
        MC_Attr.pMotorVar->hMeasured_rotor_speed = -hMeasuredSpeed;
    }
    else
    {
        MC_Attr.pMotorVar->hMeasured_rotor_speed = hMeasuredSpeed;
    }

    if (MC_Attr.bValidatedMeasuredSpeed == 1)
    {
      // Run time Delay Coeff Computation
      if(MC_Attr.pMotorVar->bAutoDelay)
      {
        MC_GetDelayCoef(hMeasuredSpeed);
      }

			#if  1
			//开环
			outPid = hTargetSpeed;
			#else
			//闭环
			if(MC_Attr.MT_Speed.DutyCycle_Start)
			{
				MC_Attr.pMotorConst->pPID_Speed->pPID_Var->wIntegral = MC_Attr.MT_Speed.DutyCycle_Start * MC_Attr.pMotorConst->pPID_Speed->pPID_Const->hKi_Divisor;
				MC_Attr.MT_Speed.DutyCycle_Start = 0;
			}
			
			outPid = PID_REG(hTargetSpeed, hMeasuredSpeed, MC_Attr.pMotorConst->pPID_Speed);
			#endif
			
    }
    else
    {
      // Run in open loop untill minimum valid speed is measured
      outPid = MC_Attr.pMotorVar->hDuty_cycle;
    }
    
    if ( MC_Attr.DriveState == DRIVE_RUN )
    {
       MC_Attr.MT_Speed.DutyCycleCounts_reg = outPid;
    }
}


/* --- MC_COM START --- */
u8 Get_Phase_State()
{
	return MC_Attr.Phase_State;
}

void Set_Phase_State(u8 state)
{
	MC_Attr.Phase_State = state;
}

void ComHandler(void)
{
  u16 temp_time;
	u8 Phase_State = Get_Phase_State();
	
  switch( Phase_State )
  {
    case PHASE_COMM:
		
    Commutate_Motor();
		
    Enable_SampleOfUserSync();
		ACMP_Attr.ACMP_BemfState = ACMP_BEMF_IDEL;
		
		#ifdef SENSORLESS
		Set_Phase_State(PHASE_DEMAG);
		#else
		Set_Phase_State(PHASE_ZERO);
		#endif
    break;
		
    case PHASE_DEMAG:
		
    if( (MC_Attr.MTC_Status & MC_StepMode) == MC_StepMode )
    {
      #if  1
			//load commutation time from ramp table
			MC_Attr.COMM_t.Commutation_Time = RAMP_TABLE[ MC_Attr.Ramp_Step ];
			
      if( MC_Attr.Ramp_Step < STEP_RAMP_SIZE-1 )
      {
        MC_Attr.Ramp_Step++;
      } else
      {
        MC_Attr.MTC_Status |= MC_StartupFailed;
      }
      #endif
      
			MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.LastSwitchedCom + MC_Attr.COMM_t.Commutation_Time;
			
    } else
    {
       //load fail safe commutation time in case zero cross not detected (2 zero crossing time)
      temp_time = MC_Attr.ZC_Attr.Average_Zero_Cross_Time << 1;
			MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.hTim_Cnt + temp_time;
    }
		
    //preload next step
    if( ++MC_Attr.Current_Step >= NUMBER_PHASE_STEPS ) MC_Attr.Current_Step = 0;
		//预加载
		MC_Attr.tmp_MASK = PhaseSteps[MC_Attr.Current_Step];
		
		//开启反电动势采样
    Enable_SampleOfBEMF();
		
		ACMP_ConfigPositive(ACMP0,MC_Attr.Current_BEMF_Channel);//反电动势检测通道
		ACMP_ConfigEventAndIntMode(ACMP0,MC_Attr.Current_BEMF);//反电动势边沿
		MC_Attr.ZC_Attr.Zero_Sample_Count = 0;
		ACMP_Attr.ACMP_BemfState = ACMP_BEMF_SAMPLE; //比较器反电动势检测
		
		Set_Phase_State(PHASE_ZERO);
    break;

    case PHASE_ZERO:
		
    Enable_SampleOfCurrent();
		ACMP_Attr.ACMP_BemfState = ACMP_BEMF_IDEL;
		
    if( MC_Attr.ZC_Attr.Zero_Cross_Count != MC_Attr.ZC_Attr.Last_Zero_Cross_Count )
    {
			if(++MC_Attr.ZC_Attr.Zero_Cross_Index > 7)MC_Attr.ZC_Attr.Zero_Cross_Index = 0;
			MC_Attr.ZC_Attr.Zero_Cross_Time_old[MC_Attr.ZC_Attr.Zero_Cross_Index] = MC_Attr.ZC_Attr.Zero_Cross_Time; //增强抗扰动
			
      if( (MC_Attr.MTC_Status & MC_StepMode) != MC_StepMode )
      {
        if( MC_Attr.Current_BEMF == BEMF_LEVEL_FALLING )
        {
          MC_Attr.COMM_t.Commutation_Time = (MC_Attr.ZC_Attr.Average_Zero_Cross_Time * ADC_Attr.BEMF_t.BEMF_FactorOfFalling) >> 8;
        } else
        {
					if( MC_Attr.ZC_Attr.Zero_Cross_Count >= MINIMUM_CONSECTIVE_ZERO_CROSS_RUNNING )
					{
						MC_Attr.Motor_Stall_Count = 0;
					}
          
          MC_Attr.COMM_t.Commutation_Time = (MC_Attr.ZC_Attr.Average_Zero_Cross_Time * ADC_Attr.BEMF_t.BEMF_FactorOfRising) >> 8;
        }
        
        if( MC_Attr.ZC_Attr.Zero_Sample_Count == 1 )
        {
          MC_Attr.COMM_t.Commutation_Time >>= 1;
        }

        MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.Commutation_Time;
				
				temp_time = 0;
				for(u8 i=0;i<=7;i++) {
					temp_time += MC_Attr.ZC_Attr.Zero_Cross_Time_old[i];
				}
				MC_Attr.ZC_Attr.Average_Zero_Cross_Time = temp_time >>3;
				
				//处理启动时严重失步,原系统过零识别正常,无法退出异常的问题
				if((MC_Attr.COMM_t.Com_Cnt < 200)&&(MC_Attr.ZC_Attr.Average_Zero_Cross_Time < 10)) {
					MC_Attr.MTC_Status |= MC_MotorStalled;
				}
      }
      else 
      {
				#ifdef SENSORLESS
				if( MC_Attr.ZC_Attr.Zero_Cross_Count >= MINIMUM_CONSECTIVE_ZERO_CROSS_STARTUP )
				{
					MC_Attr.MTC_Status |= MC_ForcedStepAtLast;
					MC_Attr.Motor_Stall_Count = 0;
				}
				#endif
				
				MC_Attr.COMM_t.Commutation_Time = MC_Attr.ZC_Attr.Average_Zero_Cross_Time;
				MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.Commutation_Time >> 2;
				
				MC_Attr.ZC_Attr.Average_Zero_Cross_Time = (MC_Attr.ZC_Attr.Previous_Zero_Cross_Time + MC_Attr.ZC_Attr.Zero_Cross_Time) >> 1;
      }
			
			MC_Attr.ZC_Attr.Previous_Zero_Cross_Time = MC_Attr.ZC_Attr.Zero_Cross_Time;
      Set_Phase_State(PHASE_COMM);
    }
    else 
    {
      #ifdef SENSORLESS
			//if zero crossing not detected - commutate motor
			if( (MC_Attr.MTC_Status & MC_StepMode) != MC_StepMode )
			{
				if( MC_Attr.Current_BEMF == BEMF_LEVEL_RISING )
				{
					if( MC_Attr.Motor_Stall_Count < MOTOR_STALL_THRESHOLD )
					{
						MC_Attr.Motor_Stall_Count++;
					} else
					{
						MC_Attr.MTC_Status |= MC_MotorStalled;
					}
				}
			}
			MC_Attr.ZC_Attr.Previous_Zero_Cross_Time = RAMP_TABLE[63]; //增强扰动恢复
			
			Commutate_Motor();
			MC_Attr.ZC_Attr.Zero_Cross_Count = 0;
			Set_Phase_State(PHASE_DEMAG);
      #endif 
			
    }
    
    MC_Attr.ZC_Attr.Last_Zero_Cross_Count = MC_Attr.ZC_Attr.Zero_Cross_Count;
    break;
    
    default:
		Set_Phase_State(PHASE_DEMAG);
    break;
  }
}

#ifdef SENSORLESS
void Commutate_Motor(void)
{
	if(MC_Attr.COMM_t.Com_Cnt < 0xFFFFFFFF)MC_Attr.COMM_t.Com_Cnt++;
	// Restore Values
  //commutate the motor
	EPWM->LOCK = EPWM_LOCK_P1B_WRITE_KEY;	
	EPWM->MASK = MC_Attr.tmp_MASK;
	EPWM->LOCK = 0x0;	
	
  #if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
  {
    LS_Conf = LS_Steps_SW[Current_Step];

    if (LS_Conf == LS_A_B)
    {
        // Activate   B
        LS_B_PORT->ODR |= LS_B_PIN;
        // Deactivate A
        LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
    }
    
    if (LS_Conf == LS_A_C)
    {
        // Activate   C
        LS_C_PORT->ODR |= LS_C_PIN;
        // Deactivate A
        LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
    }

    if (LS_Conf == LS_B_A)
    {
        // Activate   A
        LS_A_PORT->ODR |= LS_A_PIN;
        // Deactivate B
        LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
    }

    if (LS_Conf == LS_B_C)
    {
        // Activate   C
        LS_C_PORT->ODR |= LS_C_PIN;
        // Deactivate B
        LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
    }

    if (LS_Conf == LS_C_A)
    {
        // Activate   A
        LS_A_PORT->ODR |= LS_A_PIN;
        // Deactivate C
        LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
    }

    if (LS_Conf == LS_C_B)
    {
        // Activate   B
        LS_B_PORT->ODR |= LS_B_PIN;
        // Deactivate C
        LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
    }
  }
  #endif
  
  MC_Attr.Current_BEMF 				 = BEMFSteps[MC_Attr.Current_Step].BEMF_Level;
  MC_Attr.Current_BEMF_Channel = BEMFSteps[MC_Attr.Current_Step].ADC_Channel;

  //calc demag time
  if( (MC_Attr.MTC_Status & MC_StepMode) == MC_StepMode )
  {
    if( (MC_Attr.MTC_Status & MC_ForcedStepAtLast) == MC_ForcedStepAtLast )
    {
      MC_Attr.MTC_Status &= (u8)(~MC_StepMode);
    }
    
    MC_Attr.COMM_t.Demag_Time = (u16)((u32)(MC_Attr.COMM_t.Commutation_Time * MC_GetDemagTime()) >> 7);
  }
  else
  {		
    MC_Attr.COMM_t.Demag_Time = (u16)((u32)(MC_Attr.ZC_Attr.Average_Zero_Cross_Time * MC_GetDemagTime()) >> 7);
  }
  
  MC_Attr.COMM_t.LastSwitchedCom = MC_Attr.COMM_t.hTim_Cnt;
  MC_Attr.COMM_t.hTim_Th = MC_Attr.COMM_t.hTim_Cnt + MC_Attr.COMM_t.Demag_Time;
}
#endif

#ifdef HALL
void Commutate_Motor(void)
{
	//commutate the motor
	MC_TIM_GenerateComEvent();
	
	#ifdef LS_GPIO_CONTROL
		LS_Conf = LS_Steps[Current_Step];

		if (LS_Conf == LS_A)
		{	// Activate   A
			#if (PWM_U_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_A_PORT->ODR |= LS_A_PIN;
			#else
				LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
			#endif
		}
		else
		{
			// Deactivate A
			#if (PWM_U_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
			#else
				LS_A_PORT->ODR |= LS_A_PIN;
			#endif
		}

		if (LS_Conf == LS_B)
		{
			// Activate   B
			#if (PWM_V_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_B_PORT->ODR |= LS_B_PIN;
			#else
				LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
			#endif
		}
		else
		{
			// Deactivate B
			#if (PWM_V_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
			#else
				LS_B_PORT->ODR |= LS_B_PIN;
			#endif
		}

		if (LS_Conf == LS_C)
		{
			// Activate   C
			#if (PWM_W_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_C_PORT->ODR |= LS_C_PIN;
			#else
				LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
			#endif
		}
		else
		{
			// Deactivate C
			#if (PWM_W_LOW_SIDE_POLARITY == ACTIVE_HIGH)
				LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
			#else
				LS_C_PORT->ODR |= LS_C_PIN;
			#endif
		}
		#endif
}
#endif
/* --- MC_COM END --- */


void MC_GetDelayCoef(u16 Motor_Frequency)
{
  u8 BEMF_FactorOfRising,BEMF_FactorOfFalling;
  
  if (Motor_Frequency <= Freq_Min) 
  {
    BEMF_FactorOfRising  = Rising_Fmin;
    BEMF_FactorOfFalling = Falling_Fmin;
  } 
  else if (Motor_Frequency <= F_1) 
  {    
    BEMF_FactorOfRising  = (u8)(Rising_Fmin  + (s32)(alpha_Rising_1 *(Motor_Frequency-Freq_Min)>>10)); 
    BEMF_FactorOfFalling = (u8)(Falling_Fmin + (s32)(alpha_Falling_1*(Motor_Frequency-Freq_Min)>>10));
  } 
  else if (Motor_Frequency <= F_2) 
  { 
    BEMF_FactorOfRising  = (u8)(Rising_F_1  + (s16)(alpha_Rising_2 *(Motor_Frequency-F_1)>>10)); 
    BEMF_FactorOfFalling = (u8)(Falling_F_1 + (s16)(alpha_Falling_2*(Motor_Frequency-F_1)>>10));
  } 
  else if (Motor_Frequency <= Freq_Max) 
  {    
    BEMF_FactorOfRising  = (u8)(Rising_F_2  + (u16)(alpha_Rising_3 *(Motor_Frequency-F_2)>>10)); 
    BEMF_FactorOfFalling = (u8)(Falling_F_2 + (u16)(alpha_Falling_3*(Motor_Frequency-F_2)>>10));
  } 
  else 
  { 
    BEMF_FactorOfRising  = Rising_Fmax ;
    BEMF_FactorOfFalling = Falling_Fmax;
  }

  MC_Attr.pMotorVar->bRising_Delay  = BEMF_FactorOfRising;
  MC_Attr.pMotorVar->bFalling_Delay = BEMF_FactorOfFalling;
}


void dev_driveUpdate(void)
{
  vtimer_ConfigTimer(VTIM_DEV_DUTY_UPDATE,SPEED_PID_SAMPLING_TIME,(void*)&dev_driveUpdate);
  #if (CURRENT_CONTROL_MODE == VOLTAGE_MODE)
    #if (SPEED_CONTROL_MODE == CLOSED_LOOP)
    MC_Attr.pBLDC_Struct->pBLDC_Var->hDuty_cycle = Set_Duty( MC_Attr.MT_Speed.DutyCycleCounts_reg );
    #else
    Set_Duty(MC_Attr.MT_Speed.DutyCycleCounts_reg);
    #endif
  #endif
}

/*-----------------------------------------------------------------------------
ROUTINE Name : Set_Duty

Description:    This is the update routine of the PWM duty cycle -> feed MCPUH/L
Input is the new duty to be set express in Timer counts

Comments:   Used in Voltage Mode
-----------------------------------------------------------------------------*/
u16 Set_Duty(u16 duty)
{
  u16 time;
	
  // Adjust Delay coefficient
  DelayCoefAdjust();

  if( MC_Attr.Zero_Detection_Type == Zero_DetectOfPWMOff )
  {
    if (duty > hMaxDutyCnt)
    {
      duty = hMaxDutyCnt;   
    }

    //set dead time 
		//BDTR |= MC_Attr.hCntDeadDtime & 0xFF;
		//TIM1->BDTR = BDTR;
		EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
												EPWM_CH_2_MSK | EPWM_CH_3_MSK |
												EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
												(MC_Attr.hCntDeadDtime & 0x3FF)); /*开启死区*/
  }
  else
  {
    //adjust deadtime generator to get smaller off time than deadtime allows
    time = hArrPwmVal - duty;
    if( time >= MC_Attr.hCntDeadDtime )
    {
			//BDTR |= MC_Attr.hCntDeadDtime & 0xFF;
			//TIM1->BDTR = BDTR;
			EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
												EPWM_CH_2_MSK | EPWM_CH_3_MSK |
												EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
												(MC_Attr.hCntDeadDtime & 0x3FF)); /*开启死区*/
    }
    else
    {
      if( time <= 16 )
      {
        // if less than 1us then turn off deadtime generator
				//TIM1->BDTR &= 0xFF00;
				EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
												EPWM_CH_2_MSK | EPWM_CH_3_MSK |
												EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
												0); /*开启死区*/
      }
      else
      {
				//BDTR |= time & 0xFF;
				//TIM1->BDTR = BDTR;
				EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
												EPWM_CH_2_MSK | EPWM_CH_3_MSK |
												EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
												(time & 0x3FF)); /*开启死区*/
      }
    }

    if( duty > hArrPwmVal )
    {
        //set to 100%
        duty = hArrPwmVal;
    }
  }

	EPWM_ConfigChannelSymDuty(EPWM0, duty);					/*EPWM0通道的占空比 = 0%*/
	EPWM_ConfigChannelSymDuty(EPWM2, duty);					/*EPWM0通道的占空比 = 0%*/
	EPWM_ConfigChannelSymDuty(EPWM4, duty);					/*EPWM0通道的占空比 = 0%*/

  MC_Attr.MT_Speed.DutyCycleCounts_reg = duty;
	
  return duty;
}   


void DelayCoefAdjust(void)
{
  ADC_Attr.BEMF_t.BEMF_FactorOfRising  = MC_Attr.pBLDC_Struct->pBLDC_Var->bRising_Delay;
  ADC_Attr.BEMF_t.BEMF_FactorOfFalling = MC_Attr.pBLDC_Struct->pBLDC_Var->bFalling_Delay;
}

#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
void LS_GPIO_MANAGE(void)
{		
  if ((LS_Steps[Current_Step] & LS_A) == 0)
  {
    // Deactivate A
    LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
  } else
  {
    // Activate A
    LS_A_PORT->ODR |= LS_A_PIN;
  }
  
  if ((LS_Steps[Current_Step] & LS_B) == 0)
  {
    // Deactivate B
    LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
  } else
  {
    // Activate B
    LS_B_PORT->ODR |= LS_B_PIN;
  }
  
  if ((LS_Steps[Current_Step] & LS_C) == 0)
  {
    // Deactivate C
    LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
  } else
  {
    // Activate C
    LS_C_PORT->ODR |= LS_C_PIN;
  }
}

void LS_GPIO_OFF(void)
{
  // Deactivate A
  LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
  // Deactivate B
  LS_B_PORT->ODR &= (u8)(~LS_B_PIN);
  // Deactivate C
  LS_C_PORT->ODR &= (u8)(~LS_C_PIN);
}

void LS_GPIO_BRAKE(void)
{
  // Deactivate A
  LS_A_PORT->ODR &= (u8)(~LS_A_PIN);
  // Activate B
  LS_B_PORT->ODR |= LS_B_PIN;
  // Activate C
  LS_C_PORT->ODR |= LS_C_PIN;
}

void LS_GPIO_BOOT(void)
{
  // Activate A
  LS_A_PORT->ODR |= LS_A_PIN;
  // Activate B
  LS_B_PORT->ODR |= LS_B_PIN;
  // Activate C
  LS_C_PORT->ODR |= LS_C_PIN;
}
#endif

