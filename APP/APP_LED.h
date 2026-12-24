
#ifndef __APP_LED_H__
#define __APP_LED_H__

#include "APP.h"

enum APP_LED_PORT_ENUM{
    APP_LED_PORT_R = 0,
    APP_LED_PORT_Y,
    APP_LED_PORT_B,
    
    
    APP_LED_PORT_MAX,
};


struct _APP_LED_DATA_struct {
    uint8_t value [ APP_LED_PORT_MAX ] ;
} ;
typedef struct _APP_LED_DATA_struct APP_LED_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_LED ;

#endif
