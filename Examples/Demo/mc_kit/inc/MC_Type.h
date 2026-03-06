/******************************************************************************/
#ifndef __MC_TYPE_H
#define __MC_TYPE_H

#include "app_define.h"

#ifndef NULL
#define NULL			 ((void*) 0)
#endif

#define U8_MAX     (255)
#define S8_MAX     (127)
#define S8_MIN     (-128)
#define U16_MAX    (65535u)
#define S16_MAX    (32767)
#define S16_MIN    (-32768)
#define U32_MAX    (4294967295uL)
#define S32_MAX    (2147483647)
#define S32_MIN    (-2147483648uL)

typedef uint8_t			 u8;
typedef int8_t			 s8;
typedef uint16_t		 u16;
typedef int16_t			 s16;
typedef uint32_t		 u32;
typedef int32_t			 s32;

typedef uint8_t*     pu8;
typedef int8_t*      ps8;
typedef uint16_t*    pu16;
typedef int16_t*     ps16;
typedef uint32_t*    pu32;
typedef int32_t*     ps32;

typedef uint8_t			errorcode;


typedef enum
{
  OPEN_LOOP, CLOSED_LOOP
	
} speed_control_mode_t;

typedef enum {FUNCTION_RUNNING, FUNCTION_ENDED, FUNCTION_ERROR} MC_FuncRetVal_t;

#endif /* __MC_TYPE_H */

