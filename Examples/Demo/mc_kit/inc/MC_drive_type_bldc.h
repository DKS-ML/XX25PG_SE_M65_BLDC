#ifndef __MC_DRIVE_H__
#define __MC_DRIVE_H__

/* Includes ------------------------------------------------------------------ */
#include "MC_type.h"
#include "MC_type_bldc.h"
#include "MC_PowerStageParameter.h" 
#include "MC_ControlStageParameter.h" 

/* Exported define ----------------------------------------------------------- */	
#if ((LOWSIDE_PWM_OUTPUT_ENABLE == 0) && (FAST_DEMAG != 0))
#error "Invalid configuration: Is not possible to enable the FAST_DEMAG option with LS_GPIO_CONTROL"
#endif

//BIT
#define BIT0 0x01
#define BIT1 0x02
#define BIT2 0x04
#define BIT3 0x08
#define BIT4 0x10
#define BIT5 0x20
#define BIT6 0x40
#define BIT7 0x80

#define ARR_CURRENT_REF_TIM     500

#define MILLIAMP_TOCNT(ma)      (((((u32)ma * RS_M)/1000) * AOP * (u32)ARR_CURRENT_REF_TIM)/5000)

#define ADC_TOMILLIAMP(adc)     ((((u32)adc * 1000 * 1000) / ((u32)4096 * AOP * RS_M)) * EXPECTED_MCU_VOLTAGE)

#define MILLIAMP_TOADC(ma)			(((((u32)ma * RS_M)/1000) * AOP * 4096 )/(EXPECTED_MCU_VOLTAGE*1000))

#define AMPERE_TOADC(A)					((((u32)A * RS_M) * AOP * 4096 )/(EXPECTED_MCU_VOLTAGE*1000))

#define NUMBER_PHASE_STEPS      6

//select PWM mode 1, OC1 preload enabled, OCxCE enabled.
#define CCMR_PWM        (BIT6|BIT5|BIT3)
//select PWM mode 2, OC1 preload enabled, OCxCE enabled. Low Side 
#define CCMR_PWM_LS     (BIT6|BIT5|BIT3) 
//select OCREF - Forced Inactive, OC1 preload enabled (LS Off, HS On) X_COMP mode 
#define CCMR_LOWSIDE    (BIT6|BIT3)
//select OCREF - Forced Active, OC1 preload enabled (LS ON, HS Off) X_COMP mode 
#define CCMR_HIGHSIDE   (BIT6|BIT4|BIT3)

#define PWM_POL_LS_A    0
#define PWM_POL_HS_A    0
#define PWM_POL_A       PWM_POL_LS_A|PWM_POL_HS_A

#define PWM_POL_LS_B    0
#define PWM_POL_HS_B    0
#define PWM_POL_B       PWM_POL_LS_B|PWM_POL_HS_B

#define PWM_POL_LS_C    0
#define PWM_POL_HS_C    0
#define PWM_POL_C       PWM_POL_LS_C|PWM_POL_HS_C

#define A_ON            (BIT0|PWM_POL_A) // PWM mode on High Side
#define A_ON_LS         (BIT2|PWM_POL_A) // PWM mode on Low Side
#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)//IO
#define A_COMP					(PWM_POL_A)
#else
#define A_COMP					(BIT2|BIT0|PWM_POL_A)
#endif
#define A_OFF           (PWM_POL_A)

#define B_ON            (BIT4|PWM_POL_B) // PWM mode on High Side
#define B_ON_LS         (BIT6|PWM_POL_B) // PWM mode on Low Side
#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)//IO
#define B_COMP 					(PWM_POL_B)
#else
#define B_COMP 					(BIT6|BIT4|PWM_POL_B)
#endif
#define B_OFF           (PWM_POL_B)

#define C_ON            (BIT0|PWM_POL_C) // PWM mode on High Side
#define C_ON_LS         (BIT2|PWM_POL_C) // PWM mode on Low Side
#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)//IO
#define C_COMP 					(PWM_POL_C)
#else
#define C_COMP 					(BIT2|BIT0|PWM_POL_C)
#endif
#define C_OFF           (PWM_POL_C)

#define D_ON            (BIT4) // PWM mode on High Side
#define D_OFF           (0)

/////////////////////////////////////

