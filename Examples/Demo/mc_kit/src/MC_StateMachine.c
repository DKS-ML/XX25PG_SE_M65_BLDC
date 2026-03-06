/* Include ******************************************************************/
#include "MC_RunStateMachine.h"
#include "MC_drive_type_bldc.h"
#include "MC_motor_type_bldc.h"
#include "vtimer.h"
#include "MC_timers_type_bldc.h"
#include "MC_ControlStageParameter.h"
#include "MC_Faults.h"
#include "MC_PlatformParameter_bldc.h"

/* private typedef **********************************************************/
typedef enum {SM_RESET,SM_IDLE,SM_STARTINIT,SM_START,SM_RUN,SM_STOP,SM_WAIT,SM_FAULT,SM_FAULT_OVER} State_t;
typedef enum {STATE_REMAIN,NEXT_STATE,OPTIONAL_JUMP,ERROR_CONDITION} SM_RetVal_t;
typedef enum {SM_NO_FAULT, SM_RESET_FAULT, SM_IDLE_FAULT, SM_STARTINIT_FAULT, SM_START_FAULT, SM_RUN_FAULT, SM_STOP_FAULT, SM_WAIT_FAULT, SM_FAULTOVER_FAULT } SM_FaultingState_t;

/* private prototypes *******************************************************/
SM_RetVal_t sm_reset(void);
SM_RetVal_t sm_idle(void);
SM_RetVal_t sm_startinit(void);
SM_RetVal_t sm_start(void);
SM_RetVal_t sm_run(void);
SM_RetVal_t sm_stop(void);
SM_RetVal_t sm_wait(void);
SM_RetVal_t sm_fault(void);
SM_RetVal_t sm_faultover(void);

static State_t bState = SM_RESET;
static SM_FaultingState_t FaultingState = SM_NO_FAULT;
static s8 Cur_Dir = 1;

u8 MT_StateIsIdle()
{
	return (bState == SM_IDLE);
}

void StateMachineExec(void)
{
  SM_RetVal_t   bRetVal;
  
  switch (bState)
  {
    case SM_RESET:
    
    bRetVal = sm_reset();
    
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_IDLE;
    else
      bState = SM_FAULT;
    break;
    
    case SM_IDLE:
    bRetVal = sm_idle();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_STARTINIT;
    else
      bState = SM_FAULT;
    break;
    
    case SM_STARTINIT:
    bRetVal = sm_startinit();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_START;
    else if (bRetVal == OPTIONAL_JUMP)
      bState = SM_STOP;
    else
      bState = SM_FAULT;
    break;
    
    case SM_START:
    bRetVal = sm_start();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_RUN;
    else if (bRetVal == OPTIONAL_JUMP)
      bState = SM_STOP;
    else
      bState = SM_FAULT;
    break;
    
    case SM_RUN:
    bRetVal = sm_run();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_STOP;
    else
      bState = SM_FAULT;
    break;
    
    case SM_STOP:
    bRetVal = sm_stop();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_WAIT;
    else
      bState = SM_FAULT;
    break;
    
    case SM_WAIT:
    bRetVal = sm_wait();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_IDLE;
    else
      bState = SM_FAULT;
    break;
    
    case SM_FAULT:
    bRetVal = sm_fault();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_FAULT_OVER;
    else
      bState = SM_FAULT;
    break;
    
    case SM_FAULT_OVER:
    bRetVal = sm_faultover();
    if (bRetVal == STATE_REMAIN)
    {}
    else if (bRetVal == NEXT_STATE)
      bState = SM_IDLE;
    else
      bState = SM_FAULT;
    break;
  }
  
}

SM_RetVal_t sm_reset(void)
{
  // vtimer init must be called before vdev_init to avoid unexpected beaviours
  vtimer_init();
  
  FaultingState = SM_NO_FAULT;
  
  dev_driveInit();
  
  return NEXT_STATE;
}

SM_RetVal_t sm_idle(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  s16 TargetSpeed;
  MC_FuncRetVal_t hwRetVal;
  
  // Action to be performed
  dev_driveIdle();
  hwRetVal = devChkHWErr();

  TargetSpeed = MC_GetTargetrotorspeed();
  
  if(TargetSpeed < 0)Cur_Dir = -1;
  else Cur_Dir = 1;
    
  // State changes
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  } else if( TargetSpeed != 0)
  {
    sm_retVal = NEXT_STATE;
    
    // Exit actions
  }

  return sm_retVal;
}

SM_RetVal_t sm_startinit(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  s16 TargetSpeed;
  MC_FuncRetVal_t retVal, hwRetVal;
  
  /******** Action to be performed *****************/
  retVal = dev_driveStartUpInit(); 
  hwRetVal = devChkHWErr();
  
  TargetSpeed = MC_GetTargetrotorspeed();
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ERROR) 
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
    FaultingState = SM_STARTINIT_FAULT;
    //Communication to the user interface of actual state errors
    //UserInterface_Fault(MOTOR_IS_RUNNING);    
  }
  else if ((TargetSpeed == 0)||(((TargetSpeed < 0)&&(Cur_Dir == 1))||((TargetSpeed >= 0)&&(Cur_Dir == -1))))
  {
    sm_retVal = OPTIONAL_JUMP; 
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ENDED)
  {
    sm_retVal = NEXT_STATE;
    
    // Exit actions
  }

  return sm_retVal;
}


