
#ifndef __APP_CAN1_H__
#define __APP_CAN1_H__

#include "APP.h"






struct _APP_CAN1_DATA_struct {
    uint8_t long_connect;
    uint32_t last_tick;
    uint8_t _0x18FFC029 [ 8 ] ;
    uint8_t _0x18FFC129 [ 8 ] ;
    uint8_t _0x18FFC229 [ 8 ] ;
    uint8_t _0x18FFC329 [ 8 ] ;
    uint8_t _0x18FFC429 [ 8 ] ;
    uint8_t _0x10F61082 [ 8 ] ;
    uint8_t _0x18F60094 [ 8 ] ;
    
    uint8_t     z_x;
    uint8_t     z_y;
    uint16_t    z_key;  //  12个按钮
    
    uint8_t     y_x;
    uint8_t     y_y;
    uint16_t    y_key;  //  12个按钮
} ;
typedef struct _APP_CAN1_DATA_struct APP_CAN1_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_CAN1 ;
#endif