#define MASKD0				0x0001
#define MASKD1				0x0002
#define MASKD2				0x0004
#define MASKD3				0x0008
#define MASKD4				0x0010
#define MASKD5				0x0020

#define MASKEN0				0x0100
#define MASKEN1				0x0200
#define MASKEN2				0x0400
#define MASKEN3				0x0800
#define MASKEN4				0x1000
#define MASKEN5				0x2000

#if BKIN
#define DEV_BKIN        TIM_Break_Enable
#else
#define DEV_BKIN        TIM_Break_Disable
#endif

#if (BKIN_POLARITY == ACTIVE_HIGH)
#define DEV_BKIN_POLARITY       TIM_BreakPolarity_High
#else
#define DEV_BKIN_POLARITY       TIM_BreakPolarity_Low
#endif

#define SAMPLING_POINT_DURING_TOFF_CNT		(u16)(((u32)SAMPLING_POINT_DURING_TOFF * MC_FREQ_MHZ)/1000) // cnt before ARR
#define SAMPLING_POINT_DURING_TON_CNT			(u16)(((u32)SAMPLING_POINT_DURING_TON  * MC_FREQ_MHZ)/1000) // cnt after ARR

#define MINIMUM_CONSECTIVE_ZERO_CROSS_STARTUP			24
#define MINIMUM_CONSECTIVE_ZERO_CROSS_RUNNING			12

#define MINIMUM_CONSECTIVE_KNEE_CROSS			30

#define CAP_STEP_NUM											6 // Do not change this value

#define BEMF_RISE_DELAY_FACTOR  	64 // Strtup values 128
#define BEMF_FALL_DELAY_FACTOR  	64

// BEMF voltage treshold
#define BEMF_LEVEL_RISING_THRESHOLD			(u16)((BEMF_LEVEL_RISING_THRESHOLD_V  * 4096)/(EXPECTED_MCU_VOLTAGE))
#define BEMF_LEVEL_FALLING_THRESHOLD 		(u16)((BEMF_LEVEL_FALLING_THRESHOLD_V * 4096)/(EXPECTED_MCU_VOLTAGE))

//
#define PWR_BUS_VOLTAGE16							(u16)((PWR_BUS_VOLTAGE*(u32)4096)/BUSV_CONVERSION)
#define MAX_BUS_VOLTAGE16							(u16)((MAX_BUS_VOLTAGE*(u32)4096)/BUSV_CONVERSION)
#define MIN_BUS_VOLTAGE16							(u16)((MIN_BUS_VOLTAGE*(u32)4096)/BUSV_CONVERSION)
#define MAX_BUS_VOLTAGE16_HYSTERESIS	(u16)((MAX_BUS_VOLTAGE16/16)*15)
#define MIN_BUS_VOLTAGE16_HYSTERESIS  (u16)((MIN_BUS_VOLTAGE16/16)*17)

#define ToCMPxH(CMP,Value)      	( CMP = (u8)((Value >> 8 ) & 0xFF))
#define ToCMPxL(CMP,Value)      	( CMP = (u8)(Value & 0xFF) )

#define MOTOR_STALL_THRESHOLD   6//6

#define alpha_Rising_1      (s32)( ((s32)((s16)Rising_F_1 -(s16)Rising_Fmin )*1024) / (s32)(F_1-Freq_Min)  )
#define alpha_Falling_1     (s32)( ((s32)((s16)Falling_F_1-(s16)Falling_Fmin)*1024) / (s32)(F_1-Freq_Min) )

#define alpha_Rising_2      (s32)( ((s32)((s16)Rising_F_2 -(s16)Rising_F_1  )*1024) / (s32)(F_2-F_1) )
#define alpha_Falling_2     (s32)( ((s32)((s16)Falling_F_2-(s16)Falling_F_1 )*1024) / (s32)(F_2-F_1) )

#define alpha_Rising_3      (s32)( ((s32)((s16)Rising_Fmax -(s16)Rising_F_2 )*1024) / (s32)(Freq_Max-F_2) )
#define alpha_Falling_3     (s32)( ((s32)((s16)Falling_Fmax-(s16)Falling_F_2)*1024) / (s32)(Freq_Max-F_2) )

