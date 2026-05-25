/******************************************************************************/
#ifndef __BLDC_MTC_PARAM_H
#define __BLDC_MTC_PARAM_H

#include "MC_ControlStageParameter.h"

// Platform param settings
#define	MC_TIM_MOE_ENABLE()							tmr_output_enable(TMR1, TRUE)
#define MC_TIM_DISABLE_UPDATE_IT()			tmr_interrupt_enable(TMR1, TMR_OVF_INT, FALSE)
#define MC_TIM_ENABLE_UPDATE_IT()				tmr_interrupt_enable(TMR1, TMR_OVF_INT, TRUE)
#define MC_TIM_GenerateComEvent()				tmr_event_sw_trigger(TMR1, TMR_HALL_SWTRIG)

// ADC channel settings
#define PHASE_A_BEMF_ADC_CHAN           ACMP_POSSEL_P2
#define PHASE_B_BEMF_ADC_CHAN           ACMP_POSSEL_P0
#define PHASE_C_BEMF_ADC_CHAN           ACMP_POSSEL_P1

#define ADC_CURRENT_CHANNEL             ADC_CH_10_MSK	// Current Feedback channel
#define ADC_USER_SYNC_CHANNEL	        	ADC_CH_10_MSK	// Sync User channel

// ADC_BUS_CHANNEL		
#define ADC_BUS_CHANNEL									ADC_CH_15_MSK	// BUS Voltage channel

// ADC_TEMP_CHANNEL		
#define ADC_TEMP_CHANNEL								ADC_CH_22_MSK	// Heatsink temperature sensor channel

#define ADC_NEUTRAL_POINT_CHANNEL       ADC_CH_9_MSK	// Neutral point channel
#define ADC_USER_ASYNC_CHANNEL          ADC_CH_10_MSK	// User Async

// Low side GPIO Control settings
#define LS_A_PORT                       GPIOB
#define LS_A_PIN                        GPIO_Pin_13
#define LS_B_PORT                       GPIOB
#define LS_B_PIN                        GPIO_Pin_14
#define LS_C_PORT                       GPIOB
#define LS_C_PIN                        GPIO_Pin_15

#define CURRENT_FILTER_NOFILTER	0  // sampling is done at fMASTER.
#define CURRENT_FILTER_F_N2			1  // fSAMPLING=fMASTER, N=2.
#define CURRENT_FILTER_F_N4			2  // fSAMPLING=fMASTER, N=4.
#define CURRENT_FILTER_F_N8			3  // fSAMPLING=fMASTER, N=8.
#define CURRENT_FILTER_F2_N6		4  // fSAMPLING=fMASTER/2, N=6.
#define CURRENT_FILTER_F2_N8		5  // fSAMPLING=fMASTER/2, N=8.
#define CURRENT_FILTER_F4_N6		6  // fSAMPLING=fMASTER/4, N=6.
#define CURRENT_FILTER_F4_N8		7  // fSAMPLING=fMASTER/4, N=8.
#define CURRENT_FILTER_F8_N6		8  // fSAMPLING=fMASTER/8, N=6.
#define CURRENT_FILTER_F8_N8		9  // fSAMPLING=fMASTER/8, N=8.
#define CURRENT_FILTER_F16_N5		10 // fSAMPLING=fMASTER/16, N=5.
#define CURRENT_FILTER_F16_N6		11 // fSAMPLING=fMASTER/16, N=6.
#define CURRENT_FILTER_F16_N8		12 // fSAMPLING=fMASTER/16, N=8.
#define CURRENT_FILTER_F32_N5		13 // fSAMPLING=fMASTER/32, N=5.
#define CURRENT_FILTER_F32_N6		14 // fSAMPLING=fMASTER/32, N=6.
#define CURRENT_FILTER_F32_N8		15 // fSAMPLING=fMASTER/32, N=8.

#define CURRENT_FILTER							CURRENT_FILTER_F8_N8

#define STEP_RAMP_SIZE 64
		
