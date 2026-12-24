
#ifndef __APP_CAN2_H__
#define __APP_CAN2_H__

#include "APP.h"

struct _APP_CAN2_DATA_struct {
    
    struct{
        uint8_t da[8];
    }   _0x18F0081
    ,   _0x18F0082
    ,   _0x18F0083
    ,   _0x18F0084
    ;
    
} ;
typedef struct _APP_CAN2_DATA_struct APP_CAN2_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_CAN2 ;
#endif
