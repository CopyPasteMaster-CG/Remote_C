
#include "APP_RF.h"

#include "HARDWARE_RF.h"

#include "check/check.h"



static void RF_task_fun ( ULONG thread_input ) ;
static void RF_DELEATE_FUN ( void ) ;

static ALIGN_TYPE RF_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_RF_DATA_typedefstruct RF_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_RF= {
    .name_str                   =   "APP_RF" ,                         //  任务名字
    .prio                       =   15 ,                               //  任务优先级
    .TaskStartStk_point         =   RF_TaskStartStk ,                  //  任务堆栈地址
    .TaskStartStk_size          =   sizeof ( RF_TaskStartStk ) ,       //  任务堆栈尺寸
    .task_fun                   =   RF_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &RF_task_memory_buffer ,           //  任务共享内存指针
    .task_memory_buffer_size    =   sizeof ( RF_task_memory_buffer ) , //  任务共享内存尺寸
    .thread_deleate_callback    =   RF_DELEATE_FUN ,                   //  任务删除的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_RF = {
    .config = &APP_CONFIG_RF,
} ;


static inline void APP_RF_WRITE_DATA ( APP_RF_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_RF.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &RF_task_memory_buffer , data , sizeof(APP_RF_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_RF.mutex_id ) ;
}
static inline void APP_RF_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_RF.event_id , flags , TX_OR ) ;
}
static void RF_DELEATE_FUN(void)
{
    HARDWARE_RF_FUN.DeInit(NULL);
}


static void delay(uint32_t ms)
{
    tx_thread_sleep(ms);
}


static TX_SEMAPHORE rf_semaphore;   //  用于控制无线模块的信号量
static bool tx_begen(HARDWARE_RF_Handle_typedefstruct * handle)
{
    ( void ) handle;
    tx_semaphore_get(&rf_semaphore, 100);   //  不能死等，预估出足够进行一次无线发送的时间
    return true;
}

static bool tx_done(HARDWARE_RF_Handle_typedefstruct * handle)
{
    ( void ) handle;
    tx_semaphore_put(&rf_semaphore);    //  用完了，释放资源
    return true;
}

static bool rx_begen(HARDWARE_RF_Handle_typedefstruct * handle)
{
    ( void ) handle;
    tx_semaphore_get(&rf_semaphore, 100);   //  死等，直至RF模块空闲
    return true;
}

static bool rx_done(HARDWARE_RF_Handle_typedefstruct * handle)
{
    ( void ) handle;
    tx_semaphore_put(&rf_semaphore);    //  用完了，释放资源
    return true;
}

//  打断现有的流程
static void reset_semaphore(void)
{
    while(tx_semaphore_get(&rf_semaphore, TX_NO_WAIT) == TX_SUCCESS){
    }
    tx_semaphore_put(&rf_semaphore);
}

