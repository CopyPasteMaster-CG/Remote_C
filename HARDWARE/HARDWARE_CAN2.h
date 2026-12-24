
#ifndef __HARDWARE_CAN2_H__
#define __HARDWARE_CAN2_H__

#include "stdint.h"
#include	"stdbool.h"

enum _HARDWARE_CAN2_BAUD_enum {
    HARDWARE_CAN2_BAUD_1Mbps = 0 ,
    HARDWARE_CAN2_BAUD_800kbps ,
    HARDWARE_CAN2_BAUD_500kbps ,
    HARDWARE_CAN2_BAUD_250kbps ,
    HARDWARE_CAN2_BAUD_125kbps ,
    HARDWARE_CAN2_BAUD_100kbps ,
    HARDWARE_CAN2_BAUD_95kbps ,
    HARDWARE_CAN2_BAUD_83kbps ,
    HARDWARE_CAN2_BAUD_50kbps ,
    HARDWARE_CAN2_BAUD_47kbps ,
    HARDWARE_CAN2_BAUD_33kbps ,
    HARDWARE_CAN2_BAUD_20kbps ,
    HARDWARE_CAN2_BAUD_10kbps ,
    HARDWARE_CAN2_BAUD_5kbps ,
} ;
typedef enum _HARDWARE_CAN2_BAUD_enum HARDWARE_CAN2_BAUD_typedefenum ;

enum _HARDWARE_CAN2_TYPE_enum {
    HARDWARE_CAN2_TYPE_STD = 0 ,
    HARDWARE_CAN2_TYPE_EXT = 0x00000004 ,
} ;
typedef enum _HARDWARE_CAN2_TYPE_enum HARDWARE_CAN2_TYPE_typedefenum ;

enum _HARDWARE_CAN2_RTR_enum {
    HARDWARE_CAN2_RTR_DATA = 0 ,
    HARDWARE_CAN2_RTR_REMOTE = 0x00000002 ,
} ;
typedef enum _HARDWARE_CAN2_RTR_enum HARDWARE_CAN2_RTR_typedefenum;

struct __HARDWARE_CAN2_DATA_struct {
    HARDWARE_CAN2_TYPE_typedefenum type ;
    HARDWARE_CAN2_RTR_typedefenum rtr ;
    uint8_t dlc ;
    uint32_t id ;
    uint8_t data [ 8 ] ;
} ;
typedef struct __HARDWARE_CAN2_DATA_struct HARDWARE_CAN2_DATA_typedefstruct ;

typedef void ( * HARDWARE_CAN2_Tx_Callback_typedef ) ( char mode ) ;
typedef void ( * HARDWARE_CAN2_Rx_Callback_typedef ) ( HARDWARE_CAN2_DATA_typedefstruct * config ) ;

struct _HARDWARE_CAN2_FUN_struct {
    char ( * Init ) ( HARDWARE_CAN2_BAUD_typedefenum baud , HARDWARE_CAN2_Tx_Callback_typedef TxCallBack , HARDWARE_CAN2_Rx_Callback_typedef RxCallBack ) ;
    char ( * Tx ) ( HARDWARE_CAN2_DATA_typedefstruct * config ) ;
    bool (*IsFull)(void);
    bool (*IsEmpty)(void);
} ;
typedef const struct _HARDWARE_CAN2_FUN_struct HARDWARE_CAN2_FUN_typestruct;
extern HARDWARE_CAN2_FUN_typestruct HARDWARE_CAN2_FUN;

#endif