//exp1
#define RAMP_VALUE0		(u16)		600
#define RAMP_VALUE1		(u16)		536
#define RAMP_VALUE2		(u16)		483
#define RAMP_VALUE3		(u16)		440
#define RAMP_VALUE4		(u16)		404
#define RAMP_VALUE5		(u16)		373
#define RAMP_VALUE6		(u16)		347
#define RAMP_VALUE7		(u16)		325
#define RAMP_VALUE8		(u16)		305
#define RAMP_VALUE9		(u16)		287
#define RAMP_VALUE10	(u16)		272
#define RAMP_VALUE11	(u16)		258
#define RAMP_VALUE12	(u16)		245
#define RAMP_VALUE13	(u16)		234
#define RAMP_VALUE14	(u16)		223
#define RAMP_VALUE15	(u16)		214
#define RAMP_VALUE16	(u16)		205
#define RAMP_VALUE17	(u16)		198
#define RAMP_VALUE18	(u16)		190
#define RAMP_VALUE19	(u16)		183
#define RAMP_VALUE20	(u16)		177
#define RAMP_VALUE21	(u16)		171
#define RAMP_VALUE22	(u16)		166
#define RAMP_VALUE23	(u16)		161
#define RAMP_VALUE24	(u16)		156
#define RAMP_VALUE25	(u16)		152
#define RAMP_VALUE26	(u16)		147
#define RAMP_VALUE27	(u16)		144
#define RAMP_VALUE28	(u16)		140
#define RAMP_VALUE29	(u16)		136
#define RAMP_VALUE30	(u16)		133
#define RAMP_VALUE31	(u16)		130
#define RAMP_VALUE32	(u16)		127
#define RAMP_VALUE33	(u16)		124
#define RAMP_VALUE34	(u16)		121
#define RAMP_VALUE35	(u16)		119
#define RAMP_VALUE36	(u16)		116
#define RAMP_VALUE37	(u16)		114
#define RAMP_VALUE38	(u16)		112
#define RAMP_VALUE39	(u16)		110
#define RAMP_VALUE40	(u16)		108
#define RAMP_VALUE41	(u16)		106
#define RAMP_VALUE42	(u16)		104
#define RAMP_VALUE43	(u16)		102
#define RAMP_VALUE44	(u16)		100
#define RAMP_VALUE45	(u16)		98
#define RAMP_VALUE46	(u16)		96
#define RAMP_VALUE47	(u16)		94
#define RAMP_VALUE48	(u16)		92
#define RAMP_VALUE49	(u16)		90
#define RAMP_VALUE50	(u16)		88
#define RAMP_VALUE51	(u16)		86
#define RAMP_VALUE52	(u16)		84
#define RAMP_VALUE53	(u16)		82
#define RAMP_VALUE54	(u16)		80
#define RAMP_VALUE55	(u16)		79
#define RAMP_VALUE56	(u16)		78
#define RAMP_VALUE57	(u16)		77
#define RAMP_VALUE58	(u16)		76
#define RAMP_VALUE59	(u16)		75
#define RAMP_VALUE60	(u16)		74
#define RAMP_VALUE61	(u16)		73
#define RAMP_VALUE62	(u16)		72
#define RAMP_VALUE63	(u16)		71

