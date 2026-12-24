
#ifndef __HARDWARE_OEXT2_H__
#define __HARDWARE_OEXT2_H__

#include "stdint.h"
#include "stdbool.h"
#include "stddef.h"

typedef void(*HARDWARE_OEXT2_RX_Callback)(uint8_t * da, size_t len);

struct _HARDWARE_OEXT2_FUN_struct{
    void ( * DeInit ) ( void ) ;
    void ( * Init ) ( uint32_t baud , HARDWARE_OEXT2_RX_Callback rx ) ;
    void ( * Tx ) ( void * data , uint32_t len ) ;
} ;
typedef const struct _HARDWARE_OEXT2_FUN_struct HARDWARE_OEXT2_FUN_typestruct;
extern HARDWARE_OEXT2_FUN_typestruct HARDWARE_OEXT2_FUN;  // OEXT2 相关的函数指针结构体

#endif
