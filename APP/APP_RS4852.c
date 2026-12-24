
#include "APP_RS4852.h"

#include "HARDWARE_RS4852.h"

static void RS4852_task_fun ( ULONG thread_input ) ;
static void RS4852_DELEATE_FUN ( void ) ;

static ALIGN_TYPE RS4852_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_RS4852_DATA_typedefstruct RS4852_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_RS4852= {
    .name_str                   =   "APP_RS4852" ,                           //  任务名称
    .prio                       =   20 ,                                    //  优先级
    .TaskStartStk_point         =   RS4852_TaskStartStk ,                    //  堆栈地址
    .TaskStartStk_size          =   sizeof ( RS4852_TaskStartStk ) ,         //  堆栈大小
    .task_fun                   =   RS4852_task_fun ,                        //  任务函数
    .task_memory_buffer_point   =   &RS4852_task_memory_buffer ,             //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( RS4852_task_memory_buffer ) ,   //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   RS4852_DELEATE_FUN ,                     //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_RS4852 = {
    .config = &APP_CONFIG_RS4852,
} ;


static inline void APP_RS4852_WRITE_DATA ( APP_RS4852_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_RS4852.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &RS4852_task_memory_buffer , data , sizeof(APP_RS4852_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_RS4852.mutex_id ) ;
}
static inline void APP_RS4852_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_RS4852.event_id , flags , TX_OR ) ;
}
static void RS4852_DELEATE_FUN(void)
{
    HARDWARE_RS4852_FUN.DeInit();
}

#include "check.h"
#include "ring/MIDDLE_RING.h"
static uint8_t rx_buf[100];  //  环形队列实际的缓存，每种实际应用时，缓存大小各不相同
static const MIDDLE_RING_CONFIG_typedefstruct RING_RS4852_RX_CONFIG={   //  把缓存的信息抽出来，这部分只是规整数据，不会涉及后续更改，最好设置为常量
    .buffer = rx_buf,                                           //  缓存地址
    .size = sizeof(rx_buf[0]),                                  //  缓存单个元素的大小
    .max = sizeof(rx_buf)/sizeof(rx_buf[0]),        //  缓存元素的个数，最少是2个
};
static MIDDLE_RING_HANDLE_typedefstruct RING_RS4852_RX_handle={         //  环形队列的句柄，实际使用的句柄      
    .config = &RING_RS4852_RX_CONFIG,   //  每个句柄保证缓存配置的唯一性
};

static void RS4852_RX_Callback(uint8_t * da, size_t len)
{
    for(size_t i=0; i<len; i++){
        if(MIDDLE_RING_In(&RING_RS4852_RX_handle, &da[i])!=true){
            return;
        }
    }
}


static void RS4852_task_fun(ULONG thread_input)
{
    APP_RS4852_DATA_typedefstruct task;
    
//    struct{
//        uint8_t buf[70];
//        uint32_t tick;
//    }tx;
        
    uint32_t rx_tick;
    
    
    ( void ) thread_input ;

    APP_RS4852_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_RS4852_DATA_typedefstruct ) ) ;
    APP_RS4852_WRITE_DATA ( &task ) ;

    MIDDLE_RING_Init(&RING_RS4852_RX_handle);
    HARDWARE_RS4852_FUN.Init(115200, RS4852_RX_Callback) ;
    
    APP_RS4852_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    APP_RS4852_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    
    rx_tick = tx_time_get();
    
    for (; ;)
    {
        //  从环形缓冲区内读取数据
        do{
            const static uint8_t pack_handle[]={0xF1};
            const static size_t onec_pack = 24;
            uint8_t rx_buf[onec_pack];
            
            uint8_t count;
            enum{
                rx_check_err_no,
                rx_check_err_read,
                rx_check_err_data,
            }rx_check_err_code;
            
            rx_data_check:
            
            //  包头检测
            rx_check_err_code=rx_check_err_no;
            for(count=0; count<(sizeof(pack_handle)); count++){
                if(!MIDDLE_RING_Read(&RING_RS4852_RX_handle, count, &rx_buf[count])){
                    rx_check_err_code=rx_check_err_read;
                    break;
                }else{
                    rx_tick = tx_time_get();
                }
                if(rx_buf[count]!=pack_handle[count]){
                    rx_check_err_code=rx_check_err_data;
                    break;
                }
            }
            
            //  错误判定
            if(rx_check_err_code==rx_check_err_no){
                if(MIDDLE_RING_Using(&RING_RS4852_RX_handle)>=onec_pack){
                    for(count=sizeof(pack_handle); count<onec_pack; count++){
                        MIDDLE_RING_Read(&RING_RS4852_RX_handle, count, &rx_buf[count]);
                    }
                    //  这一包错误，包头作废，重新找包头
                    if(rx_buf[onec_pack-2]!=onec_pack){
                        MIDDLE_RING_Remove(&RING_RS4852_RX_handle, sizeof(pack_handle));
                        goto rx_data_check;
                    }
                    if(SumCheck(rx_buf, onec_pack-1)==rx_buf[onec_pack-1]){
                        //  和校验正确，这一包正确接收
                        task.last_tick=tx_time_get();
                        
                        task.long_connect = 1;
                        memcpy(task.buf, rx_buf, onec_pack);

                        APP_RS4852_WRITE_DATA(&task);
                        MIDDLE_RING_Remove(&RING_RS4852_RX_handle, onec_pack);
                        goto rx_data_check;
                    }else{
                        //  和校验错误，包头作废，重新找包头
                        MIDDLE_RING_Remove(&RING_RS4852_RX_handle, sizeof(pack_handle));
                        goto rx_data_check;
                    }
                }
            }else if(rx_check_err_code==rx_check_err_data){
                //  包头不完全正确，去掉一个字节重新找包头
                MIDDLE_RING_Remove(&RING_RS4852_RX_handle, 1);
                goto rx_data_check;
            }
        }while(0);
        
        if((tx_time_get()-rx_tick)>500){
            rx_tick=tx_time_get();
            HARDWARE_RS4852_FUN.Init(115200, RS4852_RX_Callback) ;
            task.long_connect = 0;
            APP_RS4852_WRITE_DATA(&task);
        }
        
//        if((tx_time_get()-tx.tick)>=100){
//            tx.tick=tx_time_get();
//            APP_READ_DATA(&APP_HANDLE_CAN1, &can1);
//            tx.buf[0 ]=0xF0;
//            tx.buf[1 ]=sizeof(tx.buf);
//            memcpy(&(tx.buf[2 ]), can1._0x18F0081, 8);
//            memcpy(&(tx.buf[10]), can1._0x18F0082, 8);
//            memcpy(&(tx.buf[18]), can1._0x18F0083, 8);
//            memcpy(&(tx.buf[26]), can1._0x285, 8);
//            memcpy(&(tx.buf[34]), can1._0x286, 8);
//            memcpy(&(tx.buf[42]), can1._0x287, 8);
//            memcpy(&(tx.buf[50]), can1._0x288, 8);
//            memcpy(&(tx.buf[58]), can1._0x18FFC633, 8);
////            tx.buf[sizeof(tx.buf)-1]=SumCheck(tx.buf,sizeof(tx.buf)-1);
//            HARDWARE_RS4852_FUN.Tx(tx.buf, sizeof(tx.buf));
//        }
        
        tx_thread_sleep(2) ;
    }
}