//exp2
//#define RAMP_VALUE0		(u16)		560
//#define RAMP_VALUE1		(u16)		538
//#define RAMP_VALUE2		(u16)		518
//#define RAMP_VALUE3		(u16)		498
//#define RAMP_VALUE4		(u16)		479
//#define RAMP_VALUE5		(u16)		461
//#define RAMP_VALUE6		(u16)		443
//#define RAMP_VALUE7		(u16)		426
//#define RAMP_VALUE8		(u16)		410
//#define RAMP_VALUE9		(u16)		395
//#define RAMP_VALUE10	(u16)		380
//#define RAMP_VALUE11	(u16)		365
//#define RAMP_VALUE12	(u16)		351
//#define RAMP_VALUE13	(u16)		338
//#define RAMP_VALUE14	(u16)		325
//#define RAMP_VALUE15	(u16)		313
//#define RAMP_VALUE16	(u16)		301
//#define RAMP_VALUE17	(u16)		289
//#define RAMP_VALUE18	(u16)		278
//#define RAMP_VALUE19	(u16)		268
//#define RAMP_VALUE20	(u16)		258
//#define RAMP_VALUE21	(u16)		248
//#define RAMP_VALUE22	(u16)		238
//#define RAMP_VALUE23	(u16)		229
//#define RAMP_VALUE24	(u16)		220
//#define RAMP_VALUE25	(u16)		212
//#define RAMP_VALUE26	(u16)		204
//#define RAMP_VALUE27	(u16)		196
//#define RAMP_VALUE28	(u16)		189
//#define RAMP_VALUE29	(u16)		181
//#define RAMP_VALUE30	(u16)		175
//#define RAMP_VALUE31	(u16)		168
//#define RAMP_VALUE32	(u16)		162
//#define RAMP_VALUE33	(u16)		156
//#define RAMP_VALUE34	(u16)		150
//#define RAMP_VALUE35	(u16)		144
//#define RAMP_VALUE36	(u16)		138
//#define RAMP_VALUE37	(u16)		133
//#define RAMP_VALUE38	(u16)		128
//#define RAMP_VALUE39	(u16)		123
//#define RAMP_VALUE40	(u16)		118
//#define RAMP_VALUE41	(u16)		114
//#define RAMP_VALUE42	(u16)		110
//#define RAMP_VALUE43	(u16)		106
//#define RAMP_VALUE44	(u16)		102
//#define RAMP_VALUE45	(u16)		98
//#define RAMP_VALUE46	(u16)		94
//#define RAMP_VALUE47	(u16)		90
//#define RAMP_VALUE48	(u16)		87
//#define RAMP_VALUE49	(u16)		84
//#define RAMP_VALUE50	(u16)		81
//#define RAMP_VALUE51	(u16)		78
//#define RAMP_VALUE52	(u16)		75
//#define RAMP_VALUE53	(u16)		72
//#define RAMP_VALUE54	(u16)		69
//#define RAMP_VALUE55	(u16)		66
//#define RAMP_VALUE56	(u16)		63
//#define RAMP_VALUE57	(u16)		61
//#define RAMP_VALUE58	(u16)		59
//#define RAMP_VALUE59	(u16)		57
//#define RAMP_VALUE60	(u16)		55
//#define RAMP_VALUE61	(u16)		53
//#define RAMP_VALUE62	(u16)		51
//#define RAMP_VALUE63	(u16)		50

//line
//#define RAMP_VALUE0		(u16)		460
//#define RAMP_VALUE1		(u16)		400
//#define RAMP_VALUE2		(u16)		350
//#define RAMP_VALUE3		(u16)		320
//#define RAMP_VALUE4		(u16)		300
//#define RAMP_VALUE5		(u16)		297
//#define RAMP_VALUE6		(u16)		296
//#define RAMP_VALUE7		(u16)		295
//#define RAMP_VALUE8		(u16)		294
//#define RAMP_VALUE9		(u16)		292
//#define RAMP_VALUE10	(u16)		290
//#define RAMP_VALUE11	(u16)		288
//#define RAMP_VALUE12	(u16)		286
//#define RAMP_VALUE13	(u16)		284
//#define RAMP_VALUE14	(u16)		282
//#define RAMP_VALUE15	(u16)		279
//#define RAMP_VALUE16	(u16)		276
//#define RAMP_VALUE17	(u16)		274
//#define RAMP_VALUE18	(u16)		270
//#define RAMP_VALUE19	(u16)		267
//#define RAMP_VALUE20	(u16)		264
//#define RAMP_VALUE21	(u16)		260
//#define RAMP_VALUE22	(u16)		257
//#define RAMP_VALUE23	(u16)		253
//#define RAMP_VALUE24	(u16)		249
//#define RAMP_VALUE25	(u16)		244
//#define RAMP_VALUE26	(u16)		240
//#define RAMP_VALUE27	(u16)		236
//#define RAMP_VALUE28	(u16)		231
//#define RAMP_VALUE29	(u16)		226
//#define RAMP_VALUE30	(u16)		221
//#define RAMP_VALUE31	(u16)		216
//#define RAMP_VALUE32	(u16)		211
//#define RAMP_VALUE33	(u16)		206
//#define RAMP_VALUE34	(u16)		201
//#define RAMP_VALUE35	(u16)		195
//#define RAMP_VALUE36	(u16)		189
//#define RAMP_VALUE37	(u16)		184
//#define RAMP_VALUE38	(u16)		178
//#define RAMP_VALUE39	(u16)		172
//#define RAMP_VALUE40	(u16)		166
//#define RAMP_VALUE41	(u16)		160
//#define RAMP_VALUE42	(u16)		153
//#define RAMP_VALUE43	(u16)		147
//#define RAMP_VALUE44	(u16)		140
//#define RAMP_VALUE45	(u16)		134
//#define RAMP_VALUE46	(u16)		127
//#define RAMP_VALUE47	(u16)		121
//#define RAMP_VALUE48	(u16)		114
//#define RAMP_VALUE49	(u16)		107
//#define RAMP_VALUE50	(u16)		100
//#define RAMP_VALUE51	(u16)		94
//#define RAMP_VALUE52	(u16)		88
//#define RAMP_VALUE53	(u16)		83
//#define RAMP_VALUE54	(u16)		78
//#define RAMP_VALUE55	(u16)		75
//#define RAMP_VALUE56	(u16)		72
//#define RAMP_VALUE57	(u16)		70
//#define RAMP_VALUE58	(u16)		68
//#define RAMP_VALUE59	(u16)		66
//#define RAMP_VALUE60	(u16)		64
//#define RAMP_VALUE61	(u16)		63
//#define RAMP_VALUE62	(u16)		61
//#define RAMP_VALUE63	(u16)		60

