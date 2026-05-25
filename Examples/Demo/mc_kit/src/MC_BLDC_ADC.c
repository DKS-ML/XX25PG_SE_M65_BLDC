#include "MC_drive_type_bldc.h"
#include "MC_PlatformParameter_bldc.h"

#include "vtimer.h" 						
#include "MC_timers_type_bldc.h"
#include "MC_motor_type_bldc.h"				
#include "MC_MotorParameter_bldc.h"  
#include "MC_DriveParameter_bldc.h"  
#include "MC_PowerStageParameter.h" 	
#include "MC_ControlStageParameter.h" 
#include "MC_Faults.h" 

/*private prototypes ******************************************************/
static const u16 hArrPwmVal = ((u16)((MC_FREQ_MHZ * (u32)1000000)/PWM_FREQUENCY));
static const u16 hMaxDutyCnt = hArrPwmVal - (((u32)MC_FREQ_MHZ * MINIMUM_OFF_TIME)/1000);

u16 hDutyCntTh;
s16 UserSetPWM;
u16 cur_offset;

//#define ADC_VREF                         (3.3)
//#define ADC_TEMP_BASE                    (1.26)
//#define ADC_TEMP_SLOPE                   (-0.00423)

//NTC B=3950 0-109°数据表
uint16_t RT_Table[110] = {
	32814, 31179, 29636, 28178, 26800, 25497, 24263, 23096, 21992, 20947, /*0-9*/ 
	19958, 19022, 18135, 17294, 16498, 15742, 15025, 14345, 13699, 13086, /*10-19*/ 
	12504, 11951, 11426, 10926, 10452, 10000, 9570, 9162, 8773, 8402, /*20-29*/ 
	8049, 7713, 7393, 7088, 6797, 6520, 6255, 6003, 5762, 5532, /*30-39*/ 
	5313, 5103, 4903, 4711, 4529, 4354, 4187, 4027, 3874, 3728, /*40-49*/ 
	3588, 3454, 3326, 3203, 3086, 2973, 2865, 2761, 2662, 2567, /*50-59*/ 
	2476, 2388, 2304, 2224, 2146, 2072, 2001, 1932, 1866, 1803, /*60-69*/ 
	1742, 1684, 1628, 1574, 1522, 1472, 1424, 1378, 1333, 1290, /*70-79*/ 
	1249, 1209, 1171, 1134, 1099, 1065, 1032, 1000, 969, 940, /*80-89*/ 
	911, 884, 857, 831, 807, 783, 760, 738, 716, 695, /*90-99*/
	675, 656, 637, 619, 602, 585, 569, 553, 538, 523, /*100-109*/
};

/* ==== USER FUNCTION START =====*/
/***************************************************************************
 ** \brief	 SPI_Master_Mode
 **
 ** \param [in]  none   
 ** \return none
 ** \note
***************************************************************************/
void SPI_Master_Mode(void)
{
	/*
	(1)设置SSP的时钟
	*/
	CGC_PER12PeriphClockCmd(CGC_PER12Periph_SPI,ENABLE);		/*开启SSP模块时钟*/
	SSP_ConfigClk(3,2);												/*Fapb = 64Mhz,  sclk = 8Mhz*/								
	/*
	(2)设置SSP 为SPI模式
	*/							
	SSP_ConfigRunMode(SSP_FRAME_SPI,SSP_CPO_1,SSP_CPHA_1,SSP_DAT_LENGTH_8);	/*设置为SPI模式*/																		
	/*
	(3)设置SPI 控制模式
	*/
	SSP_EnableMasterMode();							/*设置SPI为主控模式*/
	SSP_DisableMasterAutoControlCS();			
	/*
	(4)设置SPI IO
	*/
//	GPIO_PinAFOutConfig(P03CFG,IO_OUTCFG_P03_SCK);
//	GPIO_Init(PORT0,PIN3,OUTPUT);
//	
//	GPIO_PinAFOutConfig(P04CFG,IO_OUTCFG_P04_MISO);
//	GPIO_Init(PORT0,PIN4,INPUT);	
	
	GPIO_PinAFOutConfig(P05CFG,IO_OUTCFG_P05_MOSI);
	GPIO_Init(PORT0,PIN5,OUTPUT);	
//	CGC->RSTM = 1;
//	GPIO_PinAFOutConfig(P02CFG,IO_OUTCFG_P02_SSIO);
//	GPIO_Init(PORT0,PIN2,OUTPUT);	
	/*
	(5)开启SPI
	*/	
	SSP_Start();
}

