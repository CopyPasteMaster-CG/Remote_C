
#ifndef __APP_H__
#define __APP_H__

#include "tx_api.h"
#include "stdint.h"
#include "stdbool.h"
#include "stdio.h"
#include "stdarg.h"

#define APP_CONTROL_STATE_create    (0x01 << 0)
#define APP_CONTROL_STATE_start     (0x01 << 0)
#define APP_CONTROL_STATE_init      (0x01 << 0)
#define APP_CONTROL_STATE_run       (0x01 << 0)

typedef enum{
    APP_STRING_TERMINAL_1 = 1,
    APP_STRING_TERMINAL_2 = 2,
    APP_STRING_TERMINAL_3 = 3,
    APP_STRING_TERMINAL_4 = 4,
    APP_STRING_TERMINAL_5 = 5,
    APP_STRING_TERMINAL_6 = 6,
    APP_STRING_TERMINAL_7 = 7,
    APP_STRING_TERMINAL_8 = 8,
    APP_STRING_TERMINAL_9 = 9,
    APP_STRING_TERMINAL_10 = 10,
    APP_STRING_TERMINAL_11 = 11,
    APP_STRING_TERMINAL_12 = 12,
    APP_STRING_TERMINAL_13 = 13,
    APP_STRING_TERMINAL_14 = 14,
    APP_STRING_TERMINAL_15 = 15,
}APP_STRING_TERMINAL_Typedefenum;
void APP_STRING_OUT(APP_STRING_TERMINAL_Typedefenum terminal, char const * str );






typedef struct{
    char * const name_str ;                             //  
    void * const task_memory_buffer_point ;             //  
    uint32_t const task_memory_buffer_size ;            //  
    ALIGN_TYPE * const TaskStartStk_point ;             //  
    uint32_t const TaskStartStk_size ;                  //  
    void ( * const thread_deleate_callback ) ( void ) ; //  
    void ( * const task_fun ) ( ULONG thread_input ) ;  //  
    uint32_t const prio ;                               //  
}APP_CONFIG_typedefstruct;

typedef struct {
    APP_CONFIG_typedefstruct const * const config ;

    enum{
        APP_STARE_NONE,         //  
        APP_STARE_DELEATE,      //  
        APP_STARE_STOP,         //  
        APP_STARE_RUNNING,      //  
    } STATE;
    TX_MUTEX mutex_id ;             //  
    TX_EVENT_FLAGS_GROUP event_id ; //  
    TX_THREAD thread_id ;           //  
}APP_HANDLE_typedefstruct;

bool APP_READ_DATA ( APP_HANDLE_typedefstruct * handle , void * data ) ;
bool APP_EVENT_READ ( APP_HANDLE_typedefstruct * handle , unsigned long * flags ) ;
bool APP_EVENT_WAIT ( APP_HANDLE_typedefstruct * handle , uint32_t flags , uint32_t timeout ) ;
bool APP_CREATE ( APP_HANDLE_typedefstruct * handle ) ;
bool APP_DELEATE ( APP_HANDLE_typedefstruct * handle ) ;
bool APP_START ( APP_HANDLE_typedefstruct * handle ) ;
bool APP_STOP ( APP_HANDLE_typedefstruct * handle ) ;


#include "APP_VEXT.h"
#include "APP_LED.h"
#include "APP_DO.h"
#include "APP_CAN1.h"
#include "APP_CAN2.h"
#include "APP_RS4851.h"
#include "APP_RS4852.h"
#include "APP_OEXT2.h"
#include "APP_OEXT3.h"
#include "APP_RF.h"
//#include "APP_ADC.h"
//#include "APP_IMU.h"
//#include "APP_NFC.h"
//#include "APP_RF.h"
//#include "APP_PSW.h"
#endif
