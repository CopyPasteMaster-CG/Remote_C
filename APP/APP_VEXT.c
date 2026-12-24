
#include "APP_VEXT.h"

#include "HARDWARE_VEXT.h"

static void VEXT_task_fun ( ULONG thread_input ) ;
static void VEXT_DELEATE_FUN ( void ) ;

static ALIGN_TYPE VEXT_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_VEXT_DATA_typedefstruct VEXT_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_VEXT= {
    .name_str                   =   "APP_VEXT" ,                         //  任务名称
    .prio                       =   20 ,                                 //  优先�?
    .TaskStartStk_point         =   VEXT_TaskStartStk ,                  //  堆栈地址
    .TaskStartStk_size          =   sizeof ( VEXT_TaskStartStk ) ,       //  堆栈大小
    .task_fun                   =   VEXT_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &VEXT_task_memory_buffer ,           //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( VEXT_task_memory_buffer ) , //  自定义，任务发布状态的专属缓存的大�?
    .thread_deleate_callback    =   VEXT_DELEATE_FUN ,                   //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_VEXT = {
    .config = &APP_CONFIG_VEXT,
} ;


static inline void APP_VEXT_WRITE_DATA ( APP_VEXT_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_VEXT.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &VEXT_task_memory_buffer , data , sizeof(APP_VEXT_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_VEXT.mutex_id ) ;
}
static inline void APP_VEXT_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_VEXT.event_id , flags , TX_OR ) ;
}
static void VEXT_DELEATE_FUN(void)
{
    HARDWARE_VEXT_FUN.DeInit();
}






static void VEXT_task_fun(ULONG thread_input)
{
    APP_VEXT_DATA_typedefstruct task;
    
    APP_OEXT2_DATA_typedefstruct oext2;
    
    ( void ) thread_input ;

    //  �����ŵ���һ��ִ�в���֮ǰ
    APP_VEXT_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_VEXT_DATA_typedefstruct ) ) ;
    APP_VEXT_WRITE_DATA ( &task ) ;

    HARDWARE_VEXT_FUN.Init() ;
    //  ��ʼ���ŵ���ʼ��֮��
    APP_VEXT_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    //  ���зŵ�ѭ��֮ǰ
    APP_VEXT_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    for (; ;)
    {
        APP_READ_DATA(&APP_HANDLE_OEXT2, &oext2);
        if( (oext2.long_connect==0)
        ||  ((tx_time_get()-oext2.last_tick)>500)){
            HARDWARE_VEXT_FUN.Off(HARDWARE_VEXT_PORT_12V_CH1);
        }else{
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_12V_CH1);
        }
        
//        if(HARDWARE_VEXT_FUN.Read(HARDWARE_VEXT_PORT_5V_CH1)){
//            HARDWARE_VEXT_FUN.Off(HARDWARE_VEXT_PORT_5V_CH1);
//        }else{
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_5V_CH1);
//            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_12V_CH1);
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_12V_CH2);
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_12V_CH3);
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_24V_CH1);
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_24V_CH2);
            HARDWARE_VEXT_FUN.On(HARDWARE_VEXT_PORT_24V_CH3);
//        }
        
        tx_thread_sleep(100) ;
    }
}