void BSP_Config(void)
{
	CGC->RSTM = 1;
	
	/*
	P26-KEY_ON 设置为上拉输入模式
	*/
	GPIO_Init(PORT2,PIN6,PULLUP_INPUT);	
	
	/*
	P25-KEY_R1 设置为上拉输入模式
	*/		
//	GPIO_Init(PORT2,PIN5,PULLUP_INPUT);	
	
	/*
	P23-KEY_R2 设置为上拉输入模式
	*/		
//	GPIO_Init(PORT2,PIN3,PULLUP_INPUT);	
	
	/*
	P26-IN_CHECK 设置为下拉输入模式
	*/		
//	GPIO_Init(PORT2,PIN6,PULLDOWN_INPUT);	
	
	/*
	P00-CHG_STATE 设置为上拉输入模式
	*/		
//	GPIO_Init(PORT0,PIN0,PULLUP_INPUT);	
	
	/*
	P27-CHG_EN 设置为不带上拉开漏输出模式
	*/		
//	GPIO_Init(PORT2,PIN7,OPENDRAIN_OUTPUT);	
	
	/*
	P02-SYS_PWR 设置为推挽输出模式
	*/
//	GPIO_Init(PORT0,PIN2,OUTPUT);	
//	PORT_ClrBit(PORT0,PIN2);
	//PORT_SetBit(PORT0,PIN2);
	
	/*
	P32-DIN WS2812B
	*/
//	SPI_Master_Mode();
}

void User_setpwm(s8 duty)
{
	if(duty > 100) duty = 100;
	if(duty <-100) duty =-100;
	
	UserSetPWM = UNIT_SPEED_RPM*duty;
}
/* ==== USER FUNCTION END =====*/

void ACMP_ACMP0_Config(void)
{
	/*
	(0)开启ACMP模块时钟
	*/
	CGC_PER13PeriphClockCmd(CGC_PER13Periph_ACMPEN,ENABLE);	

	/*
	(1)配置ACMP IO口
	*/
	GPIO_Init(PORT2,PIN0,ANALOG_INPUT);/*设置P20为ACMP C0P0正端输入*/
	GPIO_Init(PORT2,PIN1,ANALOG_INPUT);/*设置P21为ACMP C0P1正端输入*/
	GPIO_Init(PORT2,PIN2,ANALOG_INPUT);/*设置P22为ACMP C0P2正端输入*/
	//GPIO_Init(PORT2,PIN3,ANALOG_INPUT);/*设置P23为ACMP C0N负端输入*/

	//GPIO_Init(PORT0,PIN5,OUTPUT);/*设置P05为ACMP 输出C0O*/
	//GPIO_PinAFInConfig(P05CFG,IO_OUTCFG_P05_C0_O);

	/*
	(2)模拟比较器0中心点选择使能
	*/	
	ACMP0_CenterAliagn_Enable();
	/*
	(3)设置ACMP0 正端输入
	*/
	ACMP_ConfigPositive(ACMP0,ACMP_POSSEL_P2);
	/*
	(4)设置ACMP0 负端输入 
	*/	
	ACMP_ConfigNegative(ACMP0,ACMP_NEGSEL_BEF_N);		/*负端选择ACMP N*/
	/*
	(5)使能ACMP输出 
	*/
	ACMPOut_Enable(ACMP0);

	/*
	(6)开启滤波输出
	*/
	ACMP_Filter_Config( ACMP0,ENABLE,ACMP_NFCLK_257_TSYS); /* >=2us 正常, <1us 异常*/
	/*
	(7)正相输出
	*/
	//ACMP_Polarity_Config( ACMP0,ACMP_POL_Pos);
	/*
	(8)关闭事件输出
	*/
	ACMP_DisableEventOut(ACMP0);

	/*
	(9)设置中断
	*/
	ACMP_ConfigEventAndIntMode(ACMP0,ACMP_EVENT_INT_RISING);	/*上升沿触发中断与事件，中断触发方式与事件触发方式共用*/	
	ACMP_EnableInt(ACMP0);
	NVIC_EnableIRQ(ACMP_IRQn);
	/*
	(10)设置中断优先级
	*/	 	 
	NVIC_SetPriority(ACMP_IRQn,1); /*优先级0~3， 0最高、3最低*/

	/*
	(11)设置迟滞
	*/
	//ACMP_DisableHYS(ACMP0);
	ACMP_EnableHYS( ACMP0 ,ACMP_HYS_BOUTH, ACMP_HYS_S_10);
	/*
	(12)开启ACMP0
	*/
	ACMP_Start(ACMP0);
}

