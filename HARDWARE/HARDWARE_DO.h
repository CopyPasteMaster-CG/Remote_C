
#ifndef __HARDWARE_DO_H__
#define __HARDWARE_DO_H__

#include "stdint.h"
#include "stdbool.h"

enum HARDWARE_DO_PORT_enum{
	HARDWARE_DO_PORT_1 = 0,
	HARDWARE_DO_PORT_2,
	HARDWARE_DO_PORT_3,
	HARDWARE_DO_PORT_4,
	
	
	HARDWARE_DO_PORT_MAX,
};

struct _HARDWARE_DO_FUN_struct{
    void ( * DeInit ) ( void ) ;
    void ( * Init ) ( void ) ;
    bool ( * Read ) ( enum HARDWARE_DO_PORT_enum ) ;
    void ( * On ) ( enum HARDWARE_DO_PORT_enum ) ;
    void ( * Off ) ( enum HARDWARE_DO_PORT_enum ) ;
} ;
typedef const struct _HARDWARE_DO_FUN_struct HARDWARE_DO_FUN_typestruct;
extern HARDWARE_DO_FUN_typestruct HARDWARE_DO_FUN;  // DO 相关的函数指针结构体

#endif
