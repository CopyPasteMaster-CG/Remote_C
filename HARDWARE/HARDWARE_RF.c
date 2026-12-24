
#include "HARDWARE_RF.h"

#include "HARDWARE.h"
#include "string.h"

#include "HARDWARE_SX127x.h"
#include "HARDWARE_SI443x.h"

//  设备函数表，有多少种无线模块，就有多少个设备函数表指针。新增的无线模块要放到这个里面
static const struct{
    HARDWARE_RF_MODE_Typedefenum rf_mode;                           //  无线模块类型
    HARDWARE_RF_DEVICE_FUN_Typedefstruct const * const device_fun;  //  无线模块驱动函数
}device_handle[]={
    {RF_MODE_SX1278, &HARDWARE_SX127x_device},
    {RF_MODE_SI4432, &HARDWARE_SI443x_device},
};

//////////////////////////////////////////////////////////////////////////////////////
//  端口定义，按照原理图中的网络标号定义
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_CE =
{
    .pin = RF_CE_Pin,
    .port = RF_CE_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_SCK =
{
    .pin = RF_SCK_Pin,
    .port = RF_SCK_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_MISO =
{
    .pin = RF_MISO_Pin,
    .port = RF_MISO_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_RX =
{
    .pin = RF_RX_Pin,
    .port = RF_RX_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_CSN =
{
    .pin = RF_CSN_Pin,
    .port = RF_CSN_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_MOSI =
{
    .pin = RF_MOSI_Pin,
    .port = RF_MOSI_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_IRQ =
{
    .pin = RF_IRQ_Pin,
    .port = RF_IRQ_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_TX =
{
    .pin = RF_TX_Pin,
    .port = RF_TX_GPIO_Port,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RF_IO =
{
    .pin = RF_IO_Pin,
    .port = RF_IO_GPIO_Port,
} ;

static inline void RF_ALL_GPIO_DeInit(void)
{
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_CE);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_SCK);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_MISO);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_RX);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_CSN);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_MOSI);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_IRQ);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_TX);
    HARDWARE_FUN_GPIO.DeInit(&GPIO_RF_IO);
}

/****************************** BEFIN ********************************
**
**@Name       : FUN_RF_Init
**@Brief      : 按照句柄中的参数，初始化无线模块
**@Param handle: 配置时使用的句柄
**@Return     : 是否配置成功
**@Author     : @DongQingJun
**@Data	      : 2025-12-16
******************************** END *********************************/
static bool FUN_RF_Init(HARDWARE_RF_Handle_typedefstruct * handle)
{
    const uint16_t check_cnt_max = 10;  //  最大尝试次数
    
    if((handle->RF_MODE<0)||(handle->RF_MODE>RF_MODE_AUTO)){
        return false;
    }
    
    if(handle->delay_ms == NULL){
        handle->delay_ms = HAL_Delay;
    }
    
    //  判定模块是否连接正常
    if(handle->RF_MODE == RF_MODE_AUTO){
        for(uint16_t i=0; i<check_cnt_max; i++){
            for(int16_t j=sizeof(device_handle)/sizeof(device_handle[0])-1; j>=0; j--){
                handle->delay_ms(2);
                device_handle[j].device_fun->IO_Init(handle);
                if(device_handle[j].device_fun->Check_Connect(handle)){
                    handle->RF_MODE = j;
                    goto check_OK;
                }
                device_handle[j].device_fun->IO_DeInit(handle);
            }
        }
    }else{
        for(uint16_t i=0; i<check_cnt_max; i++){
            device_handle[handle->RF_MODE].device_fun->IO_Init(handle);
            if(device_handle[handle->RF_MODE].device_fun->Check_Connect(handle)){
                goto check_OK;
            }
        }
    }
    return false;   //  未检测到无线模块，会顺序执行到此处，直接退出
    check_OK:       //  检测到无线模块，会通过goto跳转到此处，然后向下执行
    
    //  模块连接检测通过，开始配置无线模块
    device_handle[handle->RF_MODE].device_fun->Config_Init(handle, NULL);
    
    return true;    //  所有流程都能跑通
}



/****************************** BEFIN ********************************
**
**@Name       : FUN_RF_Init
**@Brief      : 按照句柄中的参数，初始化无线模块
**@Param handle: 配置时使用的句柄
**@Return     : 是否配置成功
**@Author     : @DongQingJun
**@Data	      : 2025-12-16
******************************** END *********************************/
static bool FUN_RF_DeInit(HARDWARE_RF_Handle_typedefstruct * handle)
{
    static const uint16_t check_cnt_max = 10;  //  最大尝试次数
    bool config_ok = false;
    HARDWARE_RF_Handle_typedefstruct this_handle;
    handle = &this_handle;
    
    handle->delay_ms = HAL_Delay;
    
    //  判定模块是否连接正常
    for(uint16_t i=0; i<check_cnt_max; i++){
        RF_ALL_GPIO_DeInit();
        for(int16_t j=sizeof(device_handle)/sizeof(device_handle[0])-1; j>=0; j--){
            handle->delay_ms(2);
            device_handle[j].device_fun->IO_Init(handle);
            if(device_handle[j].device_fun->Check_Connect(handle)){
                handle->RF_MODE = j;
                config_ok = true;
                break ;
            }
            device_handle[j].device_fun->IO_DeInit(handle);
        }
    }
    if(config_ok){
        //  模块连接检测通过，开始配置无线模块
        device_handle[handle->RF_MODE].device_fun->Config_DeInit(handle);
        device_handle[handle->RF_MODE].device_fun->IO_DeInit(handle);
    }else{
        RF_ALL_GPIO_DeInit();
    }
    
    return true;    //  所有流程都能跑通
}





/****************************** BEFIN ********************************
**
**@Name       : FUN_RF_Tx
**@Brief      : 无线数据发送
**@Param handle: [输入/出]  
**@Return     : None
**@Author     : @DongQingJun
**@Data	      : 2025-12-16
******************************** END *********************************/
static bool FUN_RF_Tx(HARDWARE_RF_Handle_typedefstruct * handle)
{
    return device_handle[handle->RF_MODE].device_fun->Tx(handle);
}
static bool FUN_RF_Rx(HARDWARE_RF_Handle_typedefstruct * handle)
{
    return device_handle[handle->RF_MODE].device_fun->Rx(handle);
}
static bool FUN_RF_Find(HARDWARE_RF_Handle_typedefstruct * handle)
{
    if(handle==NULL){
        return 0;
    }
    if(handle->RF_MODE>=RF_MODE_AUTO){
        return 0;
    }
    if(device_handle[handle->RF_MODE].device_fun == NULL){
        return 0;
    }
    return device_handle[handle->RF_MODE].device_fun->Check_Connect(handle);
}

HARDWARE_RF_FUN_typestruct const HARDWARE_RF_FUN =
{
    .DeInit = FUN_RF_DeInit,
    .Init = FUN_RF_Init,
    .Tx = FUN_RF_Tx,
    .Rx = FUN_RF_Rx,
    .Find = FUN_RF_Find,
} ;
