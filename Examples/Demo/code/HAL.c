#include "HAL.h"
#include "timing_delay.h"

/* ====== KEY START ======== */
__weak uint8_t _KEY_READ(uint8_t key_num){
	return 0;
}

uint8_t HAL_KeyFilter(uint8_t key_num)
{
	static uint8_t KPF[KEY_NUM_USE];
	
	KPF[key_num] <<= 1;
	KPF[key_num] |= _KEY_READ(key_num)?0:1;
	
	if((KPF[key_num]&0x0f) == 0x0f)return 1;
	
	return 0;
}

uint8_t HAL_KeySingleHandler(uint8_t key_num)
{
	uint8_t kbit,kval,temp;
	uint32_t time_Detatemp;
	static uint8_t kpval[KEY_NUM_USE],kpLval[KEY_NUM_USE];
	static uint32_t KTimer_Valid[KEY_NUM_USE];
	
	if(key_num >= KEY_NUM_USE) return P_CIdle;
	
	kbit = HAL_KeyFilter(key_num);
	
	switch(kbit)
	{
		case 0x01:
			kpval[key_num] = P_Click;
		
			time_Detatemp = Timer_GetDetaVal(KTimer_Valid[key_num]);
			temp = (time_Detatemp < ClickTime)?P_Click:((time_Detatemp >= LongPressTime)?((time_Detatemp <= LongPressTime+ClickTime)?P_LongPress:P_LongPress_C):P_Press_C);
			kval = (temp != kpLval[key_num])?temp:(((temp == P_Click)||(temp == P_LongPress))?P_CIdle:temp);
			kpLval[key_num]= temp;
			break;
		
		default:
		case 0:
			switch(kpval[key_num])
			{
				case P_Click:
					kval = (Timer_GetDetaVal(KTimer_Valid[key_num]) < LongPressTime)?P_Click_R:P_LongPress_R;
					break;
					
				default:
					kval = P_CIdle;
					break;
			}
			
			Timer_Reset(&KTimer_Valid[key_num]);
			
			kpval[key_num] = P_CIdle;
			kpLval[key_num]= P_CIdle;
			break;
	}
		
	return kval;
}

uint8_t HAL_KeyCombinationHandler(uint8_t key_num)
{
	uint8_t kval;
	static uint8_t k_op_cnt[KEY_NUM_USE];
	static uint32_t KTimer_Debounce[KEY_NUM_USE];
	
	if(key_num >= KEY_NUM_USE) return P_CIdle;
	
	kval = HAL_KeySingleHandler(key_num);
	
	switch(kval){
		case P_Click:
		case P_Press_C:
			Timer_Reset(&KTimer_Debounce[key_num]);
			break;
		
		case P_Click_R:
			k_op_cnt[key_num]++;
			Timer_Reset(&KTimer_Debounce[key_num]);
			break;
		
		case P_LongPress:{
				switch(k_op_cnt[key_num]){
					case 1:kval = P_Click_R_1_LPress;break;
					case 2:kval = P_Click_R_2_LPress;break;
					case 3:kval = P_Click_R_3_LPress;break;
					default:
						break;
				}
				k_op_cnt[key_num] = 0;
			}
			break;
	}
	
	if(Timer_IsOut(KTimer_Debounce[key_num], ClickRelaseWait)) {
		switch(k_op_cnt[key_num]){
			case 1: kval = P_Click_R_1W;break;
			case 2: kval = P_Click_R_2W;break;
			case 3: kval = P_Click_R_3W;break;
			default:
				break;
		}
		k_op_cnt[key_num] = 0;
	}
		
	return kval;
}

/* ====== KEY END ======== */

/* ====== WS2812 START ======== */
static volatile uint8_t WS2812_NUMS = WS2812_Default_NUMS;
static volatile uint8_t WS2812_BUFFER[40][24];

__weak void _Data_Transmit(uint32_t Data){
}

void HAL_WS2812_NUMS_CONFIG(uint8_t num)
{
	WS2812_NUMS = num;
}

/**
create 24 byte sent by SPI using RGB values.
*/
void HAL_WS2812_Data_Load(uint8_t addr, uint32_t RGB)
{
		uint8_t R,G,B;
		uint8_t temp[24];
	
		if(addr >= WS2812_NUMS)return;
	
		R=(RGB >> 16) & 0xff;
		G=(RGB >> 8 ) & 0xff;
		B=(RGB			) & 0xff;

    for (uint8_t i=0;i<8;i++){
        temp[7-i] =  (G & 0x01) ? WS2812_1 : WS2812_0; 
        G = G >> 1;
    }
    for (uint8_t i=0;i<8;i++){
        temp[15-i] =  (R & 0x01) ? WS2812_1 : WS2812_0; 
        R = R >> 1;
    }
    for (uint8_t i=0;i<8;i++){
        temp[23-i] =  (B & 0x01) ? WS2812_1 : WS2812_0; 
        B = B >> 1;
    }
		
		for (uint8_t i=0;i<24;i++){
			WS2812_BUFFER[addr][i] = temp[i];
		}
}

