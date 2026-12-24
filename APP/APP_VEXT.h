
#ifndef __APP_VEXT_H__
#define __APP_VEXT_H__

#include "APP.h"

enum APP_VEXT_PORT_ENUM{
    APP_VEXT_PORT_5V_CH1 = 0,
    APP_VEXT_PORT_12V_CH1,
    APP_VEXT_PORT_12V_CH2,
    APP_VEXT_PORT_12V_CH3,
    APP_VEXT_PORT_24V_CH1,
    APP_VEXT_PORT_24V_CH2,
    APP_VEXT_PORT_24V_CH3,
    
    
    APP_VEXT_PORT_MAX,
};


struct _APP_VEXT_DATA_struct {
    uint8_t value [ APP_VEXT_PORT_MAX ] ;
} ;
typedef struct _APP_VEXT_DATA_struct APP_VEXT_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_VEXT ;

#endif
