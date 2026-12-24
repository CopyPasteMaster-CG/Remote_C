
#ifndef __HARDWARE_SI443x_H__
#define __HARDWARE_SI443x_H__

#include "HARDWARE_RF.h"

//  SI443X无线模块，配置参数
struct _HARDWARE_RF_SI443x_CONFIG_struct {
    uint32_t AirBauds;  //  空中速率
    uint8_t pwr;        //  发射功率
} ;
typedef struct _HARDWARE_RF_SI443x_CONFIG_struct HARDWARE_RF_SI443x_CONFIG_typedefstruct ;

extern HARDWARE_RF_DEVICE_FUN_Typedefstruct const HARDWARE_SI443x_device;   //  SI443x无线模块的驱动表

#endif
