
#include "APP_LED.h"

#include "HARDWARE_LED.h"

static void LED_task_fun ( ULONG thread_input ) ;
static void LED_DELEATE_FUN ( void ) ;

static ALIGN_TYPE LED_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_LED_DATA_typedefstruct LED_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_LED= {
    .name_str                   =   "APP_LED" ,                         //  任务名称
    .prio                       =   20 ,                                //  优先级
    .TaskStartStk_point         =   LED_TaskStartStk ,                  //  堆栈地址
    .TaskStartStk_size          =   sizeof ( LED_TaskStartStk ) ,       //  堆栈大小
    .task_fun                   =   LED_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &LED_task_memory_buffer ,           //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( LED_task_memory_buffer ) , //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   LED_DELEATE_FUN ,                   //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_LED = {
    .config = &APP_CONFIG_LED,
} ;


static inline void APP_LED_WRITE_DATA ( APP_LED_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_LED.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &LED_task_memory_buffer , data , sizeof(APP_LED_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_LED.mutex_id ) ;
}
static inline void APP_LED_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_LED.event_id , flags , TX_OR ) ;
}
static void LED_DELEATE_FUN(void)
{
    HARDWARE_LED_FUN.DeInit();
}






static void LED_task_fun(ULONG thread_input)
{
    APP_LED_DATA_typedefstruct task;
    
    APP_OEXT2_DATA_typedefstruct oext2;
    APP_RS4852_DATA_typedefstruct rs4852;
    
    ( void ) thread_input ;

    //  �����ŵ���һ��ִ�в���֮ǰ
    APP_LED_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_LED_DATA_typedefstruct ) ) ;
    APP_LED_WRITE_DATA ( &task ) ;

    HARDWARE_LED_FUN.Init() ;
    //  ��ʼ���ŵ���ʼ��֮��
    APP_LED_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    //  ���зŵ�ѭ��֮ǰ
    APP_LED_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    for (; ;)
    {
        APP_READ_DATA(&APP_HANDLE_OEXT2, &oext2);
        APP_READ_DATA(&APP_HANDLE_RS4852, &rs4852);
        
        if( (oext2.long_connect==1)
        &&  ((tx_time_get()-oext2.last_tick)<150)){
            if(HARDWARE_LED_FUN.Read(HARDWARE_LED_PORT_Y)){
                HARDWARE_LED_FUN.Off(HARDWARE_LED_PORT_Y);
            }else{
                HARDWARE_LED_FUN.On(HARDWARE_LED_PORT_Y);
            }
        }else{
            HARDWARE_LED_FUN.Off(HARDWARE_LED_PORT_Y);
        }
        
        if( (rs4852.long_connect==1)
        &&  ((tx_time_get()-rs4852.last_tick)<150)){
            if(HARDWARE_LED_FUN.Read(HARDWARE_LED_PORT_R)){
                HARDWARE_LED_FUN.Off(HARDWARE_LED_PORT_R);
            }else{
                HARDWARE_LED_FUN.On(HARDWARE_LED_PORT_R);
            }
        }else{
            HARDWARE_LED_FUN.Off(HARDWARE_LED_PORT_R);
        }
        
        
        tx_thread_sleep(50) ;
    }
}