/* Exported enum ------------------------------------------------------------- */	
typedef enum { STARTUP_IDLE, STARTUP_BOOTSTRAP, STARTUP_ALIGN, STARTUP_START, STARTUP_RAMPING } StartUpStatus_t;
typedef enum { DRIVE_RESET, DRIVE_IDLE, DRIVE_STARTINIT, DRIVE_START, DRIVE_RUN, DRIVE_STOP, DRIVE_WAIT, DRIVE_FAULT } DriveState_t;

typedef enum { ADC_SYNC = 0x00, ADC_ASYNC = 0x01 } ADC_State_t;
typedef enum { ADC_InitOfUserSYNC, ADC_SampleOfUserSYNC, ADC_InitOfBEMF, ADC_SampleOfBEMF, ADC_InitOfCurrent, ADC_SampleOfCurrent } ADC_StateSync_t;

typedef enum { ACMP_BEMF_IDEL, ACMP_BEMF_SAMPLE } ACMP_BemfState_t;


typedef enum
{ 
	ADC_InitOfBUS							,
	ADC_SampleOfBUS						,
	ADC_InitOfTEMP							,
	ADC_SampleOfTEMP						,
	ADC_InitOfNeutralPoint		,
	ADC_SampleOfNeutralPoint	,
	ADC_InitOfUserASYNC			  ,
	ADC_SampleOfUserASYNC		  ,
	
} ADC_StateAsync_t;

typedef enum 
{ 
	ADC_IndexOfCurrent,
	ADC_IndexOfUserSYNC,
	ADC_IndexOfBUS,
	ADC_IndexOfTEMP,
	ADC_IndexOfNeutralPoint,
	ADC_IndexOfUserASYNC,
	SIZE_ADC_BUFFER 
	
} ADC_Sample_t;

typedef enum { BEMF_LEVEL_RISING = 0, BEMF_LEVEL_FALLING = 1 } BEMF_Level_t;

typedef enum {
	MC_StepMode						= 0x01, 
	MC_StartupFailed			= 0x02, 
	MC_OverCurrentFailed	= 0x04, 
	MC_ForcedStepAtLast		= 0x08, 
	MC_MotorStalled				= 0x10, 
} MC_Status_t;

typedef enum {
	PHASE_COMM  = 0,
	PHASE_DEMAG = 1, 
	PHASE_ZERO  = 2, 
} Phase_State_t;

typedef enum { Zero_DetectOfPWMOff = 0, Zero_DetectOfPWMOn = 1 } Z_DETECT_Type_t;
typedef enum { ALIGN_IDLE = 0, ALIGN_RAMP = 1, ALIGN_DONE = 2 } ALIGN_State_t;


/* Exported typedef ---------------------------------------------------------- */
typedef void (*Func)(void);

typedef struct
{
  u8  BEMF_Level;
  u32 ADC_Channel;
	
} BEMF_Step_s;

typedef struct 
{                 
  u8 CCMR_1;
  u8 CCMR_2;
  u8 CCMR_3;
  u8 CCER_1; 
  u8 CCER_2;
} Phase_Step_s;

typedef struct
{
	u16 counter_val;
	u32 cap_val;
	u8 cap_index;
	u8 first_cap;

	u8	bHztoRPM;
	u32	Counter_reg;
	u16	DutyCycleCounts_reg;
	
	u16	DutyCycle_Start;
	
} MT_Speed_t;

typedef struct
{
	u8  Zero_Cross_Index;
	u16 Zero_Cross_Time;
	u16 Zero_Cross_Time_old[8];
	u16 Previous_Zero_Cross_Time;
	u16 Average_Zero_Cross_Time;

	u8 Zero_Cross_Count;
	u8 Last_Zero_Cross_Count;
	
	u16 Zero_Sample_Count;
	
} Zero_Cross_t;

typedef struct
{
	u8 Align_State;
	u8 Align_Target;
	u8 Align_Index;
	
} Align_Struct_t;

typedef struct
{
	u8 BEMF_DebounceOfSample;
	u8 BEMF_FactorOfFalling;
	u8 BEMF_FactorOfRising;
	
} BEMF_Struct_t;

typedef struct
{
	u16 Commutation_Time;
	u16 Demag_Time;
	u16 LastSwitchedCom;
	
	u16 hTim_Cnt,hTim_Th;
	
	u32 Com_Cnt;
	
} COMM_Struct_t;