void ACMP_IRQHandler(void)
{
	if(ACMP_GetIntFlag(ACMP0))
	{
		ACMP_ClearIntFlag(ACMP0);	

		#ifdef SENSORLESS
		switch( ACMP_Attr.ACMP_BemfState )
		{
			case ACMP_BEMF_IDEL:
			default:
				break;
			
			case ACMP_BEMF_SAMPLE: 
			//detect zero crossing 
			if (MC_Attr.Ramp_Step >= FORCED_STATUP_STEPS)
			{
					if(GetStepTime() == true)
					{
						MC_Attr.ZC_Attr.Zero_Sample_Count++;
						
						SpeedMeasurement();
					
						ComHandler();
					}
			}
			break;
		}
		#endif
	}		
}

void PGA_PGA0_Config(void)
{
	/*
	(1)设置PGA 时钟
	*/
	CGC_PER13PeriphClockCmd(CGC_PER13Periph_PGA0EN,ENABLE);	
	/*
	(2)设置PGA 参考电压
	*/	
	PGA_VrefCtrl(PGA0x,VrefHalf);
	/*
	(3)设置PGA 输出
	*/		
	PGA_EnableOutput(PGA0x);
	
	/*
	(4)设置PGA 增益
	*/	
	PGA_ConfigGain(PGA0x,PGA_GAIN_15);		
	/*
	(5)设置PGA输出电阻选择
	*/	
	PGA0_ConfigResistorPAD(PGA_R_10K);
	/*
	(6)设置PGA模式
	*/	
	PGA_ModeSet(PGA0x,PgaDiffer);

	/*
	(7)开启PGA
	*/
	PGA_Start(PGA0x);

}

void PGA_PGA1_Config(void)
{
	/*
	(1)设置PGA 时钟
	*/
	CGC_PER13PeriphClockCmd(CGC_PER13Periph_PGA1EN,ENABLE);	
	/*
	(2)设置PGA 参考电压
	*/	
	PGA_VrefCtrl(PGA1x,VrefHalf);
	/*
	(3)设置PGA 输出
	*/		
	//PGA_EnableOutput(PGA1x);
	
	/*
	(4)设置PGA 增益
	*/	
	PGA_ConfigGain(PGA1x,PGA_GAIN_15);		
	/*
	(5)设置PGA输出电阻选择
	*/	
	//PGA0_ConfigResistorPAD(PGA_R_10K);
	/*
	(6)设置PGA模式
	*/	
	PGA_ModeSet(PGA1x,PgaSingle);

	/*
	(7)开启PGA
	*/
	PGA_Start(PGA1x);

}