static void RF_task_fun(ULONG thread_input)
{
//    static const uint8_t DiZhiMa[4]={0x12, 0x34, 0x56, 0x78};
//    static const uint32_t PinDian[]={
//        420000000,  420500000,  421000000,  421500000,  422000000,  422500000,  423000000,  423500000,  424000000,  424500000,  
//        425000000,  425500000,  426000000,  426500000,  427000000,  427500000,  428000000,  428500000,  429000000,  429500000,  
//        430000000,  430500000,  431000000,  431500000,  432000000,  432500000,  433000000,  433500000,  434000000,  434500000,  
//        435000000,  435500000,  436000000,  436500000,  437000000,  437500000,  438000000,  438500000,  439000000,  439500000,  
//        440000000,  440500000,  441000000,  441500000,  442000000,  442500000,  443000000,  443500000,  444000000,  444500000,  
//        445000000,  445500000,  446000000,  446500000,  447000000,  447500000,  448000000,  448500000,  449000000,  449500000,  
//    };
//    const uint8_t PinDian_Num = sizeof(PinDian) / sizeof(PinDian[0]);
//    uint8_t PinDian_cnt;
    
    static const uint8_t DiZhiMa[4]={ 0xE0,0x00,0xAF,0x6E };    //  地址码
    static const uint8_t PinDian = 0x4c;                        //  频点
    
    HARDWARE_RF_Handle_typedefstruct handle;
    uint8_t tx_buf[sizeof((APP_RF_DATA_typedefstruct){}.buf)];  //  默认与任务中的缓存一致，可自行手动更改，接收跟着任务走
    ULONG semaphore_value=0;
    uint8_t rx_heart;
    uint32_t check_tick;
    
    APP_RF_DATA_typedefstruct task ;
    static const uint8_t tx_len = sizeof(tx_buf);
    static const uint8_t rx_len = sizeof(task.buf);
        
    uint32_t rf_tx_tick;
    bool rf_tx_enable;
        
    APP_CAN2_DATA_typedefstruct can2;
    
    
    ( void ) thread_input ;
    ( void ) reset_semaphore ;
    ( void ) semaphore_value ;
    ( void ) rx_heart ;
    ( void ) task ;
    ( void ) APP_RF_WRITE_DATA ;
    
    //  启动放到第一个执行操作之前
    APP_RF_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_RF_DATA_typedefstruct ) ) ;
    task.PD = PinDian;
    task.DZM[0] = DiZhiMa[0];
    task.DZM[1] = DiZhiMa[1];
    task.DZM[2] = DiZhiMa[2];
    task.DZM[3] = DiZhiMa[3];
    APP_RF_WRITE_DATA(&task) ;
    
    
    memset(&handle, 0, sizeof(handle));    
    
    tx_semaphore_create(&rf_semaphore, "SEMAPHORE_RF", 1) ;
    
    RF_reinitialize:
    handle.RF_MODE = RF_MODE_AUTO;
    
    handle.delay_ms = delay;
    handle.tx.data=tx_buf;
    handle.tx.len=tx_len;
    handle.tx.fre=422400000+100000*PinDian;
    handle.tx.key = DiZhiMa;
    handle.tx.key_len = sizeof(DiZhiMa);
    handle.tx.begin = tx_begen;
    handle.tx.done = tx_done;
    
    handle.rx.begin = rx_begen;
    handle.rx.data = task.buf;
    handle.rx.done = rx_done;
    handle.rx.fre=422400000+100000*PinDian;
    handle.rx.heart=0;
    handle.rx.key = DiZhiMa;
    handle.rx.key_len = sizeof(DiZhiMa);
    handle.rx.len=rx_len;
    
    
    for(uint8_t i=0; i<tx_len; i++){
        tx_buf[i] = i+1;
    }
    
    while(HARDWARE_RF_FUN.Init(&handle) == false){
        tx_thread_sleep(100);
    };
    
    //  初始化放到初始化之后
    APP_RF_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    //  运行放到循环之前
    APP_RF_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    
    check_tick = tx_time_get();
    rx_heart = handle.rx.heart; //  同虏陆袆谈
    task.rx_tick=tx_time_get();
    rf_tx_tick=tx_time_get();
    rf_tx_enable=true;
    for (; ;)
    {
        //  接收到新的无线数据，进行处理
        if(rx_heart != handle.rx.heart){
			rx_heart = handle.rx.heart;
            if(task.buf[rx_len-1]==SumCheck(task.buf,rx_len-1)){
                //  和校验通过
                task.long_connect=1;
                task.rx_tick=tx_time_get();
                rf_tx_tick=tx_time_get();
                rf_tx_enable=true;
                APP_RF_WRITE_DATA(&task);
            }
        }
        
        if((tx_time_get()-rf_tx_tick)>1000){
            task.long_connect=0;
            APP_RF_WRITE_DATA(&task);
            HARDWARE_RF_FUN.DeInit(&handle);
            goto RF_reinitialize;
        }else if(rf_tx_enable){
            if((tx_time_get()-rf_tx_tick)>10){
                rf_tx_enable=false;
                APP_READ_DATA(&APP_HANDLE_CAN2,&can2);
                reset_semaphore();
                
                //	复位一下发送缓存的数据
                memset(tx_buf, 0, sizeof(tx_buf));
                
                tx_buf[ 0] = 0xF0;
                tx_buf[ 1] = can2._0x18F0081.da[0];
                tx_buf[ 2] = can2._0x18F0081.da[4];
                tx_buf[ 3] = can2._0x18F0081.da[5];
                tx_buf[ 4] = can2._0x18F0081.da[6];
                tx_buf[ 5] = can2._0x18F0081.da[7];
                tx_buf[ 6] = can2._0x18F0082.da[0];
                tx_buf[ 7] = can2._0x18F0082.da[1];
                tx_buf[ 8] = can2._0x18F0082.da[2];
                tx_buf[ 9] = can2._0x18F0082.da[3];
                tx_buf[10] = can2._0x18F0083.da[0];
                tx_buf[11] = can2._0x18F0083.da[1];
                tx_buf[12] = can2._0x18F0083.da[2];
                tx_buf[13] = can2._0x18F0083.da[3];
                tx_buf[14] = can2._0x18F0083.da[4];
                tx_buf[15] = can2._0x18F0083.da[5];
                tx_buf[16] = can2._0x18F0084.da[0];
                tx_buf[17] = can2._0x18F0084.da[1];
                tx_buf[18] = can2._0x18F0084.da[2];
                tx_buf[19] = can2._0x18F0084.da[3];
                tx_buf[sizeof(tx_buf)-1] = SumCheck(tx_buf, sizeof(tx_buf)-1);
                HARDWARE_RF_FUN.Tx(&handle);
            }
        }
        
        //  只要当前无线模块空闲，就执行无线接收任务
        tx_semaphore_info_get(&rf_semaphore, NULL, &semaphore_value, NULL, NULL, NULL); //  读取当前信号量里面，的计数值
        if(semaphore_value){
            HARDWARE_RF_FUN.Rx(&handle);
        }
        
        //  无线连接检测，失败了就要复位模块
        if((tx_time_get()-check_tick)>50){
            check_tick = tx_time_get();
            if(HARDWARE_RF_FUN.Find(&handle)==0){
                if(HARDWARE_RF_FUN.Find(&handle)==0){
                    HARDWARE_RF_FUN.DeInit(&handle);
                    goto RF_reinitialize;
                }
            }
        }
        
        tx_thread_sleep(2) ;
    }
}


bool APP_RF_to_key(APP_RF_DATA_typedefstruct * in, uint32_t key)
{
    return in->buf[1+key/8] & (0x01<<(key%8));
}
