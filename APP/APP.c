
#include "APP.h"

TX_MUTEX _APP_PRINTF_mutex_id ;


#include "SEGGER_RTT.h"

void APP_STRING_OUT(APP_STRING_TERMINAL_Typedefenum terminal, char const * str )
{
    tx_mutex_get(&_APP_PRINTF_mutex_id, TX_WAIT_FOREVER) ;
    SEGGER_RTT_TerminalOut(terminal, str) ;
    tx_mutex_put(&_APP_PRINTF_mutex_id) ;
}
static inline void APP_OUT( char const * str )
{
    APP_STRING_OUT ( APP_STRING_TERMINAL_1 , str ) ;
}

static TX_TIMER THREADX_RUN_TIMER;
static void periodic_timer_callback(ULONG input) 
{
    char str [ 100 ] ;
    size_t len;
    
    uint32_t cnt = 0 ;
    
    volatile TX_THREAD * tcb ;
    volatile TX_THREAD * next ;
    
    EXECUTION_TIME thread_total_time ;
    EXECUTION_TIME idle_time ;
    float CPU_usage = 0.0 ;
    
    
    _tx_execution_thread_total_time_get ( &thread_total_time ) ;
    _tx_execution_idle_time_get ( &idle_time ) ;
    CPU_usage = 100*(float)(thread_total_time)
                / (float)(thread_total_time + idle_time);
    
    
    APP_OUT( "\r\n\r\n" ) ;
    snprintf ( str , sizeof(str) , "\r\nticks %lu" , tx_time_get() ) ;
    APP_OUT ( str ) ;
    snprintf ( str , sizeof(str) , "\r\nCPU_usage %f%%", CPU_usage ) ;
    APP_OUT ( str ) ;
    snprintf ( str , sizeof(str) , "\r\n thread_total_time %llu", thread_total_time ) ;
    APP_OUT ( str ) ;
    snprintf ( str , sizeof(str) , "\r\n idle_time %llu", idle_time ) ;
    APP_OUT ( str ) ;
    APP_OUT ( "\r\n    priority   StackSize  CurStack   MaxStack   Time            Percent       Taskname" ) ;
    tcb = tx_thread_identify() ;
    next = tcb ;
    while ( next != NULL)
    {
//        snprintf ( str , sizeof(str)    ,  "\r\n%-3u %-10u %-10lu %-10u %-10u %-15u %10.2f%%   %s"
//                                        ,   cnt
//                                        ,   next->tx_thread_priority
//                                        ,   next->tx_thread_stack_size
//                                        ,   ((uint32_t)(next->tx_thread_stack_end)) - ((uint32_t)(next->tx_thread_stack_ptr))
//                                        ,   ((uint32_t)(next->tx_thread_stack_end)) - ((uint32_t)(next->tx_thread_stack_highest_ptr))
//                                        ,   ((uint32_t)(next->tx_thread_execution_time_total))
//                                        ,   100*(float)(next->tx_thread_execution_time_total)/(float)(thread_total_time + idle_time)
//                                        ,   next->tx_thread_name ) ;
        memset(str,' ', sizeof(str));
        len = snprintf ( str , sizeof(str)  ,  "\r\n%-3u %-10u %-10lu %-10u %-10u %-15u %.2f%%"
                                            ,   cnt
                                            ,   next->tx_thread_priority
                                            ,   next->tx_thread_stack_size
                                            ,   ((uint32_t)(next->tx_thread_stack_end)) - ((uint32_t)(next->tx_thread_stack_ptr))
                                            ,   ((uint32_t)(next->tx_thread_stack_end)) - ((uint32_t)(next->tx_thread_stack_highest_ptr))
                                            ,   ((uint32_t)(next->tx_thread_execution_time_total))
                                            ,   100*(float)(next->tx_thread_execution_time_total)/(float)(thread_total_time + idle_time)) ;
        str[len]=' ';
        str[80]='\0';
        APP_OUT ( str ) ;
        APP_OUT ( next->tx_thread_name ) ;
        cnt++;                 
        next = next->tx_thread_created_next;
        if (next == tcb)
        {
            break ;
        }
    }
    ( void ) input ;
}

