
#include "APP_CAN2.h"

#include "HARDWARE_CAN2.h"



static void CAN2_task_fun ( ULONG thread_input ) ;
static void CAN2_DELEATE_FUN ( void ) ;

static ALIGN_TYPE CAN2_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_CAN2_DATA_typedefstruct CAN2_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_CAN2= {
    .name_str                   =   "APP_CAN2" ,                         //  任务名称
    .prio                       =   20 ,                                 //  优先级
    .TaskStartStk_point         =   CAN2_TaskStartStk ,                  //  堆栈地址
    .TaskStartStk_size          =   sizeof ( CAN2_TaskStartStk ) ,       //  堆栈大小
    .task_fun                   =   CAN2_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &CAN2_task_memory_buffer ,           //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( CAN2_task_memory_buffer ) , //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   CAN2_DELEATE_FUN ,                   //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_CAN2 = {
    .config = &APP_CONFIG_CAN2,
} ;


static inline void APP_CAN2_WRITE_DATA ( APP_CAN2_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_CAN2.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &CAN2_task_memory_buffer , data , sizeof(APP_CAN2_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_CAN2.mutex_id ) ;
}
static inline void APP_CAN2_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_CAN2.event_id , flags , TX_OR ) ;
}
static void CAN2_DELEATE_FUN(void)
{
    
}


static TX_QUEUE queue_rx ;
static HARDWARE_CAN2_DATA_typedefstruct queue_buf [ 50 ] ;
static const uint32_t queue_max = sizeof(queue_buf) / sizeof(queue_buf [ 0 ]) ;

static void CAN2_Rx_Callback(HARDWARE_CAN2_DATA_typedefstruct * config)
{
    tx_queue_send(&queue_rx, config, TX_NO_WAIT) ;
}



#include "ring/MIDDLE_RING.h"
static HARDWARE_CAN2_DATA_typedefstruct RING_CAN2_TX_BUF[20];  //  环形队列实际的缓存，每种实际应用时，缓存大小各不相同
static const MIDDLE_RING_CONFIG_typedefstruct RING_CAN2_TX_CONFIG={   //  把缓存的信息抽出来，这部分只是规整数据，不会涉及后续更改，最好设置为常量
    .buffer = RING_CAN2_TX_BUF,                                           //  缓存地址
    .size = sizeof(RING_CAN2_TX_BUF[0]),                                  //  缓存单个元素的大小
    .max = sizeof(RING_CAN2_TX_BUF)/sizeof(RING_CAN2_TX_BUF[0]),        //  缓存元素的个数，最少是2个
};
static MIDDLE_RING_HANDLE_typedefstruct RING_CAN2_TX_handle={         //  环形队列的句柄，实际使用的句柄
    .config = &RING_CAN2_TX_CONFIG,   //  每个句柄保证缓存配置的唯一性
};

static void CAN2_Tx_Callback(char mode)
{
    ( void ) mode ;
    HARDWARE_CAN2_DATA_typedefstruct buf;
    //  FDCAN的发送缓存如果不满，就一直写入，满了就停止写入
    while(HARDWARE_CAN2_FUN.IsFull()==false){
        if(MIDDLE_RING_Out(&RING_CAN2_TX_handle, &buf)){
            HARDWARE_CAN2_FUN.Tx(&buf);
        }else{
            return;
        }
    }
}


