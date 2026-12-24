
#include "APP_CAN1.h"

#include "HARDWARE_CAN1.h"



static void CAN1_task_fun ( ULONG thread_input ) ;
static void CAN1_DELEATE_FUN ( void ) ;

static ALIGN_TYPE CAN1_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_CAN1_DATA_typedefstruct CAN1_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_CAN1= {
    .name_str                   =   "APP_CAN1" ,                         //  任务名称
    .prio                       =   20 ,                                 //  优先级
    .TaskStartStk_point         =   CAN1_TaskStartStk ,                  //  堆栈地址
    .TaskStartStk_size          =   sizeof ( CAN1_TaskStartStk ) ,       //  堆栈大小
    .task_fun                   =   CAN1_task_fun ,                      //  任务函数
    .task_memory_buffer_point   =   &CAN1_task_memory_buffer ,           //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( CAN1_task_memory_buffer ) , //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   CAN1_DELEATE_FUN ,                   //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_CAN1 = {
    .config = &APP_CONFIG_CAN1,
} ;


static inline void APP_CAN1_WRITE_DATA ( APP_CAN1_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_CAN1.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &CAN1_task_memory_buffer , data , sizeof(APP_CAN1_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_CAN1.mutex_id ) ;
}
static inline void APP_CAN1_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_CAN1.event_id , flags , TX_OR ) ;
}
static void CAN1_DELEATE_FUN(void)
{
    
}


static TX_QUEUE queue_rx ;
static HARDWARE_CAN1_DATA_typedefstruct queue_buf [ 50 ] ;
static const uint32_t queue_max = sizeof(queue_buf) / sizeof(queue_buf [ 0 ]) ;

static void CAN1_Rx_Callback(HARDWARE_CAN1_DATA_typedefstruct * config)
{
    tx_queue_send(&queue_rx, config, TX_NO_WAIT) ;
}



#include "ring/MIDDLE_RING.h"
static HARDWARE_CAN1_DATA_typedefstruct RING_CAN1_TX_BUF[30];  //  环形队列实际的缓存，每种实际应用时，缓存大小各不相同
static const MIDDLE_RING_CONFIG_typedefstruct RING_CAN1_TX_CONFIG={   //  把缓存的信息抽出来，这部分只是规整数据，不会涉及后续更改，最好设置为常量
    .buffer = RING_CAN1_TX_BUF,                                           //  缓存地址
    .size = sizeof(RING_CAN1_TX_BUF[0]),                                  //  缓存单个元素的大小
    .max = sizeof(RING_CAN1_TX_BUF)/sizeof(RING_CAN1_TX_BUF[0]),        //  缓存元素的个数，最少是2个
};
static MIDDLE_RING_HANDLE_typedefstruct RING_CAN1_TX_handle={         //  环形队列的句柄，实际使用的句柄
    .config = &RING_CAN1_TX_CONFIG,   //  每个句柄保证缓存配置的唯一性
};

static void CAN1_Tx_Callback(char mode)
{
    ( void ) mode ;
    HARDWARE_CAN1_DATA_typedefstruct buf;
    //  FDCAN的发送缓存如果不满，就一直写入，满了就停止写入
    while(HARDWARE_CAN1_FUN.IsFull()==false){
        if(MIDDLE_RING_Out(&RING_CAN1_TX_handle, &buf)){
            HARDWARE_CAN1_FUN.Tx(&buf);
        }else{
            return;
        }
    }
}

