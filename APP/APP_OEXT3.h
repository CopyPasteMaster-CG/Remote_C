
#ifndef __APP_OEXT3_H__
#define __APP_OEXT3_H__

#include "APP.h"

struct _APP_OEXT3_DATA_struct {
    uint8_t buf [ 32 ] ;
    uint8_t long_connect;
    uint32_t last_tick;
} ;
typedef struct _APP_OEXT3_DATA_struct APP_OEXT3_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_OEXT3 ;

#endif
