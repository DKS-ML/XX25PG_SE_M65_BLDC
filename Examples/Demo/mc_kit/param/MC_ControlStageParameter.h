/******************************************************************************/
#ifndef __MC_CONTROLSTAGE_PARAM_H
#define __MC_CONTROLSTAGE_PARAM_H

/* =========== Configuartion ============= */
#define DISSIPATIVE_BRAKE						0
// BRK settings
#define BKIN												0

#define MC_FREQ_MHZ									64
#define MC_CLK_DIV									EPWM_CLK_DIV_1
#define MC_PWM_CCVAL								((MC_FREQ_MHZ*1000000)/PWM_FREQUENCY -1)

// Check configuartion
#if (defined(DAC_FUNCTIONALITY) && defined(DISSIPATIVE_BRAKE))
  #error "Is not possible to set DAC_FUNCTIONALITY togeter with DISSIPATIVE_BRAKE"
#endif

#endif /*__MC_CONTROLSTAGE_PARAM_H*/


