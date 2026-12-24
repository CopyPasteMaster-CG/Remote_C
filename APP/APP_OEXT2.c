
#include "APP_OEXT2.h"

#include "HARDWARE_OEXT2.h"

static void OEXT2_task_fun ( ULONG thread_input ) ;
static void OEXT2_DELEATE_FUN ( void ) ;

static ALIGN_TYPE OEXT2_TaskStartStk [ 2048 / sizeof(ALIGN_TYPE) ] ;
static APP_OEXT2_DATA_typedefstruct OEXT2_task_memory_buffer ;
static const APP_CONFIG_typedefstruct APP_CONFIG_OEXT2= {
    .name_str                   =   "APP_OEXT2" ,                           //  任务名称
    .prio                       =   20 ,                                    //  优先级
    .TaskStartStk_point         =   OEXT2_TaskStartStk ,                    //  堆栈地址
    .TaskStartStk_size          =   sizeof ( OEXT2_TaskStartStk ) ,         //  堆栈大小
    .task_fun                   =   OEXT2_task_fun ,                        //  任务函数
    .task_memory_buffer_point   =   &OEXT2_task_memory_buffer ,             //  自定义，任务发布状态的专属缓存的地址
    .task_memory_buffer_size    =   sizeof ( OEXT2_task_memory_buffer ) ,   //  自定义，任务发布状态的专属缓存的大小
    .thread_deleate_callback    =   OEXT2_DELEATE_FUN ,                     //  自定义，任务删除前的回调函数
};
APP_HANDLE_typedefstruct APP_HANDLE_OEXT2 = {
    .config = &APP_CONFIG_OEXT2,
} ;


static inline void APP_OEXT2_WRITE_DATA ( APP_OEXT2_DATA_typedefstruct * data )
{
    tx_mutex_get ( &APP_HANDLE_OEXT2.mutex_id , TX_WAIT_FOREVER ) ;
    memcpy ( &OEXT2_task_memory_buffer , data , sizeof(APP_OEXT2_DATA_typedefstruct) ) ;
    tx_mutex_put ( &APP_HANDLE_OEXT2.mutex_id ) ;
}
static inline void APP_OEXT2_EVENT_WRITE(uint32_t flags)
{
    tx_event_flags_set ( &APP_HANDLE_OEXT2.event_id , flags , TX_OR ) ;
}
static void OEXT2_DELEATE_FUN(void)
{
    HARDWARE_OEXT2_FUN.DeInit();
}

#include "check.h"
#include "ring/MIDDLE_RING.h"
static uint8_t rx_buf[300];  //  环形队列实际的缓存，每种实际应用时，缓存大小各不相同
static const MIDDLE_RING_CONFIG_typedefstruct RING_OEXT2_RX_CONFIG={   //  把缓存的信息抽出来，这部分只是规整数据，不会涉及后续更改，最好设置为常量
    .buffer = rx_buf,                                           //  缓存地址
    .size = sizeof(rx_buf[0]),                                  //  缓存单个元素的大小
    .max = sizeof(rx_buf)/sizeof(rx_buf[0]),        //  缓存元素的个数，最少是2个
};
static MIDDLE_RING_HANDLE_typedefstruct RING_OEXT2_RX_handle={         //  环形队列的句柄，实际使用的句柄      
    .config = &RING_OEXT2_RX_CONFIG,   //  每个句柄保证缓存配置的唯一性
};

static void OEXT2_RX_Callback(uint8_t * da, size_t len)
{
    for(size_t i=0; i<len; i++){
        if(MIDDLE_RING_In(&RING_OEXT2_RX_handle, &da[i])!=true){
            return;
        }
    }
}

static inline uint16_t get_sum(uint8_t *da, uint8_t len)
{
    uint16_t sum=0;
    for(size_t i=0; i<len; i++){
        sum+=da[i];
    }
    return sum;
}