static void CAN2_task_fun (ULONG thread_input)
{
    APP_CAN2_DATA_typedefstruct task ;
    HARDWARE_CAN2_DATA_typedefstruct hard ;
    
    struct{
        uint32_t tick;
        bool state;
    }send;
    
    static const HARDWARE_CAN2_BAUD_typedefenum can_baud = HARDWARE_CAN2_BAUD_250kbps;
    
    uint32_t add_to_ring_tick;
    
    uint32_t last_add_tick=0;   //  CAN 发送计时，防止出错
    
    APP_RS4852_DATA_typedefstruct rs4852;

    ( void ) thread_input ;
    ( void ) queue_max ;
    ( void ) queue_buf ;
    
    APP_CAN2_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_CAN2_DATA_typedefstruct ) ) ;
    APP_CAN2_WRITE_DATA(&task) ;
    
    tx_queue_create(&queue_rx, "CAN2_RX_QUEUE", sizeof(HARDWARE_CAN2_DATA_typedefstruct)/sizeof(ULONG), queue_buf, sizeof(queue_buf));
    HARDWARE_CAN2_FUN.Init (can_baud, CAN2_Tx_Callback, CAN2_Rx_Callback) ;
    
    APP_CAN2_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    APP_CAN2_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;

    
    MIDDLE_RING_Init(&RING_CAN2_TX_handle);
    send.state=true;
    
    for (; ;)
    {
        while (TX_SUCCESS == tx_queue_receive (&queue_rx, &hard, TX_NO_WAIT)) {
            if (hard.rtr == HARDWARE_CAN2_RTR_DATA) {
                if (hard.type == HARDWARE_CAN2_TYPE_EXT) {
                    if(hard.dlc==8) {
                        if(hard.id==0x18F0081) {
                            memcpy(task._0x18F0081.da, hard.data, 8);
                        }else if(hard.id==0x18F0082) {
                            memcpy(task._0x18F0082.da, hard.data, 8);
                        }else if(hard.id==0x18F0083) {
                            memcpy(task._0x18F0083.da, hard.data, 8);
                        }else if(hard.id==0x18F0084) {
                            memcpy(task._0x18F0084.da, hard.data, 8);
                        }
                    }
                }
            }
        }
        APP_CAN2_WRITE_DATA (&task) ;
        
                
        if(HARDWARE_CAN2_FUN.IsEmpty()){
            if(MIDDLE_RING_Out(&RING_CAN2_TX_handle, &hard)){
                HARDWARE_CAN2_FUN.Tx(&hard);
            }
            last_add_tick=tx_time_get();
        }else if((tx_time_get()-last_add_tick)>500){
            last_add_tick=tx_time_get();
            HARDWARE_CAN2_FUN.Init (can_baud, CAN2_Tx_Callback, CAN2_Rx_Callback) ;
        }

        if((tx_time_get()-add_to_ring_tick)>=50){
            //  通讯报文中没有写发送时间间隔，默认设置为50ms
            add_to_ring_tick=tx_time_get();
            
            APP_READ_DATA(&APP_HANDLE_RS4852, &rs4852);
            
            
            
            
            hard.dlc = 8 ;
            hard.rtr = HARDWARE_CAN2_RTR_DATA ;
            hard.type = HARDWARE_CAN2_TYPE_EXT ;
            
            
//            hard.data [ 0 ] = 0;
//            hard.data [ 1 ] = rf.buf[APP_RF__ADC_YouMen];
//            hard.data [ 2 ] = rf.buf[APP_RF__ADC_ZuoLvDaiQianJinHouTui];
//            hard.data [ 3 ] = rf.buf[APP_RF__ADC_YouLvDaiQianJinHouTui];
//            hard.data [ 4 ] = rf.buf[APP_RF__ADC_DouGanShenSuo];
//            hard.data [ 5 ] = rf.buf[APP_RF__ADC_DongBiShengJiang];
//            hard.data [ 6 ] = change_0_ff(rf.buf[APP_RF__ADC_ZuoYouHuiZhuan]);
//            hard.data [ 7 ] = change_0_ff(rf.buf[APP_RF__ADC_ChanDouWaXie]);
//            hard.id = 0xCF00483 ;
//            
//            hard.data [ 0 ] = 0;
//            hard.data [ 1 ] = rf.buf[APP_RF__ADC_YouMen];
//            hard.data [ 2 ] = rf.buf[APP_RF__ADC_ZuoLvDaiQianJinHouTui];
//            hard.data [ 3 ] = rf.buf[APP_RF__ADC_YouLvDaiQianJinHouTui];
//            hard.data [ 4 ] = rf.buf[APP_RF__ADC_DouGanShenSuo];
//            hard.data [ 5 ] = rf.buf[APP_RF__ADC_DongBiShengJiang];
//            hard.data [ 6 ] = change_0_ff(rf.buf[APP_RF__ADC_ZuoYouHuiZhuan]);
//            hard.data [ 7 ] = change_0_ff(rf.buf[APP_RF__ADC_ChanDouWaXie]);
//            hard.id = 0xCF00483 ;
//            
//            hard.data [ 0 ] = 0;
//            hard.data [ 1 ] = rf.buf[APP_RF__ADC_YouMen];
//            hard.data [ 2 ] = rf.buf[APP_RF__ADC_ZuoLvDaiQianJinHouTui];
//            hard.data [ 3 ] = rf.buf[APP_RF__ADC_YouLvDaiQianJinHouTui];
//            hard.data [ 4 ] = rf.buf[APP_RF__ADC_DouGanShenSuo];
//            hard.data [ 5 ] = rf.buf[APP_RF__ADC_DongBiShengJiang];
//            hard.data [ 6 ] = change_0_ff(rf.buf[APP_RF__ADC_ZuoYouHuiZhuan]);
//            hard.data [ 7 ] = change_0_ff(rf.buf[APP_RF__ADC_ChanDouWaXie]);
//            hard.id = 0xCF00483 ;
//            MIDDLE_RING_In(&RING_CAN2_TX_handle, &hard);
        }
        
        tx_thread_sleep (2) ;
    }
}
