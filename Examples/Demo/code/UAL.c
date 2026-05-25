#include "HAL.h"
#include "UAL.h"
#include "timing_delay.h"

union SysPara
{
	uint8_t SysParameter[3];
	struct
	{
		uint8_t Flash_Mage;
		uint8_t pwm_level;
		uint8_t sys_Lock;
	};
}SPara;

int8_t MT_PWM_TABLE[4] = {20,30,40,60};

uint8_t _KEY_READ(uint8_t key_num)
{
		switch(key_num)
		{
			default:
			case 0:
				return KEY_ON_Read();
			case 1:
				return KEY_R1_Read();
			case 2:
				return KEY_R2_Read();
		}
}

void _Data_Transmit(uint32_t Data)
{
	SSP_SendData(Data);
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	
	__NOP();
	__NOP();
	__NOP();
	__NOP();
	__NOP();
}

void FMC_IRQHandler(void)
{
	//user code 	
}
void SaveSysPara(void)
{
	EraseSector(0x500200);
	ProgramPage(0x500200, sizeof(SPara), SPara.SysParameter);
}

void ReadSysPara(void)
{
	flashRead((uint8_t *)0x500200,sizeof(SPara), SPara.SysParameter);
	
	if(SPara.Flash_Mage != 0x2B)
	{
		SPara.Flash_Mage = 0x2B;
		SPara.pwm_level = 0;
		SPara.sys_Lock = 0;
		ProgramPage(0x500200, sizeof(SPara), SPara.SysParameter);
	}
}

double ADCTempSensor_Judge(int16_t AdcVal)
{
	double RtValue=0;
	RtValue = (double)AdcVal * 4.2 / 4096;
	RtValue = RtValue * 4096/3;
	return(RtValue);
}

int16_t adc_get_temperature(float dat)
{
	int16_t temp;   /* temperature value */

	temp = (int16_t)(TSN->TSN25 - dat) * 100 / (TSN->TSN25 - TSN->TSN85) + 25; /* 12bit dat */

	return (temp);
}

void UAL_StateExec(void)
{
	static uint32_t Timer,Timer_temp,Timer_chg,Timer_cap,Timer_Over,Timer_lock,Timer_wheel;
	static uint32_t Timer_cap_Interval;
	static uint8_t sys_flg,lock_bled_en;
	static uint8_t pwm_val,brightness,WheelPos,batcap_t,delay;
	
	uint8_t key_on;
	uint8_t temp;
	
	if(Timer_IsOut(Timer, 3))
	{
			Timer_Reset(&Timer);
		
			key_on = HAL_KeyCombinationHandler(0);

			switch(key_on)
			{
				case P_Click:
				case P_Press_C:
//					pwm_val = MT_PWM_TABLE[0];
					pwm_val = 100;
					break;
				
				case P_Click_R:
				case P_LongPress_R:
				case P_Click_R_1W:
					pwm_val = 0;
					break;
				case P_Click_R_2W:
					//pwm_val = MT_PWM_TABLE[0];
					break;
			}
			
			#if 0
			switch(key_r2)
			{
				case P_Click:
				case P_Press_C:
					pwm_val = 100;
					Timer_Reset(&Timer_temp);
					break;
				
				case P_Click_R:
				case P_LongPress_R:
					pwm_val = 0;
					break;
				
				default:
					if(Timer_IsOut(Timer_temp, 30000))
					{
						if(pwm_val > MT_PWM_TABLE[3])
						{
							pwm_val = MT_PWM_TABLE[SPara.pwm_level];
						}
					}
					break;
			}
			#endif
			
			if( MC_GetHeatsinkTemperature() >= 75)
			{
			
			}
			
			User_setpwm(pwm_val);
	}
	
}

