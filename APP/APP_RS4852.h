
#ifndef __APP_RS4852_H__
#define __APP_RS4852_H__

#include "APP.h"

struct _APP_RS4852_DATA_struct {
    union{
        uint8_t buf [ 24 ] ;
        struct{
            uint32_t                :8;
            uint32_t    KEY         :8;
            uint32_t    ADC_IN_1    :16;
            
            uint32_t    ADC_IN_2    :16;
            uint32_t    ADC_IN_3    :16;
            
            uint32_t    ADC_IN_4    :16;
            uint32_t    ADC_IN_5    :16;
            
            uint32_t    ADC_IN_6    :16;
            uint32_t    ADC_IN_ref  :16;
            
            uint32_t    ADC_temp    :16;
            uint32_t    ADC_Vref    :16;
        };
    };
    uint8_t long_connect;
    uint32_t last_tick;
} ;
typedef struct _APP_RS4852_DATA_struct APP_RS4852_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_RS4852 ;

#endif