//nomal
//#define RAMP_VALUE0		(u16)		160
//#define RAMP_VALUE1		(u16)		150
//#define RAMP_VALUE2		(u16)		140
//#define RAMP_VALUE3		(u16)		135
//#define RAMP_VALUE4		(u16)		130
//#define RAMP_VALUE5		(u16)		128
//#define RAMP_VALUE6		(u16)		126
//#define RAMP_VALUE7		(u16)		124
//#define RAMP_VALUE8		(u16)		122
//#define RAMP_VALUE9		(u16)		120
//#define RAMP_VALUE10	(u16)		108
//#define RAMP_VALUE11	(u16)		106
//#define RAMP_VALUE12	(u16)		104
//#define RAMP_VALUE13	(u16)		102
//#define RAMP_VALUE14	(u16)		100
//#define RAMP_VALUE15	(u16)		99
//#define RAMP_VALUE16	(u16)		98
//#define RAMP_VALUE17	(u16)		97
//#define RAMP_VALUE18	(u16)		96
//#define RAMP_VALUE19	(u16)		95
//#define RAMP_VALUE20	(u16)		94
//#define RAMP_VALUE21	(u16)		93
//#define RAMP_VALUE22	(u16)		92
//#define RAMP_VALUE23	(u16)		91
//#define RAMP_VALUE24	(u16)		90
//#define RAMP_VALUE25	(u16)		89
//#define RAMP_VALUE26	(u16)		88
//#define RAMP_VALUE27	(u16)		87
//#define RAMP_VALUE28	(u16)		86
//#define RAMP_VALUE29	(u16)		85
//#define RAMP_VALUE30	(u16)		84
//#define RAMP_VALUE31	(u16)		83
//#define RAMP_VALUE32	(u16)		82
//#define RAMP_VALUE33	(u16)		81
//#define RAMP_VALUE34	(u16)		80
//#define RAMP_VALUE35	(u16)		79
//#define RAMP_VALUE36	(u16)		78
//#define RAMP_VALUE37	(u16)		77
//#define RAMP_VALUE38	(u16)		76
//#define RAMP_VALUE39	(u16)		75
//#define RAMP_VALUE40	(u16)		74
//#define RAMP_VALUE41	(u16)		73
//#define RAMP_VALUE42	(u16)		72
//#define RAMP_VALUE43	(u16)		71
//#define RAMP_VALUE44	(u16)		70
//#define RAMP_VALUE45	(u16)		68
//#define RAMP_VALUE46	(u16)		67
//#define RAMP_VALUE47	(u16)		66
//#define RAMP_VALUE48	(u16)		65
//#define RAMP_VALUE49	(u16)		64
//#define RAMP_VALUE50	(u16)		63
//#define RAMP_VALUE51	(u16)		62
//#define RAMP_VALUE52	(u16)		61
//#define RAMP_VALUE53	(u16)		60
//#define RAMP_VALUE54	(u16)		59
//#define RAMP_VALUE55	(u16)		58
//#define RAMP_VALUE56	(u16)		57
//#define RAMP_VALUE57	(u16)		56
//#define RAMP_VALUE58	(u16)		55
//#define RAMP_VALUE59	(u16)		54
//#define RAMP_VALUE60	(u16)		53
//#define RAMP_VALUE61	(u16)		52
//#define RAMP_VALUE62	(u16)		51
//#define RAMP_VALUE63	(u16)		50


#endif /* __BLDC_MTC_PARAM_H */

