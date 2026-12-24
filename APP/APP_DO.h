
#ifndef __APP_DO_H__
#define __APP_DO_H__

#include "APP.h"

enum APP_DO_PORT_ENUM{
    APP_DO_PORT_1 = 0,
    APP_DO_PORT_2,
    APP_DO_PORT_3,
    APP_DO_PORT_4,
    
    
    APP_DO_PORT_MAX,
};


struct _APP_DO_DATA_struct {
    uint8_t value [ APP_DO_PORT_MAX ] ;
} ;
typedef struct _APP_DO_DATA_struct APP_DO_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_DO ;

#endif
