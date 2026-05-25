/******************************************************************************/
#ifndef __BLDC_DRIVE_PARAM_H
#define __BLDC_DRIVE_PARAM_H

#include "MC_bldc_tyep_config.h"

// Constant parameters


// BLDC configuration default values
#define SPEED_CONTROL_MODE          CLOSED_LOOP
#define CURRENT_CONTROL_MODE				VOLTAGE_MODE

// Drive param
#define PWM_FREQUENCY								30000 // (unit Hz) min2600
#define DEMAG_TIME									26   // (unit % of the step time,eg: DEMAG_TIME/128*100%)
#define CURRENT_LIMITATION					2000 // (unit mA)
#define MINIMUM_OFF_TIME						800 // 9500(unit ns)
#define DUTY_CYCLE_TH_TON						50   // Threshold for apply sampling during Ton
#define DEAD_TIME										500 // (unit ns)

//Speed PID Parameters
#define SPEED_PID_TYPE							PI  // (unit none)
#define SPEED_KP_DIVISOR						128 // (unit none)
#define SPEED_KI_DIVISOR						512 // (unit none)
#define SPEED_KD_DIVISOR						16  // (unit none)
#define SPEED_OUT_MAX								MC_PWM_CCVAL
#define SPEED_OUT_MIN								0   
#define SPEED_INTERM_MAX						((s32)SPEED_OUT_MAX * SPEED_KI_DIVISOR) //
#define SPEED_INTERM_MIN						0 //

#define SPEED_PID_SAMPLING_TIME     1 // (unit ms)

// Startup params
#define ALIGN_DUTY_CYCLE						15  // for sensorless mode
#define ALIGN_DURATION							400	// 300ms
#define ALIGN_SLOPE									4 	// 4ms

#define RAMP_DUTY_CYCLE_START				15  // for sensorless mode

#define FORCED_STATUP_STEPS					5   // Number of forced step without Z sampling
#define STARTUP_CURRENT_LIMITATION	1800// (unit mA)
#define MIN_SPEED_01HZ							100 // 100 unit 0.1 Hz

// Sampling Method
#define BEMF_SAMPLING_MODE_CONFIG_MIXED					0
#define BEMF_SAMPLING_MODE_CONFIG_TON						1
#define BEMF_SAMPLING_MODE_CONFIG_TOFF					2
#define BEMF_SAMPLING_MODE_CONFIG_METHOD				BEMF_SAMPLING_MODE_CONFIG_MIXED

#define SAMPLING_POINT_DURING_TOFF					2500 // (unit ns) before Ton 1500

#if (CURRENT_CONTROL_MODE == VOLTAGE_MODE)
#define SAMPLING_POINT_DURING_TON	        	9000 // (unit ns) after Ton 9000
#endif

// BEMF voltage treshold
#define BEMF_LEVEL_RISING_THRESHOLD_V		        	0.002    // (unit V)
#define BEMF_LEVEL_FALLING_THRESHOLD_V	        	0.005    // (unit V)
#define BEMF_SAMPLE_COUNT                   2 // Z Filter for sensorless mode

#define ADC_SAMPLE_TIMEOUT                  1 // Update of ADC sampled variables 10ms


//#define ACTIVE_BRAKE                      	// Uncomment if used
#define BRAKE_DURATION                      350 // (unit ms)
#define BRAKE_DUTY                          1 // (unit %)

#define RISE_FALL_DELAY_LINK // Comment to unlink rise and falling delays

//Fmin
#define Freq_Min         ((u16)3000)// Setting of min frequency in closed loop mode
#define Rising_Fmin      64  // Frequency min coefficient settings 128
#define Falling_Fmin     64

//F_1
#define F_1              ((u16)3500)        
#define Rising_F_1       20   // Intermediate frequency 1 coefficient settings
#define Falling_F_1      20

//F_2
#define F_2              ((u16)4000)       
#define Rising_F_2       20     // Intermediate frequency 2 coefficient settings
#define Falling_F_2      20

//Fmax  
#define Freq_Max         ((u16)4500)       
#define Rising_Fmax      10  // Frequency max coefficient settings
#define Falling_Fmax     10

////////////////////////////////////////////////////////////////////////////////

// Real time parameters default values
#define TARGET_ROTOR_SPEED	0 // (unit rpm)
#define DUTY_CYCLE					RAMP_DUTY_CYCLE_START  // (unit )
#define CURRENT_REFERENCE		300 // (unit mA)

#ifdef SENSORLESS
#define FALLING_DELAY			64 // (unit 0-255) for sensorless mode
#define RISING_DELAY			64 // (unit 0-255) for sensorless mode
#endif

//Real time speed PID Parameters
#if (CURRENT_CONTROL_MODE == VOLTAGE_MODE)
#define SPEED_KP			    50 // (unit none) // Voltage Mode
#define SPEED_KI			    15 // (unit none) // Voltage Mode	
#endif
#define SPEED_KD					0 // (unit none)

// Options default values
#define TOGGLE_MODE				0 // Set the toggle mode (0 Off 1 On)
#define FAST_DEMAG				0 // Set the fast demag mode (0 Off 1 On)
#define AUTO_DELAY				1 // Set Delay cofficient according a curve (0 Off, 1 On)

// Configuartion control
#if defined (SENSORLESS)
	#if (CURRENT_CONTROL_MODE == CURRENT_MODE) && (BEMF_SAMPLING_MODE_CONFIG_METHOD == BEMF_SAMPLING_MODE_CONFIG_MIXED)
		#error "Invalid configuartion: BEMF mixed sampling is not possible in current mode"
	#endif
#endif

#endif /* __BLDC_DRIVE_PARAM_H */

