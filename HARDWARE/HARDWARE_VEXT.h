
#ifndef __HARDWARE_VEXT_H__
#define __HARDWARE_VEXT_H__

#include "stdint.h"
#include "stdbool.h"

enum HARDWARE_VEXT_PORT_enum{
	HARDWARE_VEXT_PORT_5V_CH1 = 0,
	HARDWARE_VEXT_PORT_12V_CH1,
	HARDWARE_VEXT_PORT_12V_CH2,
	HARDWARE_VEXT_PORT_12V_CH3,
	HARDWARE_VEXT_PORT_24V_CH1,
	HARDWARE_VEXT_PORT_24V_CH2,
	HARDWARE_VEXT_PORT_24V_CH3,
	
	HARDWARE_VEXT_PORT_MAX,
};

struct _HARDWARE_VEXT_FUN_struct{
    void ( * DeInit ) ( void ) ;
    void ( * Init ) ( void ) ;
    bool ( * Read ) ( enum HARDWARE_VEXT_PORT_enum ) ;
    void ( * On ) ( enum HARDWARE_VEXT_PORT_enum ) ;
    void ( * Off ) ( enum HARDWARE_VEXT_PORT_enum ) ;
} ;
typedef const struct _HARDWARE_VEXT_FUN_struct HARDWARE_VEXT_FUN_typestruct;
extern HARDWARE_VEXT_FUN_typestruct HARDWARE_VEXT_FUN;  // VEXT 相关的函数指针结构体

#endif
