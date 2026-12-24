
#ifndef __HARDWARE_CAN1_H__
#define __HARDWARE_CAN1_H__

#include "stdint.h"
#include	"stdbool.h"

enum _HARDWARE_CAN1_BAUD_enum {
    HARDWARE_CAN1_BAUD_1Mbps = 0 ,
    HARDWARE_CAN1_BAUD_800kbps ,
    HARDWARE_CAN1_BAUD_500kbps ,
    HARDWARE_CAN1_BAUD_250kbps ,
    HARDWARE_CAN1_BAUD_125kbps ,
    HARDWARE_CAN1_BAUD_100kbps ,
    HARDWARE_CAN1_BAUD_95kbps ,
    HARDWARE_CAN1_BAUD_83kbps ,
    HARDWARE_CAN1_BAUD_50kbps ,
    HARDWARE_CAN1_BAUD_47kbps ,
    HARDWARE_CAN1_BAUD_33kbps ,
    HARDWARE_CAN1_BAUD_20kbps ,
    HARDWARE_CAN1_BAUD_10kbps ,
    HARDWARE_CAN1_BAUD_5kbps ,
} ;
typedef enum _HARDWARE_CAN1_BAUD_enum HARDWARE_CAN1_BAUD_typedefenum ;

enum _HARDWARE_CAN1_TYPE_enum {
    HARDWARE_CAN1_TYPE_STD = 0 ,
    HARDWARE_CAN1_TYPE_EXT = 0x00000004 ,
} ;
typedef enum _HARDWARE_CAN1_TYPE_enum HARDWARE_CAN1_TYPE_typedefenum ;

enum _HARDWARE_CAN1_RTR_enum {
    HARDWARE_CAN1_RTR_DATA = 0 ,
    HARDWARE_CAN1_RTR_REMOTE = 0x00000002 ,
} ;
typedef enum _HARDWARE_CAN1_RTR_enum HARDWARE_CAN1_RTR_typedefenum;

struct __HARDWARE_CAN1_DATA_struct {
    HARDWARE_CAN1_TYPE_typedefenum type ;
    HARDWARE_CAN1_RTR_typedefenum rtr ;
    uint8_t dlc ;
    uint32_t id ;
    uint8_t data [ 8 ] ;
} ;
typedef struct __HARDWARE_CAN1_DATA_struct HARDWARE_CAN1_DATA_typedefstruct ;

typedef void ( * HARDWARE_CAN1_Tx_Callback_typedef ) ( char mode ) ;
typedef void ( * HARDWARE_CAN1_Rx_Callback_typedef ) ( HARDWARE_CAN1_DATA_typedefstruct * config ) ;

struct _HARDWARE_CAN1_FUN_struct {
    char ( * Init ) ( HARDWARE_CAN1_BAUD_typedefenum baud , HARDWARE_CAN1_Tx_Callback_typedef TxCallBack , HARDWARE_CAN1_Rx_Callback_typedef RxCallBack ) ;
    char ( * Tx ) ( HARDWARE_CAN1_DATA_typedefstruct * config ) ;
    bool (*IsFull)(void);
    bool (*IsEmpty)(void);
} ;
typedef const struct _HARDWARE_CAN1_FUN_struct HARDWARE_CAN1_FUN_typestruct;
extern HARDWARE_CAN1_FUN_typestruct HARDWARE_CAN1_FUN;

#endif
