#ifndef __APP_DEFINE_H
#define __APP_DEFINE_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "common.h"
#include "stdbool.h"

#define CFG_TICK_PER_SECOND  1000

#define FUNC_PTR(name) int(*name)(void)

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

#ifdef __cplusplus
}
#endif

#endif /* __APP_DEFINE_H */
