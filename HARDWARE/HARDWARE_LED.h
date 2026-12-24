
#ifndef __HARDWARE_LED_H__
#define __HARDWARE_LED_H__

#include "stdint.h"
#include "stdbool.h"

enum HARDWARE_LED_PORT_enum{
	HARDWARE_LED_PORT_R = 0,
	HARDWARE_LED_PORT_Y,
	HARDWARE_LED_PORT_B,
	
	
	HARDWARE_LED_PORT_MAX,
};

struct _HARDWARE_LED_FUN_struct{
    void ( * DeInit ) ( void ) ;
    void ( * Init ) ( void ) ;
    bool ( * Read ) ( enum HARDWARE_LED_PORT_enum ) ;
    void ( * On ) ( enum HARDWARE_LED_PORT_enum ) ;
    void ( * Off ) ( enum HARDWARE_LED_PORT_enum ) ;
} ;
typedef const struct _HARDWARE_LED_FUN_struct HARDWARE_LED_FUN_typestruct;
extern HARDWARE_LED_FUN_typestruct HARDWARE_LED_FUN;  // LED 相关的函数指针结构体

#endif
