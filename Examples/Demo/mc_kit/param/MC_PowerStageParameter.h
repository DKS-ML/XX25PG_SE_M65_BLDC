/******************************************************************************/
#ifndef __POWER_STAGE_PARAM_H
#define __POWER_STAGE_PARAM_H

#define RS_M    2  // mOhm 
#define AOP     15 

#define LOWSIDE_PWM_OUTPUT_ENABLE								1

#define BUS_ADC_CONV_RATIO                      0.1666 /* DC bus voltage partitioning ratio*/
#define EXPECTED_MCU_VOLTAGE                    4.2
#define BUSV_CONVERSION                         (EXPECTED_MCU_VOLTAGE/BUS_ADC_CONV_RATIO)

#define MAX_BUS_VOLTAGE                         9.3 //Volts
#define PWR_BUS_VOLTAGE                         7.4 //Volts
#define MIN_BUS_VOLTAGE                         6.0 //Volts

#define BUS_CURRENT_MAX                      		50000 //Cur mA
#define BUS_CURRENT_CONTINUE                    36000 //Cur mA

#define NTC_THRESHOLD_C                         100 // Celsius
#define NTC_HYSTERIS_C                          20 // Celsius

#define TEMPERATURE_ALPHA                         5
#define TEMPERATURE_BETA                          59
#define TEMPERATURE_T0                            25
#define NTC_THRESHOLD                           (u16) ((TEMPERATURE_ALPHA * (NTC_THRESHOLD_C - TEMPERATURE_T0)) + TEMPERATURE_BETA)
#define NTC_HYSTERIS                            (u16) ((TEMPERATURE_ALPHA * (NTC_THRESHOLD_C - NTC_HYSTERIS_C - TEMPERATURE_T0)) + TEMPERATURE_BETA)

// Check configuartion
#if (defined(DAC_FUNCTIONALITY) && defined(DISSIPATIVE_BRAKE))
  #error "Is not possible to set DAC_FUNCTIONALITY togeter with DISSIPATIVE_BRAKE"
#endif

#endif /* __POWER_STAGE_PARAM_H */

