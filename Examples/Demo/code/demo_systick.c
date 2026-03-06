/*******************************************************************************
* Copyright (C) 2019 China Micro Semiconductor Limited Company. All Rights Reserved.
*
* This software is owned and published by:
* CMS LLC, No 2609-10, Taurus Plaza, TaoyuanRoad, NanshanDistrict, Shenzhen, China.
*
* BY DOWNLOADING, INSTALLING OR USING THIS SOFTWARE, YOU AGREE TO BE BOUND
* BY ALL THE TERMS AND CONDITIONS OF THIS AGREEMENT.
*
* This software contains source code for use with CMS
* components. This software is licensed by CMS to be adapted only
* for use in systems utilizing CMS components. CMS shall not be
* responsible for misuse or illegal use of this software for devices not
* supported herein. CMS is providing this software "AS IS" and will
* not be responsible for issues arising from incorrect user implementation
* of the software.
*
* This software may be replicated in part or whole for the licensed use,
* with the restriction that this Disclaimer and Copyright notice must be
* included with each copy of this software, whether used in part or whole,
* at all times.
*/

/****************************************************************************/
/** \file demo_systick.c
**
**	History:
**	
*****************************************************************************/
/****************************************************************************/
/*	include files
*****************************************************************************/
#include "demo_systick.h"
#include "timing_delay.h"
#include "vtimer.h"
/****************************************************************************/
/*	Local pre-processor symbols/macros('#define')
*****************************************************************************/

/****************************************************************************/
/*	Global variable definitions(declared in header file with 'extern')
*****************************************************************************/

/****************************************************************************/
/*	Local type definitions('typedef')
*****************************************************************************/

/****************************************************************************/
/*	Local variable  definitions('static')
*****************************************************************************/


/****************************************************************************/
/*	Local function prototypes('static')
*****************************************************************************/

/****************************************************************************/
/*	Function implementation - global ('extern') and local('static')
*****************************************************************************/
void SBSP_Config(void)
{
		CGC->RSTM = 1;
	
	/*
	P03-KEY_ON 设置为上拉输入模式
	*/
	GPIO_Init(PORT0,PIN3,PULLUP_INPUT);	
	
	/*
	P25-KEY_R1 设置为上拉输入模式
	*/		
	GPIO_Init(PORT2,PIN5,PULLUP_INPUT);	
	
	/*
	P23-KEY_R2 设置为上拉输入模式
	*/		
	GPIO_Init(PORT2,PIN3,PULLUP_INPUT);	
	
	/*
	P26-IN_CHECK 设置为下拉输入模式
	*/		
	GPIO_Init(PORT2,PIN6,PULLDOWN_INPUT);	
	
	/*
	P00-CHG_STATE 设置为上拉输入模式
	*/		
	GPIO_Init(PORT0,PIN0,PULLUP_INPUT);	
	
	/*
	P27-CHG_EN 设置为不带上拉开漏输出模式
	*/		
	GPIO_Init(PORT2,PIN7,OPENDRAIN_OUTPUT);	
	
	/*
	P02-SYS_PWR 设置为推挽输出模式
	*/
	GPIO_Init(PORT0,PIN2,OUTPUT);	
	PORT_ClrBit(PORT0,PIN2);
}

/*****************************************************************************
 ** \brief	Systick_Config
 **			
 ** \param [in] none
 ** \return  none
 ** \note	
*****************************************************************************/
void Systick_Config(void)
{
	/*
	(1)设置Systick 定时时间
	*/
	SysTick_Config(64000);	/*1ms*/	
	/*
	(2)设置Systick 中断
	*/	
	NVIC_SetPriority(SysTick_IRQn,3);
	NVIC_EnableIRQ(SysTick_IRQn);	
}

/****************************************************************************
 ** \brief	SysTick_Handler
 **
 ** \param [in]  none   
 ** \return none
 ** \note
****************************************************************************/
void SysTick_Handler(void)
{
	TimingTick_Increment();
	vtimer_HandlerOfUpdate();
}




























