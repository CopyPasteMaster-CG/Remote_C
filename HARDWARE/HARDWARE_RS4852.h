
#ifndef __HARDWARE_RS4852_H__
#define __HARDWARE_RS4852_H__

#include "stdint.h"
#include "stdbool.h"
#include "stddef.h"

typedef void(*HARDWARE_RS4852_RX_Callback)(uint8_t * da, size_t len);

struct _HARDWARE_RS4852_FUN_struct{
    void ( * DeInit ) ( void ) ;
    void ( * Init ) ( uint32_t baud , HARDWARE_RS4852_RX_Callback rx ) ;
    void ( * Tx ) ( void * data , uint32_t len ) ;
} ;
typedef const struct _HARDWARE_RS4852_FUN_struct HARDWARE_RS4852_FUN_typestruct;
extern HARDWARE_RS4852_FUN_typestruct HARDWARE_RS4852_FUN;  // RS4852 相关的函数指针结构体

#endif