SM_RetVal_t sm_start(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  s16 TargetSpeed;
  MC_FuncRetVal_t retVal, hwRetVal;
  
  /******** Action to be performed *****************/
  retVal = dev_driveStartUp();//
  hwRetVal = devChkHWErr();//

  TargetSpeed = MC_GetTargetrotorspeed();
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  }
  else if ((TargetSpeed == 0)||(((TargetSpeed < 0)&&(Cur_Dir == 1))||((TargetSpeed >= 0)&&(Cur_Dir == -1))))
  {
    sm_retVal = OPTIONAL_JUMP; 
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ENDED)
  {
    sm_retVal = NEXT_STATE;
    
    // Exit actions
  }
  
  if (retVal == FUNCTION_ERROR) 
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
    FaultingState = SM_START_FAULT;

    //Communication to the user interface of actual state errors
    //UserInterface_Fault(STARTUP_FAILED);
  }
  
  return sm_retVal;
}

SM_RetVal_t sm_run(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  s16 TargetSpeed;
  MC_FuncRetVal_t retVal,hwRetVal;
  
  /******** Action to be performed *****************/  
  retVal = dev_driveRun(); // Execute the motor control run
  hwRetVal = devChkHWErr();
  
  TargetSpeed = MC_GetTargetrotorspeed();
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  }	
  else if ((TargetSpeed == 0) || (((TargetSpeed < 0)&&(Cur_Dir == 1))||((TargetSpeed >= 0)&&(Cur_Dir == -1))))
  {
		Acce_Attr.SpeedInversely = -1;
		
		if(TargetSpeed == 0)
		{
			Acce_Attr.SpeedInversely = 0;
			sm_retVal = NEXT_STATE; 
		}
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    //Exit actions
    FaultingState = SM_RUN_FAULT;	
    
    //Communication to the user interface of actual state errors
    //UserInterface_Fault(ERROR_ON_SPEED_FEEDBACK);
  }
  else if (retVal == FUNCTION_ENDED)
  {
    sm_retVal = OPTIONAL_JUMP;
    
    //Exit actions
  }
  
  return sm_retVal;
}

SM_RetVal_t sm_stop(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  MC_FuncRetVal_t retVal, hwRetVal;
  
  retVal = dev_driveStop();
  hwRetVal = devChkHWErr();
  
  // State changes
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  }	
  else if (retVal == FUNCTION_ENDED)
  {
    sm_retVal = NEXT_STATE;
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
    FaultingState = SM_STOP_FAULT;		
  }
  
  return sm_retVal;
}

SM_RetVal_t sm_wait(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  MC_FuncRetVal_t retVal, hwRetVal;
  
  /******** Action to be performed *****************/
  retVal = dev_driveWait();
  hwRetVal = devChkHWErr();
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ERROR)
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
  }		
  else if (retVal == FUNCTION_ENDED)
  {
    sm_retVal = NEXT_STATE;
    
    // Exit actions
  }
  else if (retVal == FUNCTION_ERROR) 
  {
    sm_retVal = ERROR_CONDITION;
    
    // Exit actions
    FaultingState = SM_WAIT_FAULT;	
  }
  
  return sm_retVal;
}

SM_RetVal_t sm_fault(void)
{
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  MC_FuncRetVal_t hwRetVal;
  static u8 st_fault = 0;
  
  /******** Action to be performed *****************/
  dev_driveFault();
  
  if (st_fault == 0)
  {
    dev_driveStop();
    st_fault = 1;
		
		vtimer_ConfigTimer(VTIM_ERR,3000,0);
  }
  hwRetVal = devChkHWErrEnd();
  
  if (FaultingState != SM_NO_FAULT)
  {
    //Corrective drive actions accordingly the origin state
  }
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ENDED)
  {		
    sm_retVal = NEXT_STATE;
    // Exit actions
   
    st_fault = 0;
  }	
  
  return sm_retVal;
}


SM_RetVal_t sm_faultover(void)
{   
  SM_RetVal_t sm_retVal = STATE_REMAIN;
  MC_FuncRetVal_t hwRetVal;
  
  hwRetVal = devChkHWErrEnd();
  
  /******** State change ****************************/
  if (hwRetVal == FUNCTION_ERROR)
  {		
    sm_retVal = ERROR_CONDITION;
    // Exit actions
    FaultingState = SM_FAULTOVER_FAULT;	
  }
  else if (vtimer_IsElapsed(VTIM_ERR))
  {
    sm_retVal = NEXT_STATE; 
    // Exit actions
    devChkHWErrClr();
  }
  return sm_retVal;
}

