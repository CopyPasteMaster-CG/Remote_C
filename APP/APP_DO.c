
#include "APP_DO.h"

#include "HARDWARE_DO.h"

static void DO_task_fun ( ULONG thread_input ) ;
static void DO_DELEATE_FUN ( void ) ;

static ALIGN_TYPE DO_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_DO_DATA_typedefstruct DO_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_DO= {
    .name_str                   =   "APP_DO" ,                         //  任务名称
    .prio                       =   20 ,                               //  优先级
    .TaskStartStk_point         =   DO_TaskStartStk ,                  //  堆栈地址
    .TaskStartStk_size          =   sizeof ( DO_TaskStartStk ) ,       //  堆栈大小
    .task_fun                   =   DO_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &DO_task_memory_buffer ,           //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( DO_task_memory_buffer ) , //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   DO_DELEATE_FUN ,                   //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_DO = {
    .config = &APP_CONFIG_DO,
} ;


static inline void APP_DO_WRITE_DATA ( APP_DO_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_DO.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &DO_task_memory_buffer , data , sizeof(APP_DO_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_DO.mutex_id ) ;
}
static inline void APP_DO_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_DO.event_id , flags , TX_OR ) ;
}
static void DO_DELEATE_FUN(void)
{
    HARDWARE_DO_FUN.DeInit();
}






static void DO_task_fun(ULONG thread_input)
{
    APP_DO_DATA_typedefstruct task;
//    APP_OEXT2_DATA_typedefstruct oext2;
    APP_RF_DATA_typedefstruct rf;
    
    ( void ) thread_input ;

    //  �����ŵ���һ��ִ�в���֮ǰ
    APP_DO_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_DO_DATA_typedefstruct ) ) ;
    APP_DO_WRITE_DATA ( &task ) ;

    HARDWARE_DO_FUN.Init() ;
    //  ��ʼ���ŵ���ʼ��֮��
    APP_DO_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    //  ���зŵ�ѭ��֮ǰ
    APP_DO_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    for (; ;)
    {
        
        APP_READ_DATA(&APP_HANDLE_RF, &rf);
        if( (rf.long_connect==0)
        ||  ((tx_time_get()-rf.rx_tick)>500)
        ||  ((rf.buf[0 ]&0x03)!=0x02)
        ){
            rf.buf[1 ] = 0;
            rf.buf[2 ] = 0;
            rf.buf[3 ] = 0;
            rf.buf[4 ] = 0;
            rf.buf[5 ] = 0;
            rf.buf[6 ] = 0;
            rf.buf[7 ] = 128;
            rf.buf[8 ] = 128;
            rf.buf[9 ] = 128;
            rf.buf[10] = 128;
            rf.buf[11] = 128;
            rf.buf[12] = 128;
            rf.buf[13] = 0;
            rf.buf[14] = 0;
        }
        if(APP_RF_to_key(&rf, APP_RF__KEY_ZhengJiShangDian)){
            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_1);
        }else{
            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_1);
        }
//        if(HARDWARE_DO_FUN.Read(HARDWARE_DO_PORT_2)){
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_2);
//        }else{
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_2);
//        }
//        if(HARDWARE_DO_FUN.Read(HARDWARE_DO_PORT_3)){
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_3);
//        }else{
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_3);
//        }
//        if(HARDWARE_DO_FUN.Read(HARDWARE_DO_PORT_4)){
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_4);
//        }else{
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_4);
//        }
//        APP_READ_DATA(&APP_HANDLE_OEXT2, &oext2);
//        
//        if( (oext2.long_connect==0)
//        ||  ((tx_time_get()-oext2.last_tick)>500)){
//            reset_in_data:
//            oext2.buf[1 ] = 0;
//            oext2.buf[2 ] = 0;
//            oext2.buf[3 ] = 0;
//            oext2.buf[4 ] = 0;
//            oext2.buf[5 ] = 0;
//            oext2.buf[6 ] = 0;
//            oext2.buf[7 ] = 0x80;
//            oext2.buf[8 ] = 0x80;
//            oext2.buf[9 ] = 0x80;
//            oext2.buf[10] = 0x80;
//            oext2.buf[11] = 0x80;
//            oext2.buf[12] = 0x80;
//            oext2.buf[13] = 0x80;
//            oext2.buf[14] = 0x80;
//            oext2.buf[15] = 0;
//            oext2.buf[16] = 0x80;
//            oext2.buf[17] = 0x80;
//            oext2.buf[18] = 0x80;
//        }else if((oext2.buf[0]&0x03)!=0x02){
//            goto reset_in_data;
//        }
//        if(oext2.buf[1+(APP_OEXT2__KEY_CheZaiDianYvan/8) ]&(0x01<<(APP_OEXT2__KEY_CheZaiDianYvan%8))){
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_1);
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_2);
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_3);
//            HARDWARE_DO_FUN.On(HARDWARE_DO_PORT_4);
//        }else{
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_1);
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_2);
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_3);
//            HARDWARE_DO_FUN.Off(HARDWARE_DO_PORT_4);
//        }
        tx_thread_sleep(100) ;
    }
}