static inline uint8_t get_adc(uint16_t ref, uint16_t in_up, uint16_t in_down)
{
    if(ref<0xe00){
        return 0x80;
    }else if(ref<in_up){
        return 0x80;
    }else if(ref<in_down){
        return 0x80;
    }else{
        static const float dead = 0.1;
        static const float max = 5;
        static const float max_up = 5+max;
        static const float max_down = 5-dead;
        
        float up = 5.0*in_up/ref;
        float down = 5.0*in_down/ref;
        
        if(((up+down)>max_down) && ((up+down)<max_up)){
            float temp = up-down;
            if(temp>dead){
                if(temp>(max*0.8-dead)){
                    return 0xFF;
                }else{
                    return 0x80+0x7F*(temp-dead)/(max*0.8-dead*2);
                }
            }else if(temp<(0-dead)){
                if(temp<(-1*(max*0.8-dead))){
                    return 0;
                }else{
                    return 0x80+0x80*(temp+dead)/(max*0.8-dead*2);
                }
            }else{
                return 0x80;
            }
        }else{
            return 0x80;
        }
    }
}

static void OEXT2_task_fun(ULONG thread_input)
{
    APP_OEXT2_DATA_typedefstruct task;
    
    struct{
        uint8_t buf[256];
        uint32_t tick;
    }tx;
        
    uint32_t rx_tick;
    
    APP_CAN1_DATA_typedefstruct can1;
    APP_RS4852_DATA_typedefstruct rs4852;
    
    
    ( void ) thread_input ;

    APP_OEXT2_EVENT_WRITE ( APP_CONTROL_STATE_start ) ;
    memset ( &task , 0 , sizeof ( APP_OEXT2_DATA_typedefstruct ) ) ;
    APP_OEXT2_WRITE_DATA ( &task ) ;

    MIDDLE_RING_Init(&RING_OEXT2_RX_handle);
    HARDWARE_OEXT2_FUN.Init(115200, OEXT2_RX_Callback) ;
    
    APP_OEXT2_EVENT_WRITE ( APP_CONTROL_STATE_init ) ;

    APP_OEXT2_EVENT_WRITE ( APP_CONTROL_STATE_run ) ;
    
    rx_tick = tx_time_get();
    memset(tx.buf, 0, sizeof(tx.buf));
    
    for (; ;)
    {
        //  从环形缓冲区内读取数据
        do{
            const static uint8_t Packet_Header[]={0x5A, 0xA5};
            const static uint8_t Packet_Trailer[]={0x55, 0xAA};
            uint8_t rx_buf[256];
            const static size_t packetSize = sizeof(rx_buf);
            
            size_t count;
            enum{
                rx_check_err_no,
                rx_check_err_read,
                rx_check_err_data,
            }rx_check_err_code;
            
            rx_data_check:
            
            //  包头检测
            rx_check_err_code=rx_check_err_no;
            for(count=0; count<(sizeof(Packet_Header)); count++){
                if(!MIDDLE_RING_Read(&RING_OEXT2_RX_handle, count, &rx_buf[count])){
                    rx_check_err_code=rx_check_err_read;
                    break;
                }else{
                    rx_tick = tx_time_get();
                }
                if(rx_buf[count]!=Packet_Header[count]){
                    rx_check_err_code=rx_check_err_data;
                    break;
                }
            }
            
            //  错误判定
            if(rx_check_err_code==rx_check_err_no){
                if(MIDDLE_RING_Using(&RING_OEXT2_RX_handle)>=packetSize){
                    //  包尾检测
                    for(count=0; count<sizeof(Packet_Trailer); count++){
                        if(!MIDDLE_RING_Read(&RING_OEXT2_RX_handle, count, &rx_buf[count+packetSize-sizeof(Packet_Trailer)])){
                            //  取出失败，重新寻找包头
                            MIDDLE_RING_Remove(&RING_OEXT2_RX_handle, sizeof(Packet_Header));
                            goto rx_data_check;
                        }
                        if(rx_buf[count+packetSize-sizeof(Packet_Trailer)]!=Packet_Header[count]){
                            //  校验失败，重新寻找包头
                            MIDDLE_RING_Remove(&RING_OEXT2_RX_handle, sizeof(Packet_Header));
                            goto rx_data_check;
                        }
                    }
                    
                    //  取出其它所有数据
                    for(count=sizeof(Packet_Header); count<(packetSize-sizeof(Packet_Trailer)); count++){
                        MIDDLE_RING_Read(&RING_OEXT2_RX_handle, count, &rx_buf[count]);
                    }
                    
                    //  和校验
                    if(get_sum(rx_buf, packetSize-sizeof(Packet_Trailer)-2)==(rx_buf[packetSize-sizeof(Packet_Trailer)-2] + (rx_buf[packetSize-sizeof(Packet_Trailer)-1]*256))){
                        //  和校验正确，这一包正确接收
                        task.last_tick=tx_time_get();
                        
                        task.long_connect = 1;
                        
                        memcpy(task.buf, rx_buf, sizeof(task.buf));
                        APP_OEXT2_WRITE_DATA(&task);
                        MIDDLE_RING_Remove(&RING_OEXT2_RX_handle, packetSize);
                        goto rx_data_check;
                    }else{
                        //  和校验错误，包头作废，重新找包头
                        MIDDLE_RING_Remove(&RING_OEXT2_RX_handle, sizeof(Packet_Header));
                        goto rx_data_check;
                    }
                }
            }else if(rx_check_err_code==rx_check_err_data){
                //  包头不完全正确，去掉一个字节重新找包头
                MIDDLE_RING_Remove(&RING_OEXT2_RX_handle, 1);
                goto rx_data_check;
            }
        }while(0);
        
        if((tx_time_get()-rx_tick)>5000){
            rx_tick=tx_time_get();
            HARDWARE_OEXT2_FUN.Init(115200, OEXT2_RX_Callback) ;
        }
        
        if((tx_time_get()-tx.tick)>=100){
            tx.tick=tx_time_get();
            APP_READ_DATA(&APP_HANDLE_CAN1, &can1);
            APP_READ_DATA(&APP_HANDLE_RS4852, &rs4852);
            
            if( (can1.long_connect==0)
            ||  ((tx_time_get()-can1.last_tick)>500)){
                memset(&can1, 0, sizeof(can1));
            }
            
            if( (rs4852.long_connect==0)
            ||  ((tx_time_get()-rs4852.last_tick)>500)){
                memset(&rs4852, 0, sizeof(rs4852));
            }
            
            
            tx.buf[0 ]=0x5A;
            tx.buf[1 ]=0xA5;
            
            //  透传CAN报文
            memcpy(&(tx.buf[2 ]), can1._0x18FFC029, 8);
            memcpy(&(tx.buf[10]), can1._0x18FFC129, 8);
            memcpy(&(tx.buf[18]), can1._0x18FFC229, 8);
            memcpy(&(tx.buf[26]), can1._0x18FFC329, 8);
            memcpy(&(tx.buf[34]), can1._0x18FFC429, 8);
            memcpy(&(tx.buf[42]), can1._0x10F61082, 8);
            memcpy(&(tx.buf[50]), can1._0x18F60094, 8);
            
            //  CAN操纵杆
            tx.buf[58] = can1.z_x;
            tx.buf[59] = can1.z_y;
            tx.buf[60] = can1.z_key;
            tx.buf[61] = can1.z_key>>8;
            
            tx.buf[62] = can1.y_x;
            tx.buf[63] = can1.y_y;
            tx.buf[64] = can1.y_key;
            tx.buf[65] = can1.y_key>>8;
            
            //  脚踏
            tx.buf[66] = get_adc(rs4852.ADC_IN_ref, rs4852.ADC_IN_1, rs4852.ADC_IN_2);
            tx.buf[67] = get_adc(rs4852.ADC_IN_ref, rs4852.ADC_IN_3, rs4852.ADC_IN_4);
            tx.buf[68] = rs4852.KEY;
            
            do{
                uint16_t temp = get_sum(tx.buf, sizeof(tx.buf)-4);
                tx.buf[sizeof(tx.buf)-4] = temp;
                tx.buf[sizeof(tx.buf)-3] = temp/256;
            }while(0);
            tx.buf[sizeof(tx.buf)-2] = 0x55;
            tx.buf[sizeof(tx.buf)-1] = 0xAA;
            HARDWARE_OEXT2_FUN.Tx(tx.buf, sizeof(tx.buf));
        }
        
        tx_thread_sleep(5) ;
    }
}