static void CAN1_task_fun (ULONG thread_input)
{
    APP_CAN1_DATA_typedefstruct task ;
    HARDWARE_CAN1_DATA_typedefstruct hard ;
    
    struct{
        uint32_t tick;
        bool state;
    }send;
    
    static const HARDWARE_CAN1_BAUD_typedefenum can_baud = HARDWARE_CAN1_BAUD_250kbps;
    
    uint32_t add_to_ring_tick;
    
    uint32_t last_add_tick=0;   //  CAN 发送计时，防止出错
    
    APP_RS4852_DATA_typedefstruct rs4852;
    APP_OEXT2_DATA_typedefstruct oext2;

    ( void ) thread_input ;
    ( void ) queue_max ;
    ( void ) queue_buf ;
    
    APP_CAN1_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_CAN1_DATA_typedefstruct ) ) ;
    APP_CAN1_WRITE_DATA(&task) ;
    
    tx_queue_create(&queue_rx, "CAN1_RX_QUEUE", sizeof(HARDWARE_CAN1_DATA_typedefstruct)/sizeof(ULONG), queue_buf, sizeof(queue_buf));
    HARDWARE_CAN1_FUN.Init (can_baud, CAN1_Tx_Callback, CAN1_Rx_Callback) ;
    
    APP_CAN1_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    APP_CAN1_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;

    
    MIDDLE_RING_Init(&RING_CAN1_TX_handle);
    send.state=true;
    
    for (; ;)
    {
        while (TX_SUCCESS == tx_queue_receive (&queue_rx, &hard, TX_NO_WAIT)) {
            if (hard.rtr == HARDWARE_CAN1_RTR_DATA) {
                if (hard.type == HARDWARE_CAN1_TYPE_EXT) {
                    if(hard.dlc==8) {
                        if(hard.id==0x18FFC029) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18FFC029, hard.data, 8);
                        }else if(hard.id==0x18FFC129) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18FFC129, hard.data, 8);
                        }else if(hard.id==0x18FFC229) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18FFC229, hard.data, 8);
                        }else if(hard.id==0x18FFC329) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18FFC329, hard.data, 8);
                        }else if(hard.id==0x18FFC429) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18FFC429, hard.data, 8);
                        }else if(hard.id==0x10F61082) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x10F61082, hard.data, 8);
                        }else if(hard.id==0x18F60094) {
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            memcpy(task._0x18F60094, hard.data, 8);
                        }else if(hard.id==0x0cfdd633) { //  右摇杆
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            if(hard.data[4]==0xFF){
                                static const uint16_t max=1000;
                                uint8_t cnt;
                                uint16_t temp;
                                uint8_t * point;
                                
                                point = &task.y_x;
                                *point=128;
                                cnt=0;
                                //  X轴要负位置比0x80大
                                if((hard.data[cnt]&0x3F)==0x04){          //  操纵杆X 轴左负位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128+127*temp/max;
                                    }
                                }else if((hard.data[cnt]&0x3F)==0x10){    //  操纵杆X 轴右正位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128-128*temp/max;
                                    }
                                }
                                
                                point = &task.y_y;
                                cnt=2;
                                *point=128;
                                //  Y轴要负位置比0x80小
                                if((hard.data[cnt]&0x3F)==0x04){          //  操纵杆Y 轴后负位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128-128*temp/max;
                                    }
                                }else if((hard.data[cnt]&0x3F)==0x10){    //  操纵杆Y 轴前正位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128+127*temp/max;
                                    }
                                }
                                
                                //  12个按键状态
                                cnt=5;
                                for(uint8_t i=0; i<12; i++){
                                    if(((hard.data[cnt+(i/4)]<<((i%4)*2))&0xC0)==0x40){
                                        task.y_key |= (0x01<<i);
                                    }else{
                                        task.y_key &= ~(0x01<<i);
                                    }
                                }
                            }
                        }else if(hard.id==0x0cfdd634) { //  左摇杆
                            task.last_tick=tx_time_get();
                            task.long_connect=1;
                            if(hard.data[4]==0xFF){
                                static const uint16_t max=1000;
                                uint8_t cnt;
                                uint16_t temp;
                                uint8_t * point;
                                
                                point = &task.z_x;
                                *point=128;
                                cnt=0;
                                //  X轴要负位置比0x80大
                                if((hard.data[cnt]&0x3F)==0x04){          //  操纵杆X 轴左负位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128+127*temp/max;
                                    }
                                }else if((hard.data[cnt]&0x3F)==0x10){    //  操纵杆X 轴右正位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128-128*temp/max;
                                    }
                                }
                                
                                point = &task.z_y;
                                cnt=2;
                                *point=128;
                                //  Y轴要负位置比0x80小
                                if((hard.data[cnt]&0x3F)==0x04){          //  操纵杆Y 轴后负位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128-128*temp/max;
                                    }
                                }else if((hard.data[cnt]&0x3F)==0x10){    //  操纵杆Y 轴前正位置状态
                                    temp=(hard.data[cnt+1]<<2)+(hard.data[cnt]>>6);
                                    if(temp<=max){
                                        *point=128+127*temp/max;
                                    }
                                }
                                
                                //  12个按键状态
                                cnt=5;
                                for(uint8_t i=0; i<12; i++){
                                    if(((hard.data[cnt+(i/4)]<<((i%4)*2))&0xC0)==0x40){
                                        task.z_key |= (0x01<<i);
                                    }else{
                                        task.z_key &= ~(0x01<<i);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if(task.long_connect){
            if((tx_time_get()-task.last_tick)>500){
                task.long_connect=0;
            }
            APP_CAN1_WRITE_DATA (&task) ;
        }
        
                
        if(HARDWARE_CAN1_FUN.IsEmpty()){
            if(MIDDLE_RING_Out(&RING_CAN1_TX_handle, &hard)){
                HARDWARE_CAN1_FUN.Tx(&hard);
            }
            last_add_tick=tx_time_get();
        }else if((tx_time_get()-last_add_tick)>500){
            last_add_tick=tx_time_get();
            HARDWARE_CAN1_FUN.Init (can_baud, CAN1_Tx_Callback, CAN1_Rx_Callback) ;
        }

        if((tx_time_get()-add_to_ring_tick)>=50){
            //  通讯报文中没有写发送时间间隔，默认设置为50ms
            uint8_t cnt;
            add_to_ring_tick=tx_time_get();
            
            APP_READ_DATA(&APP_HANDLE_RS4852, &rs4852);
            APP_READ_DATA(&APP_HANDLE_OEXT2, &oext2);
            
            if( (rs4852.long_connect==0)
            ||  ((tx_time_get()-rs4852.last_tick)>150) ){
                memset(&rs4852, 0, sizeof(rs4852));
            }
            
            if( (oext2.long_connect==0)
            ||  ((tx_time_get()-oext2.last_tick)>150) ){
                memset(&oext2, 0, sizeof(oext2));
            }
            
            
            hard.dlc = 8 ;
            hard.rtr = HARDWARE_CAN1_RTR_DATA ;
            hard.type = HARDWARE_CAN1_TYPE_EXT ;
            
            //  测试RS485采集的状态，正常使用的时候屏蔽即可
//            hard.data [ 0 ] = rs4852.KEY;
//            hard.data [ 1 ] = 0;
//            hard.data [ 2 ] = 0;
//            hard.data [ 3 ] = 0;
//            hard.data [ 4 ] = 0;
//            hard.data [ 5 ] = 0;
//            hard.data [ 6 ] = 0;
//            hard.data [ 7 ] = 0;
//            hard.id = 0x1 ;
//            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
//            
//            
//            hard.data [ 0 ] = rs4852.ADC_IN_1>>8;
//            hard.data [ 1 ] = rs4852.ADC_IN_1;
//            hard.data [ 2 ] = rs4852.ADC_IN_2>>8;
//            hard.data [ 3 ] = rs4852.ADC_IN_2;
//            hard.data [ 4 ] = rs4852.ADC_IN_3>>8;
//            hard.data [ 5 ] = rs4852.ADC_IN_3;
//            hard.data [ 6 ] = rs4852.ADC_IN_4>>8;
//            hard.data [ 7 ] = rs4852.ADC_IN_4;
//            hard.id = 0x2 ;
//            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
//            
//            hard.data [ 0 ] = rs4852.ADC_IN_5>>8;
//            hard.data [ 1 ] = rs4852.ADC_IN_5;
//            hard.data [ 2 ] = rs4852.ADC_IN_6>>8;
//            hard.data [ 3 ] = rs4852.ADC_IN_6;
//            hard.data [ 4 ] = rs4852.ADC_IN_ref>>8;
//            hard.data [ 5 ] = rs4852.ADC_IN_ref;
//            hard.data [ 6 ] = 0;
//            hard.data [ 7 ] = 0;
//            hard.id = 0x3 ;
//            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            //  透传帧
            hard.id = 0x18FFC033 ;
            cnt=2;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC133 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC233 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC333 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC433 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC533 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC633 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC733 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC833 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFC933 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFCA33 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x18FFCB33 ;
            cnt+=8;
            memcpy(hard.data, &(oext2.buf[cnt]), 8);
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
            
            hard.id = 0x10F61181 ;
            cnt+=8;
            hard.data[0] = hard.data[1] = hard.data[2] = hard.data[3] = hard.data[4] = hard.data[5] = hard.data[6] = hard.data[7] = 0;
            if( (oext2.long_connect)
            &&  ((tx_time_get()-oext2.last_tick)<150) ){
                if(task._0x10F61082[0]==0x01){
                    hard.data[0] |= 0x01;
                }
                if(task._0x10F61082[1]==0x01){
                    hard.data[0] |= 0x10;
                }
                if(task._0x10F61082[2]==0x01){
                    hard.data[1] |= 0x01;
                }
                if(task._0x10F61082[3]==0x01){
                    hard.data[1] |= 0x10;
                }
                if(task._0x10F61082[4]==0x01){
                    hard.data[2] |= 0x01;
                }
                if(task._0x10F61082[5]==0x01){
                    hard.data[2] |= 0x10;
                }
                if(task._0x10F61082[6]==0x01){
                    hard.data[3] |= 0x01;
                }
                if(task._0x10F61082[7]==0x01){
                    hard.data[3] |= 0x10;
                }
            }
            MIDDLE_RING_In(&RING_CAN1_TX_handle, &hard);
        }
        
        tx_thread_sleep (2) ;
    }
}