/*****************************************************************************
 ** \brief	ADC1_Config
 **			
 ** \param [in] none
 ** \return  none
 ** \note	
*****************************************************************************/
void ADC1_Config(void)
{
	/*
	(0)设置ADC1时钟
	*/
	CGC_PER13PeriphClockCmd(CGC_PER13Periph_ADCEN,ENABLE);
	
	ADC_ConfigRunMode(ADC_MODE_HIGH,ADC_CONVERT_CONTINUOUS,ADC_CLK_DIV_4,10);	/*连续模式+高速模式+4分频+10.5 ADCClk采样保持时间*/
	
	ADC_ConfigChannelSwitchMode(ADC_SWITCH_HARDWARE);	/*硬件自动切换*/
	
	ADC_DisableChargeAndDischarge();					/*关闭充电\放电功能*/
	
	ADC_ConfigVREF(ADC_VREFP_AVREFP);		/*设置参考源为ADCLDO输出*/

	/*
	(1)配置ACMP IO口
	*/
	GPIO_Init(PORT2,PIN5,ANALOG_INPUT);	
	GPIO_Init(PORT0,PIN2,ANALOG_INPUT);	
	
	/*
	(2)设置ADC1通道使能
	*/	
	ADC_EnableScanChannel(ADC_BUS_CHANNEL);						/*触发的通道选择AN17 */	
	ADC_EnableScanChannel(ADC_CURRENT_CHANNEL);
	//ADC_EnableScanChannel(ADC_NEUTRAL_POINT_CHANNEL);
	ADC_EnableScanChannel(ADC_TEMP_CHANNEL);	/*选择AN22*/			
	ADC_SelAN22Source(ADC_AN22_SEL_TS);
	
	/*
	(4)设置ADC1中断
	*/
	//ADC_EnableChannelInt(ADC1_CH_17_MSK);						/*开AN13转换中断*/	
	//NVIC_EnableIRQ(ADC_IRQn);
	/*
	(5)设置优先级
	*/	
	NVIC_SetPriority(ADC_IRQn,2);					/*优先级0~3， 0最高、3最低*/	
	/*
	(6)开启ADC1
	*/		
	ADC_Start();
	
	ADC_Attr.ADC_StateSync = ADC_InitOfUserSYNC;
	ADC_Attr.ADC_StateAsync= ADC_InitOfBUS;
	ADC_Attr.ADC_State = ADC_SYNC;
		
	#if (BEMF_SAMPLING_MODE_CONFIG_METHOD == BEMF_SAMPLING_MODE_CONFIG_MIXED)
	hDutyCntTh = (u16)(((u32)hArrPwmVal*DUTY_CYCLE_TH_TON)/100);
	#endif
}

void ADCLDO_Init(void)
{
	/*
	(1)设置ADCLDO时钟
	*/
	CGC_PER13PeriphClockCmd(CGC_PER13Periph_ADCLDO,ENABLE);
	
	/*
	(2)设置ADCLDO输出
	*/
	ADCLDO_OutVlotageSel(ADCLDO_OutV_4d2);
	
	/*
	(3)使能ADCLDO
	*/
	ADCLDO_Enable();
			
}

void Init_ADC( void )
{
	BSP_Config();
	
	ACMP_ACMP0_Config();
	
	ADCLDO_Init();
	
	PGA_PGA0_Config();
	
	ADC1_Config();
}


void ADC_AppManager( void )
{
  vtimer_ConfigTimer(VTIM_ADC_SAMPLE,ADC_SAMPLE_TIMEOUT,(void*)&ADC_AppManager);
  
	if(!ADC_IS_BUSY())
	{	
		ADC_Go();
	}
	GetCurrent();
	//GetUserSyncAdc();
	GetBusVoltage();
//	GetTemperature();
	//GetNeutralPoint();
	GetUserAsyncAdc();
}

