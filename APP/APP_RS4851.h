
#ifndef __APP_RS4851_H__
#define __APP_RS4851_H__

#include "APP.h"

struct _APP_RS4851_DATA_struct {
    uint8_t buf [ 32 ] ;
    uint8_t long_connect;
    uint32_t last_tick;
} ;
typedef struct _APP_RS4851_DATA_struct APP_RS4851_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_RS4851 ;

#endif
