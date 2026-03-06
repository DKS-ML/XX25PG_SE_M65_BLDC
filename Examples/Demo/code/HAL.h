#ifndef __HAL_H_
#define __HAL_H_

/* Includes ------------------------------------------------------------------ */
#include "app_define.h"

/* Exported define ----------------------------------------------------------- */	
#define KEY_NUM_USE							8

#define ClickTime								50
#define LongPressTime						1000
#define ClickRelaseWait					400


#define	WS2812_0								0xC0
#define	WS2812_1								0xFC
#define	WS2812_RST							0x00
#define WS2812_Default_NUMS			5

typedef enum
{
	BatType_Lithium_Ternary,
	BatType_Lithium_phosphate,
}BatType_t;

typedef struct
{
	BatType_t BatType;
	uint8_t CellNum;
	uint8_t Kcomp;
	uint16_t Vmv;
	uint16_t Ima;
	
}Bat_Cap_t;

/* Exported enum ------------------------------------------------------------- */
typedef enum
{
	P_CIdle,
	
	/* press */
	P_Click,
	P_Press_C,
	P_LongPress,
	P_LongPress_C,
	
	/* release */
	P_Click_R,
	P_LongPress_R,
	
	/*combination*/
	P_Click_R_1W,
	P_Click_R_2W,
	P_Click_R_3W,
	
	P_Click_R_1_LPress,
	P_Click_R_2_LPress,
	P_Click_R_3_LPress,

}KEYVAL_Typedef;

/* Exported typedef ---------------------------------------------------------- */
/* Exported constants -------------------------------------------------------- */
/* Exported macro ------------------------------------------------------------ */
/* Exported variables -------------------------------------------------------- */
/* Exported functions -------------------------------------------------------- */
uint8_t HAL_KeySingleHandler(uint8_t key_num);
uint8_t HAL_KeyCombinationHandler(uint8_t key_num);

void HAL_WS2812_NUMS_CONFIG(uint8_t num);
void HAL_WS2812_Data_Load(uint8_t addr, uint32_t RGB);
void HAL_WS2812_Update(void);
uint32_t _RGB2COLOR(uint8_t R, uint8_t G, uint8_t B);
uint32_t _Wheel_Color(uint8_t WheelPos, int pos);
uint32_t _Set_Brightness_Color(uint32_t color, uint8_t brightness);

uint8_t HAL_BAT_GetCapacityForVoltage(uint16_t Vmin, uint16_t Vmax, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select);
uint8_t HAL_BAT_GetCapacityForPack(uint8_t BatType, uint8_t CellNum, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select);
uint8_t HAL_BAT_GetCapacityForPack2(Bat_Cap_t BatCap, bool CHG_Select);
/* bufnum:1-5 */
int _HysteresisFunc(int InputVal, int hvl, int hvh, int bufnum);
uint8_t HAL_BAT_GetPackCapacity_Hysteresis(uint8_t BatType, uint8_t CellNum, uint16_t Vmv, uint16_t Ima, uint8_t Kcomp, bool CHG_Select, uint8_t HV_hl);
#endif