u8 MT_StateIsIdle();
void GetCurrent(void)//10ms
{
  u16 data;
  static u32 LastVal_16 = 0;
  
	ADC_Attr.ADC_Buffer[ ADC_IndexOfCurrent ] = ADC_GetResult(ADC_CH_10);
  data = ADC_Attr.ADC_Buffer[ADC_IndexOfCurrent];
	
	LastVal_16 = (LastVal_16*15>>4)+data;
	data = LastVal_16>>4;
	
	if(MT_StateIsIdle())
	{
		cur_offset = data;
	} 
	
	data = (data >= cur_offset)?data - cur_offset:0;
	
  MC_SetCurrentMeasured((u16)ADC_TOMILLIAMP(data*0.81));

	if (data > MILLIAMP_TOADC(BUS_CURRENT_CONTINUE))
	{
			MC_Attr.HWerrorOccurred_reg |= OVER_CURRENT;
	}
}


void GetUserSyncAdc(void)
{
  u16 hSyncUserAdc;
  
  __disable_irq();
  hSyncUserAdc = ADC_Attr.ADC_Buffer[ADC_IndexOfUserSYNC];
  __enable_irq();
	
}


void GetBusVoltage( void )
{
		u16 data;
		static u32 LastVal_8 = PWR_BUS_VOLTAGE16<<3;
		
		ADC_Attr.ADC_Buffer[ ADC_IndexOfBUS ] = ADC_GetResult(ADC_CH_15);
		data = ADC_Attr.ADC_Buffer[ ADC_IndexOfBUS ];
	
		LastVal_8 = (LastVal_8*7>>3)+data;
		data = LastVal_8>>3;
		
		if (data > MAX_BUS_VOLTAGE16)
		{
				MC_Attr.HWerrorOccurred_reg |= BUS_OVERVOLTAGE;
				MC_Attr.HWerrorActual_reg |= BUS_OVERVOLTAGE;
		}
		else if (data < MAX_BUS_VOLTAGE16_HYSTERESIS)
		{
				MC_Attr.HWerrorActual_reg &= (u16)(~BUS_OVERVOLTAGE);
		}
		
		if (data < MIN_BUS_VOLTAGE16)
		{
			MC_Attr.HWerrorOccurred_reg |= BUS_UNDERVOLTAGE;
			MC_Attr.HWerrorActual_reg |= BUS_UNDERVOLTAGE;
		}
		else if (data > MIN_BUS_VOLTAGE16_HYSTERESIS)
		{
			MC_Attr.HWerrorActual_reg &= (u8)(~BUS_UNDERVOLTAGE);
		}
		
		MC_SetBusVoltage((u16)((data * BUSV_CONVERSION * 1000)/4096));
}

void GetTemperature(void)
{
	u16 data;
	u16 RT;
	u8 temp;
	static u32 LastVal_8 = 4876<<2;
	
	ADC_Attr.ADC_Buffer[ ADC_IndexOfTEMP ] = ADC_GetResult(ADC_CH_9);
  data = ADC_Attr.ADC_Buffer[ ADC_IndexOfTEMP ];
	
	LastVal_8 = (LastVal_8*7>>3)+data;
	data = LastVal_8>>3;
	
	//temp = (ADC_TEMP_BASE - (double)data * ADC_VREF / 4096) / ADC_TEMP_SLOPE + 25;
	
	//5V=4876,R10k=10000
	//RT=ADCV/(5V-ADCV)*R10k
	RT = (u32)data *10000 /(4876-data);

	for(temp=0;temp<109;temp++)
	{
		if(RT >= RT_Table[temp])break;
	}
	
	if (temp > NTC_THRESHOLD_C)
	{
			MC_Attr.HWerrorOccurred_reg |= HEATSINK_TEMPERATURE;
			MC_Attr.HWerrorActual_reg |= HEATSINK_TEMPERATURE;
	}
	else if (temp < NTC_THRESHOLD_C-NTC_HYSTERIS_C)
	{
			MC_Attr.HWerrorActual_reg &= (u16)(~HEATSINK_TEMPERATURE);
	}

	MC_SetHeatsinkTemperature(temp);
}