//  创建各种任务，该函数在启动内核时自动调用
void tx_application_define(void *first_unused_memory)
{
    ( void ) first_unused_memory ;
    
    tx_mutex_create(&_APP_PRINTF_mutex_id, "MUTEX_APP_PRINTF", TX_INHERIT) ;
    SEGGER_RTT_Init() ;
    
    do{
        char str[50];
        APP_STRING_OUT(0,"\r\n\r\n\r\n start \r\n") ;
        APP_STRING_OUT(0,"\r\n fwBuildTime   : "  __DATE__ " " __TIME__) ;
            sprintf(str, "\r\n cVer          : %lu" , __STDC_VERSION__);
        APP_STRING_OUT(0,str);
        APP_STRING_OUT(0,"\r\n compilerVer   : "  __VERSION__) ;
            sprintf(str, "\r\n ARMCC_VERSION : %d" , __ARMCC_VERSION);
        APP_STRING_OUT(0,str);
            sprintf(str, "\r\n ARM Arch      : %d" , __ARM_ARCH);
        APP_STRING_OUT(0,str);
            sprintf(str, "\r\n ARM Profile   : %c" , __ARM_ARCH_PROFILE);
        APP_STRING_OUT(0,str);
    }while(0);
    
    tx_timer_create (   &THREADX_RUN_TIMER,
                        "THREADX_RUN_TIMER",
                        periodic_timer_callback,
                        0,           // 传递给回调函数的参数，这里传0
                        2000-1,         // 初始延迟：100 ticks
                        2000-1,          // 周期：50 ticks
                        TX_AUTO_ACTIVATE); // 自动激活
    
    APP_CREATE ( &APP_HANDLE_DO ) ;
    APP_CREATE ( &APP_HANDLE_LED ) ;
    APP_CREATE ( &APP_HANDLE_VEXT ) ;
    APP_CREATE ( &APP_HANDLE_CAN1 ) ;
    APP_CREATE ( &APP_HANDLE_CAN2 ) ;
    APP_CREATE ( &APP_HANDLE_RS4851 ) ;
    APP_CREATE ( &APP_HANDLE_RS4852 ) ;
    APP_CREATE ( &APP_HANDLE_OEXT2 ) ;
    APP_CREATE ( &APP_HANDLE_OEXT3 ) ;
//    APP_CREATE ( &APP_HANDLE_RF ) ;

    APP_START ( &APP_HANDLE_DO ) ;
    APP_START ( &APP_HANDLE_LED ) ;
    APP_START ( &APP_HANDLE_VEXT ) ;
    APP_START ( &APP_HANDLE_CAN1 ) ;
    APP_START ( &APP_HANDLE_CAN2 ) ;
    APP_START ( &APP_HANDLE_RS4851 ) ;
    APP_START ( &APP_HANDLE_RS4852 ) ;
    APP_START ( &APP_HANDLE_OEXT2 ) ;
    APP_START ( &APP_HANDLE_OEXT3 ) ;
//    APP_START ( &APP_HANDLE_RF ) ;
}

void HardFault_Handler(void)
{
    APP_STRING_OUT(0,"\r\n\r\n\r\n HardFault_Handler \r\n");
    while (1)
    {
        /* USER CODE BEGIN W1_HardFault_IRQn 0 */
        /* USER CODE END W1_HardFault_IRQn 0 */
    }
}




































bool APP_READ_DATA ( APP_HANDLE_typedefstruct * handle , void * data )
{
    bool return_state = true ;
    return_state &= ( TX_SUCCESS == tx_mutex_get ( &handle->mutex_id , TX_WAIT_FOREVER ) ) ;
    memcpy ( data , handle->config->task_memory_buffer_point , handle->config->task_memory_buffer_size ) ;
    return_state &= ( TX_SUCCESS == tx_mutex_put ( &handle->mutex_id ) ) ;
    return return_state;
}