typedef struct
{
	StartUpStatus_t		StartUpStatus;
	DriveState_t     	DriveState;
	
	PBLDC_Struct_t		pBLDC_Struct;
	PBLDC_Var_t				pMotorVar;
	PBLDC_Const_t			pMotorConst;
	
	u16								hCntDeadDtime;
	
	MT_Speed_t				MT_Speed;
	
	u8								OpenLoopNum;
	
	u8								Current_Step;
	u8								Current_BEMF; 
	u32								Current_BEMF_Channel;
	
	u32 							tmp_TIM1_CCMR1;
	u32 							tmp_TIM1_CCMR2;
	u32								tmp_TIM1_CCER;
	u32								tmp_MASK;
	
	u8 								MTC_Status;
	u8 								Phase_State;
	
	Zero_Cross_t			ZC_Attr;
	
	u8 								Zero_Detection_Type;
	
	Align_Struct_t		Align_t;
	u8 								Ramp_Step;
	
	COMM_Struct_t			COMM_t;
	
	u8 								Motor_Stall_Count;
	
	u8 								bValidatedMeasuredSpeed;
	
	u16 							HWerrorOccurred_reg,
										HWerrorActual_reg;
	
} MC_Struct_t;

typedef struct
{
	ADC_State_t					ADC_State;
	
	ADC_StateSync_t			ADC_StateSync;
	
	ADC_StateAsync_t		ADC_StateAsync;
	
	u16									hNeutralPoint;
	BEMF_Struct_t				BEMF_t;
	
	u16									ADC_Buffer[ SIZE_ADC_BUFFER ];
	
} ADC_Struct_t;

typedef struct
{
	ACMP_BemfState_t		ACMP_BemfState;
	
	BEMF_Struct_t				BEMF_t;
	
} ACMP_Struct_t;

typedef struct
{
	s8 	SpeedInversely;
	s16 SpeedStartStop;
	s16 SpeedShift;
	
} Accelerator_Struct_t;
	
/* Exported constants -------------------------------------------------------- */
/* Exported macro ------------------------------------------------------------ */
/* Exported variables -------------------------------------------------------- */
extern MC_Struct_t		MC_Attr;
extern ADC_Struct_t		ADC_Attr;
extern ACMP_Struct_t	ACMP_Attr;
extern Accelerator_Struct_t		Acce_Attr;

/* Exported functions -------------------------------------------------------- */
void dev_driveInit(void);
void dev_driveIdle(void);
MC_FuncRetVal_t dev_driveStartUpInit(void);
MC_FuncRetVal_t dev_driveStartUp(void);
MC_FuncRetVal_t dev_driveRun(void);
MC_FuncRetVal_t dev_driveStop(void);
MC_FuncRetVal_t dev_driveWait(void);
MC_FuncRetVal_t dev_driveFault(void);

MC_FuncRetVal_t devChkHWErr(void);
MC_FuncRetVal_t devChkHWErrEnd(void);
void devChkHWErrClr(void);

void StopMotor( void );
void BrakeMotor( void );
u8 BootStrap(void);
u8 AlignRotor( void );
void StartMotor( void );

void ComHandler(void);
void Commutate_Motor( void );

u16  MC_GetSpeed(void);
void MC_Drive(void);
void MC_GetDelayCoef(u16 Motor_Frequency);
void dev_driveUpdate(void);

u16  Set_Duty(u16 duty);
void DelayCoefAdjust(void);

#if (LOWSIDE_PWM_OUTPUT_ENABLE == 0)
void LS_GPIO_MANAGE(void);
void LS_GPIO_OFF(void);
void LS_GPIO_BRAKE(void);
void LS_GPIO_BOOT(void);
#endif

void User_setpwm(s8 duty);
void Init_TIM1( void );
void Init_ADC( void );
void ADC_AppManager( void );
void GetCurrent(void);
void GetUserSyncAdc(void);
void GetBusVoltage(void);
void GetTemperature(void);
void GetNeutralPoint(void);
void GetUserAsyncAdc(void);
bool GetStepTime(void);
void SpeedMeasurement(void);

void Enable_SampleOfBEMF( void );
void Enable_SampleOfCurrent( void );
void Enable_SampleOfUserSync( void );

void MC_BEMF_SetSamplePoint(void);
void MC_Current_SetSamplePoint(void);
void MC_User_Sync_SetSamplePoint(void);

#endif  /* __MC_DEV_DRIVE_H__ */