void GetNeutralPoint(void)
{
  u16 data;

  __disable_irq();
  data = ADC_Attr.ADC_Buffer[ ADC_IndexOfNeutralPoint ];
  __enable_irq();

  ADC_Attr.hNeutralPoint = data>>1;
}

void GetUserAsyncAdc(void)//10ms
{
  u16 hAsyncUserAdc;
  s16 UserSetSpeed;
  s16 TargetSpeed;
	
  hAsyncUserAdc = ADC_Attr.ADC_Buffer[ADC_IndexOfUserASYNC];
  
  // Call User defined function with hUserAdc parameter
	UserSetSpeed = UserSetPWM;//MAX_SPEED_RPM;

	if(Acce_Attr.SpeedInversely == -1)UserSetSpeed = 0;
 
	if(MC_Attr.bValidatedMeasuredSpeed == 0)
  {
    if(UserSetSpeed > 0)
    {
      UserSetSpeed = START_SPEED_RPM;
			Acce_Attr.SpeedStartStop = UserSetSpeed;
      Acce_Attr.SpeedShift = UserSetSpeed;
    }
  }
	
	if(Acce_Attr.SpeedStartStop < (UserSetSpeed>>2))
  {
//    Acce_Attr.SpeedStartStop += (UserSetSpeed>>10);
		Acce_Attr.SpeedStartStop++;
  } else if(Acce_Attr.SpeedStartStop < UserSetSpeed)
  {
//    Acce_Attr.SpeedStartStop += (UserSetSpeed>>8);
		Acce_Attr.SpeedStartStop++;
  } else
  {
    if(UserSetSpeed == 0)
		{
			if(Acce_Attr.SpeedStartStop > MIN_SPEED_RPM)
			{
//				Acce_Attr.SpeedStartStop -= (Acce_Attr.SpeedStartStop>>1);
				Acce_Attr.SpeedStartStop-=2;
			} else
			{
				Acce_Attr.SpeedStartStop = 0;
			}
			
		} else
		{
			Acce_Attr.SpeedStartStop = UserSetSpeed;
		}
  }
  
  if(Acce_Attr.SpeedShift < Acce_Attr.SpeedStartStop)
  {
		if(Acce_Attr.SpeedShift < RISE_SPEED_RPM) {
			Acce_Attr.SpeedShift += 1;
		} else {
			Acce_Attr.SpeedShift += DETA_SPEED_RPM;
		}
		
  } else
  {
    if(Acce_Attr.SpeedStartStop == 0)
			Acce_Attr.SpeedShift = 0;
    else if(Acce_Attr.SpeedShift > Acce_Attr.SpeedStartStop + DETA_SPEED_RPM)
			Acce_Attr.SpeedShift -= DETA_SPEED_RPM;
  }
  
  TargetSpeed = Acce_Attr.SpeedShift;
  //TargetSpeed *= (HAL_GPIO_ReadPin(IO_FR_GPIO_Port, IO_FR_Pin))?-1:1;
  
  MC_SetTargetrotorspeed(TargetSpeed);
  
}


// This function capture the time into the Zero_Cross_Time vars
// express in number of PWM period occured from the last capture
bool GetStepTime(void)
{
  u16 cur_time;

//	MC_Attr.MT_Speed.counter_val = tmr_counter_value_get(TMR1);
  cur_time = MC_Attr.COMM_t.hTim_Cnt;
	
	if(cur_time < MC_Attr.ZC_Attr.Average_Zero_Cross_Time >> 2) return false;
	
	MC_Attr.COMM_t.hTim_Th -= MC_Attr.COMM_t.hTim_Cnt;
  // Reset counter
  MC_Attr.COMM_t.hTim_Cnt = 0;

	MC_Attr.ZC_Attr.Zero_Cross_Time = cur_time;
  MC_Attr.ZC_Attr.Zero_Cross_Count++;
	
	return true;
}