bool APP_EVENT_READ ( APP_HANDLE_typedefstruct * handle , unsigned long * flags )
{
    bool return_state = true ;
    
    return_state &= tx_event_flags_info_get (   &handle->event_id ,
                                                TX_NULL ,
                                                flags ,
                                                TX_NULL ,
                                                TX_NULL ,
                                                TX_NULL) ;
                                                        
    return return_state;
}

bool APP_EVENT_WAIT ( APP_HANDLE_typedefstruct * handle , uint32_t flags , uint32_t timeout )
{
    bool return_state = true ;
    
    return_state &= tx_event_flags_get (    &handle->event_id ,
                                            flags ,
                                            TX_AND ,
                                            TX_NULL ,
                                            timeout ) ;
                                                        
    return return_state;
}

bool APP_CREATE ( APP_HANDLE_typedefstruct * handle )
{
    bool return_state = true ;
    
    if((handle->STATE != APP_STARE_DELEATE) && (handle->STATE != APP_STARE_NONE)){
        return false;
    }
    
    //  创建互斥量，用来保护共享数据的内存
    return_state &= ( TX_SUCCESS == tx_mutex_create ( &handle->mutex_id , handle->config->name_str , TX_INHERIT ) ) ;
    
    //  创建事件，用来访问任务的状态
    return_state &= ( TX_SUCCESS == tx_event_flags_create ( &handle->event_id , handle->config->name_str ) ) ;
    
    //  创建任务
    return_state &= ( TX_SUCCESS == tx_thread_create (  &handle->thread_id ,                    /* 任务控制块地址 */
                                                        handle->config->name_str ,              /* 任务名 */
                                                        handle->config->task_fun ,              /* 启动任务函数地址 */
                                                        0 ,                                     /* 传递给任务的参数 */
                                                        handle->config->TaskStartStk_point ,    /* 堆栈基地址 */
                                                        handle->config->TaskStartStk_size ,     /* 堆栈空间大小 */
                                                        handle->config->prio ,                  /* 任务优先级*/
                                                        handle->config->prio ,                  /* 任务抢占阀值 */
                                                        20 ,                                    /* 开启时间片，允许运行20ms */
                                                        TX_DONT_START ) ) ;                     /* 创建后不启动 */
    
    if ( return_state ) {
        tx_event_flags_set ( &handle->event_id , APP_CONTROL_STATE_create , TX_OR ) ;
        handle->STATE = APP_STARE_STOP;
    }else{
        APP_DELEATE ( handle ) ;
    }
                                                        
    return return_state;
}

bool APP_DELEATE ( APP_HANDLE_typedefstruct * handle )
{
    bool return_state = true ;
    
    if(handle->STATE == APP_STARE_DELEATE){
        return false;
    }
    
    //  删除互斥量
    return_state &= ( TX_SUCCESS == tx_mutex_delete ( &handle->mutex_id ) ) ;
    
    //  删除事件
    return_state &= ( TX_SUCCESS == tx_event_flags_delete ( &handle->event_id ) ) ;
    
    //  删除任务
    tx_thread_terminate ( &handle->thread_id ) ;
    return_state &= ( TX_SUCCESS == tx_thread_delete ( &handle->thread_id ) ) ;
                                                        
    if(handle->config->thread_deleate_callback){
        handle->config->thread_deleate_callback();
    }
    handle->STATE = APP_STARE_DELEATE;
    return return_state;
}

bool APP_START ( APP_HANDLE_typedefstruct * handle )
{
    bool return_state = true ;
    
    if(handle->STATE != APP_STARE_STOP){
        return false;
    }
    
    return_state &= tx_thread_resume ( &handle->thread_id ) ;
                   
    if(return_state){
        handle->STATE = APP_STARE_RUNNING;
    }
    
    return return_state;
}

bool APP_STOP ( APP_HANDLE_typedefstruct * handle )
{
    bool return_state = true ;
    
    if(handle->STATE != APP_STARE_RUNNING){
        return false;
    }
    
    return_state &= tx_thread_suspend ( &handle->thread_id ) ;
                   
    if(return_state){
        handle->STATE = APP_STARE_STOP;
    }
                                                        
    return return_state;
}