void HAL_WS2812_Update(void)
{
	for (uint8_t i=0;i<WS2812_NUMS;i++){
		for (uint8_t j=0;j<24;j++){
			_Data_Transmit(WS2812_BUFFER[i][j]);
		}
	}
}

uint32_t _RGB2COLOR(uint8_t R, uint8_t G, uint8_t B)
{
	uint32_t RGB;
	RGB = ((uint32_t)R<<16)|((uint32_t)G<<8)|(uint32_t)B;
	return RGB;
}

uint32_t _Wheel_Color(uint8_t WheelPos, int pos)
{
  if(WheelPos < 85){
   return _RGB2COLOR((WheelPos * 3)-pos, 0, (255 - WheelPos * 3)-pos);
  } else if(WheelPos < 170){
   WheelPos -= 85;
   return _RGB2COLOR((255 - WheelPos * 3)-pos, (WheelPos * 3)-pos, 0);
  } else{
   WheelPos -= 170;
	 return _RGB2COLOR(0, (255 - WheelPos * 3)-pos, (WheelPos * 3)-pos);
  }
}

uint32_t _Set_Brightness_Color(uint32_t color, uint8_t brightness)
{
	uint32_t R,G,B,RGB;
	
	R = (((color>>16)&0XFF)*brightness>>8)&0XFF;
	G = (((color>>8 )&0XFF)*brightness>>8)&0XFF;
	B = (((color    )&0XFF)*brightness>>8)&0XFF;
	
	RGB = (R<<16)|(G<<8)|B;
	
	return RGB;
}
/* ====== WS2812 END ======== */

/* ====== BAT Capacity START ======== */
uint8_t HAL_BAT_GetCapacityForVoltage(uint16_t Vmin, uint16_t Vmax, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select)
{
	uint32_t temp,Vbase;
	
	temp = (uint32_t)Kcomp*Ima/1000;
	
	if(CHG_Select)
	{
		/* DisCharge */
		if(Vmin < temp) return 0;
		
		Vbase = Vmin - temp;
	
	} else
	{
		/* Charge */
		Vbase = Vmin + temp;
	}
	
	temp = (Vmv < Vbase)?Vbase:Vmv;
	temp = (temp-Vbase)*100/(Vmax-Vmin); //temp = (temp-Vbase)/((Vmax-Vmin)/100);
	if(temp > 100)temp = 100;
	
	return temp;
}

uint8_t HAL_BAT_GetCapacityForPack(uint8_t BatType, uint8_t CellNum, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select)
{
	uint16_t Vmin,Vmax;
	uint16_t ret;
	
	switch(BatType)
	{
		default:
		case BatType_Lithium_Ternary:
			Vmin = 3000*CellNum;
			Vmax = 4200*CellNum;
			break;
		
		case BatType_Lithium_phosphate:
			Vmin = 2800*CellNum;
			Vmax = 3600*CellNum;
			break;
	}
	
	ret = HAL_BAT_GetCapacityForVoltage( Vmin, Vmax, Vmv, Ima, Kcomp, CHG_Select);
	
	return ret;
}

uint8_t HAL_BAT_GetCapacityForPack2(Bat_Cap_t BatCap, bool CHG_Select)
{
	uint16_t Vmin,Vmax;
	uint16_t ret;
	
	switch(BatCap.BatType)
	{
		default:
		case BatType_Lithium_Ternary:
			Vmin = 3000*BatCap.CellNum;
			Vmax = 4200*BatCap.CellNum;
			break;
		
		case BatType_Lithium_phosphate:
			Vmin = 2800*BatCap.CellNum;
			Vmax = 3600*BatCap.CellNum;
			break;
	}
	
	ret = HAL_BAT_GetCapacityForVoltage( Vmin, Vmax, BatCap.Vmv, BatCap.Ima, BatCap.Kcomp, CHG_Select);
	
	return ret;
}

/* bufnum:1-5 */
int _HysteresisFunc(int InputVal, int hvl, int hvh, int bufnum)
{
	static int buf[6];
	
	if(bufnum>5)return 0;
	
	if(InputVal > buf[bufnum] + hvh)
	{
		buf[bufnum] = InputVal;
	}
	if(InputVal < buf[bufnum] - hvl)
	{
		buf[bufnum] = InputVal;
	}
	
	return buf[bufnum];
}

uint8_t HAL_BAT_GetPackCapacity_Hysteresis(uint8_t BatType, uint8_t CellNum, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select, uint8_t HV_hl)
{
	uint8_t ret;
	
	ret = HAL_BAT_GetCapacityForPack( BatType, CellNum, Vmv, Ima, Kcomp, CHG_Select);
	ret = _HysteresisFunc(ret, HV_hl&0x0F, (HV_hl>>4)&0x0F, 0);
	
	return ret;
}
/* ====== BAT Capacity END ======== */