// This function manage the speed measurement using a buffer
void SpeedMeasurement(void)
{
  if (MC_Attr.MT_Speed.first_cap == 0)
  {
    MC_Attr.MT_Speed.first_cap = 1;
    MC_Attr.MT_Speed.cap_val = 0;
    MC_Attr.MT_Speed.cap_index = 0;
  }
  else
  {
    MC_Attr.MT_Speed.cap_val += MC_Attr.ZC_Attr.Zero_Cross_Time *MC_PWM_CCVAL + MC_Attr.MT_Speed.counter_val;
		//MC_Attr.MT_Speed.cap_val += MC_Attr.ZC_Attr.Zero_Cross_Time ;
    MC_Attr.MT_Speed.cap_index++;
    
    if (MC_Attr.MT_Speed.cap_index == CAP_STEP_NUM)
    {
      MC_Attr.MT_Speed.Counter_reg = MC_Attr.MT_Speed.cap_val;
      MC_Attr.MT_Speed.cap_val = 0;
      MC_Attr.MT_Speed.cap_index = 0;
    }
  }
}


void Enable_SampleOfBEMF( void )
{
  //Enable sampling of BEMF
  ADC_Attr.ADC_StateSync = ADC_InitOfBEMF;
}

void Enable_SampleOfCurrent( void )
{
  //Enable sampling of the current
  ADC_Attr.ADC_StateSync = ADC_InitOfCurrent;
}

void Enable_SampleOfUserSync( void )
{
  //allow application use of ADC
  ADC_Attr.ADC_StateSync = ADC_InitOfUserSYNC;
}

//
void MC_BEMF_SetSamplePoint(void)
{
	#if (BEMF_SAMPLING_MODE_CONFIG_METHOD == BEMF_SAMPLING_MODE_CONFIG_MIXED)
  if( MC_Attr.MT_Speed.DutyCycleCounts_reg < hDutyCntTh )//
  {
    MC_Attr.Zero_Detection_Type = Zero_DetectOfPWMOff;

    //set sample point xx us before Ton - during PWM-Off time
//    TIM1->CCR4 = hArrPwmVal-SAMPLING_POINT_DURING_TOFF_CNT;
  }
  else
  {
    MC_Attr.Zero_Detection_Type = Zero_DetectOfPWMOn;

    // set sampling point xx us after Ton + DeadTime - during PWM_On
//    TIM1->CCR4 = MC_Attr.hCntDeadDtime+SAMPLING_POINT_DURING_TON_CNT;

  }
	#endif
	
  #if (BEMF_SAMPLING_MODE_CONFIG_METHOD == BEMF_SAMPLING_MODE_CONFIG_TOFF)
  MC_Attr.Zero_Detection_Type = Zero_DetectOfPWMOff;

  // set sampling point xx us before Ton - during PWM_Off
	TIM1->CCR4 = hArrPwmVal-SAMPLING_POINT_DURING_TOFF_CNT;
  #endif
	
  #if (BEMF_SAMPLING_MODE_CONFIG_METHOD == BEMF_SAMPLING_MODE_CONFIG_TON)
  MC_Attr.Zero_Detection_Type = Zero_DetectOfPWMOn;

  // set sampling point xx us after Ton + DeadTime - during PWM_On
	TIM1->CCR4 = MC_Attr.hCntDeadDtime+SAMPLING_POINT_DURING_TON_CNT;
  #endif
}


//
void MC_Current_SetSamplePoint(void)
{
  // set sampling point xx us after Ton + DeadTime - during PWM_On
//	TIM1->CCR4 = MC_Attr.hCntDeadDtime+SAMPLING_POINT_DURING_TON_CNT;
}

//
void MC_User_Sync_SetSamplePoint(void)
{
  // set sampling point xx us after Ton + DeadTime - during PWM_On
//	TIM1->CCR4 = MC_Attr.hCntDeadDtime+SAMPLING_POINT_DURING_TON_CNT;
}



