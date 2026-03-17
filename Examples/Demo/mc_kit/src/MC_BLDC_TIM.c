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

static const u16 hArrPwmVal = ((u16)((MC_FREQ_MHZ * (u32)1000000)/PWM_FREQUENCY));

void Init_TIM1(void)
{
	/*
	(1)设置EPWM运行模式
	*/
	EPWM_ConfigRunMode(	EPWM_COUNT_DOWN					|		/*向下计数（边沿对齐）模式*/
											EPWM_OCU_SYMMETRIC			|		/*对称模式*/
											EPWM_WFG_COMPLEMENTARYK	|		/*互补模式*/
											EPWM_OC_INDEPENDENT);				/*独立输出模式*/
	/*
	(2)设置EPWM时钟周期与死区
	*/
	CGC_PER11PeriphClockCmd(CGC_PER11Periph_EPWM,ENABLE);	/*开启EPWM时钟*/
	
	EPWM_ConfigChannelClk( EPWM0, MC_CLK_DIV);			/*设置EPWM0时钟为APB时钟的1分频*/
	EPWM_ConfigChannelClk( EPWM2, MC_CLK_DIV);			/*设置EPWM2时钟为APB时钟的1分频*/
	EPWM_ConfigChannelClk( EPWM4, MC_CLK_DIV);			/*设置EPWM4时钟为APB时钟的1分频*/

	EPWM_ConfigChannelPeriod(EPWM0,  hArrPwmVal);					/*EPWM0通道的周期 = 3200/Fepwm = 50us*/
	EPWM_ConfigChannelPeriod(EPWM2,  hArrPwmVal);					/*EPWM2通道的周期 = 3200/Fepwm = 50us*/
	EPWM_ConfigChannelPeriod(EPWM4,  hArrPwmVal);					/*EPWM4通道的周期 = 3200/Fepwm = 50us*/

	EPWM_ConfigChannelSymDuty(EPWM0, 0);					/*EPWM0通道的占空比 = 0%*/
	EPWM_ConfigChannelSymDuty(EPWM2, 0);					/*EPWM0通道的占空比 = 0%*/
	EPWM_ConfigChannelSymDuty(EPWM4, 0);					/*EPWM0通道的占空比 = 0%*/

	EPWM_EnableDeadZone(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
											EPWM_CH_2_MSK | EPWM_CH_3_MSK |
											EPWM_CH_4_MSK | EPWM_CH_5_MSK, 
											MC_Attr.hCntDeadDtime); /*开启死区*/

	/*
	(3)设置EPWM反向输出
	*/
	EPWM_DisableReverseOutput( EPWM_CH_0_MSK | EPWM_CH_1_MSK |
							   EPWM_CH_2_MSK | EPWM_CH_3_MSK |
							   EPWM_CH_4_MSK | EPWM_CH_5_MSK );				/*关闭反相输出*/

	/*
	(4)设置EPWM加载方式
	*/
	EPWM_EnableAutoLoadMode(EPWM_CH_0_MSK | EPWM_CH_2_MSK | EPWM_CH_4_MSK );	/*设置为自动加载模式*/
	EPWM_ConfigLoadAndIntMode(EPWM0, EPWM_EACH_PERIOD_ZERO);			
	EPWM_ConfigLoadAndIntMode(EPWM2, EPWM_EACH_PERIOD_ZERO);
	EPWM_ConfigLoadAndIntMode(EPWM4, EPWM_EACH_PERIOD_ZERO);			/*加载点设置为每个周期点和零点*/

	/*
	(5)设置EPWM刹车
	*/
	EPWM_AllBrakeDisable();

	/*
	(6)设置中断
	*/
	//EPWM_EnableZeroInt(EPWM_CH_0_MSK);								/*开启零点中断*/		
	
	NVIC_EnableIRQ(EPWM_IRQn);
	/*
	(6)设置优先级
	*/	
	NVIC_SetPriority(EPWM_IRQn,1);					/*优先级0~3， 0最高、3最低*/
	
	/*
	(7)设置IO口输出
	*/	
	
	GPIO_PinAFOutConfig(P10CFG, IO_OUTCFG_P10_EPWM0);				/*设置P10为EPWM0通道*/
	GPIO_PinAFOutConfig(P11CFG, IO_OUTCFG_P11_EPWM1);				/*设置P11为EPWM1通道*/
	GPIO_PinAFOutConfig(P12CFG, IO_OUTCFG_P12_EPWM2);				/*设置P12为EPWM2通道*/
	GPIO_PinAFOutConfig(P13CFG, IO_OUTCFG_P13_EPWM3);				/*设置P13为EPWM3通道*/
	GPIO_PinAFOutConfig(P14CFG, IO_OUTCFG_P14_EPWM4);				/*设置P14为EPWM4通道*/
	GPIO_PinAFOutConfig(P15CFG, IO_OUTCFG_P15_EPWM5);				/*设置P15为EPWM5通道*/

	GPIO_Init(PORT1,PIN0,OUTPUT);
	GPIO_Init(PORT1,PIN1,OUTPUT);
	GPIO_Init(PORT1,PIN2,OUTPUT);
	GPIO_Init(PORT1,PIN3,OUTPUT);
	GPIO_Init(PORT1,PIN4,OUTPUT);
	GPIO_Init(PORT1,PIN5,OUTPUT);
	
	EPWM_EnableChannelRemap(EPWM0, IPG0);				/*可实现任意的映射输出*/	
	EPWM_EnableChannelRemap(EPWM1, IPG2);
	EPWM_EnableChannelRemap(EPWM2, IPG4);
	EPWM_EnableChannelRemap(EPWM3, IPG1);
	EPWM_EnableChannelRemap(EPWM4, IPG3);
	EPWM_EnableChannelRemap(EPWM5, IPG5);
	
	EPWM_EnableOutput(EPWM_CH_0_MSK | EPWM_CH_1_MSK |
					  EPWM_CH_2_MSK | EPWM_CH_3_MSK |
					  EPWM_CH_4_MSK | EPWM_CH_5_MSK );

	/*
	(8)开启EPWM
	*/		
	EPWM_Start(EPWM_CH_0_MSK | EPWM_CH_2_MSK | EPWM_CH_4_MSK);
	
}


void EPWM_IRQHandler(void)
{
	if(EPWM_GetZeroIntFlag(EPWM0))
	{
		EPWM_ClearZeroIntFlag(EPWM0);
		
		MC_Attr.COMM_t.hTim_Cnt++;//该驱动库的缺点,电机转速过高时,hTim_Cnt表示的过零换相时间分辨率过低。
	
		// Check for match
		if (MC_Attr.COMM_t.hTim_Cnt >= MC_Attr.COMM_t.hTim_Th)
		{
			ComHandler();
		}
	}	
}
