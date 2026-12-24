
#include "HARDWARE_SX127x.h"

#include "HARDWARE.h"
#include "string.h"

//////////////////////////////////////////////////////////////////////////////////////
//  用到的外设
extern SPI_HandleTypeDef hspi2 ;
static SPI_HandleTypeDef *const handle_spi = &hspi2 ;
static SPI_TypeDef *const regs_spi = SPI2 ;

//  端口定义，SX127x的端口定义，按照127X芯片的引脚定义
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_MOSI =
{
    .mode = HARDWARE_GPIO_MODE_AF_PP,
    .option = 0,
    .pin = RF_MOSI_Pin,
    .port = RF_MOSI_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_MISO =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = RF_MISO_Pin,
    .port = RF_MISO_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_SCK =
{
    .mode = HARDWARE_GPIO_MODE_AF_PP,
    .option = 0,
    .pin = RF_SCK_Pin,
    .port = RF_SCK_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_NSS =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_CSN_Pin,
    .port = RF_CSN_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_RESET =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_CE_Pin,
    .port = RF_CE_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static void RX_SX127x_IO_DIO_IRQ_CALLBACK(void);
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_DIO0 =
{
    .mode = HARDWARE_GPIO_MODE_IT_RISING,
    .option = 0,
    .pin = RF_IRQ_Pin,
    .port = RF_IRQ_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
    .irq_callback = RX_SX127x_IO_DIO_IRQ_CALLBACK,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_DIO1 =
{
    .mode = HARDWARE_GPIO_MODE_IT_RISING,
    .option = 0,
    .pin = RF_IO_Pin,
    .port = RF_IO_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
    .irq_callback = RX_SX127x_IO_DIO_IRQ_CALLBACK,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_TX =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_TX_Pin,
    .port = RF_TX_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SX127x_IO_RX =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_RX_Pin,
    .port = RF_RX_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;


static inline void SX127x_IO_IRQ_Enable(void)
{
    HARDWARE_FUN_GPIO.EnableIRQ(&RF_SX127x_IO_DIO0);
    HARDWARE_FUN_GPIO.EnableIRQ(&RF_SX127x_IO_DIO1);
}

static inline void SX127x_IO_IRQ_Disable(void)
{
    HARDWARE_FUN_GPIO.DisableIRQ(&RF_SX127x_IO_DIO0);
    HARDWARE_FUN_GPIO.DisableIRQ(&RF_SX127x_IO_DIO1);
}


static void RF_SX127x_IO_SPI_MspInit(SPI_HandleTypeDef * spiHandle)
{
    ( void ) spiHandle ;
    
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_MOSI) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_MISO) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_SCK) ;

    __HAL_RCC_SPI2_CLK_ENABLE() ;

    HAL_NVIC_SetPriority(SPI2_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(SPI2_IRQn) ;
}
static void RF_SX127x_IO_SPI_Init(HARDWARE_RF_Handle_typedefstruct *handle)
{
    //  SX127x,SPI总线，最高10MHz
    handle_spi->Instance = regs_spi;
    handle_spi->Init.Mode = SPI_MODE_MASTER;
    handle_spi->Init.Direction = SPI_DIRECTION_2LINES;
    handle_spi->Init.DataSize = SPI_DATASIZE_8BIT;
    handle_spi->Init.CLKPolarity = SPI_POLARITY_LOW;
    handle_spi->Init.CLKPhase = SPI_PHASE_1EDGE;
    handle_spi->Init.NSS = SPI_NSS_SOFT;
    handle_spi->Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
    handle_spi->Init.FirstBit = SPI_FIRSTBIT_MSB;
    handle_spi->Init.TIMode = SPI_TIMODE_DISABLE;
    handle_spi->Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    handle_spi->Init.CRCPolynomial = 10;
    HAL_SPI_RegisterCallback(handle_spi, HAL_SPI_MSPINIT_CB_ID, RF_SX127x_IO_SPI_MspInit);
    if (HAL_SPI_Init(handle_spi) != HAL_OK)
    {
        Error_Handler() ;
    }
    (void)handle;
}

static void RF_SX127x_IO_SPI_MspDeInit(SPI_HandleTypeDef * spiHandle)
{
    ( void ) spiHandle ;
    
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_MOSI) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_MISO) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_SCK) ;

    __HAL_RCC_SPI2_CLK_DISABLE();

    HAL_NVIC_DisableIRQ(SPI2_IRQn);
}
static void RF_SX127x_IO_SPI_DeInit(HARDWARE_RF_Handle_typedefstruct *handle)
{
    //  SX127x,SPI总线，最高10MHz
    handle_spi->Instance = regs_spi;
    HAL_SPI_RegisterCallback(handle_spi, HAL_SPI_MSPDEINIT_CB_ID, RF_SX127x_IO_SPI_MspDeInit);
    if (HAL_SPI_DeInit(handle_spi) != HAL_OK)
    {
        Error_Handler() ;
    }
    (void)handle;
}


static void HARDWARE_SX127x_IO_DeInit(HARDWARE_RF_Handle_typedefstruct *handle)
{
    RF_SX127x_IO_SPI_DeInit(handle) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_NSS) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_DIO0) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_DIO1) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_RESET) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_TX) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_RX) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_SCK) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_MISO) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SX127x_IO_MOSI) ;
    SX127x_IO_IRQ_Disable();
    (void)handle;
}

static void HARDWARE_SX127x_IO_Init(HARDWARE_RF_Handle_typedefstruct *handle)
{
    HARDWARE_SX127x_IO_DeInit(handle);
    
    RF_SX127x_IO_SPI_Init(handle) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_NSS) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_DIO0) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_DIO1) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_RESET) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_TX) ;
    HARDWARE_FUN_GPIO.Init(&RF_SX127x_IO_RX) ;
    
    HARDWARE_FUN_GPIO.Set(&RF_SX127x_IO_NSS);
    
    //  产生复位信号
    HARDWARE_FUN_GPIO.Reset(&RF_SX127x_IO_RESET);
    handle->delay_ms(2);
    HARDWARE_FUN_GPIO.Set(&RF_SX127x_IO_RESET);
    handle->delay_ms(7);
    (void)handle;
}




/****************************** BEFIN ********************************
**
**@Name       : SX127x_IO_SPI_READ_REG
**@Brief      : None
**@Param addr: 要读取的寄存器地址  
**@Return     : 寄存器的值
**@Author     : @DongQingJun
**@Data	      : 2025-12-11
******************************** END *********************************/
static uint8_t SX127x_IO_SPI_READ_REG(uint8_t addr)
{
    uint8_t buf[2];
    buf[0] = (addr&0x7F) | 0x00;
    buf[1] = 0;
    HARDWARE_FUN_GPIO.Reset(&RF_SX127x_IO_NSS);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, sizeof(buf), 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SX127x_IO_NSS);
    return buf[1];
}

/****************************** BEFIN ********************************
**
**@Name       : SX127x_IO_SPI_WRITE_REG
**@Brief      : None
**@Param addr: 寄存器地址
**			 data: 待写入的寄存器数据  
**@Return     : None
**@Author     : @DongQingJun
**@Data	      : 2025-12-11
******************************** END *********************************/
static void SX127x_IO_SPI_WRITE_REG(uint8_t addr, uint8_t data)
{
    uint8_t buf[2];
    buf[0] = (addr&0x7F) | 0x80;
    buf[1] = data;
    HARDWARE_FUN_GPIO.Reset(&RF_SX127x_IO_NSS);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, sizeof(buf), 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SX127x_IO_NSS);
}

static void SX127x_IO_SPI_TX_RX_MORE(uint8_t *buf, uint8_t len)
{
    HARDWARE_FUN_GPIO.Reset(&RF_SX127x_IO_NSS);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, len, 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SX127x_IO_NSS);
}



//  SX1278的寄存器
static const uint8_t REG_SX127x_Fifo                =   0x00;
static const uint8_t REG_SX127x_OpMode              =   0x01;
static const uint8_t REG_SX127x_FrMsb               =   0x06;
static const uint8_t REG_SX127x_FrMid               =   0x07;
static const uint8_t REG_SX127x_FrLsb               =   0x08;
static const uint8_t REG_SX127x_PaConfig            =   0x09;
static const uint8_t REG_SX127x_PaRamp              =   0x0A;
static const uint8_t REG_SX127x_Ocp                 =   0x0B;
static const uint8_t REG_SX127x_Lna                 =   0x0C;
static const uint8_t REG_SX127x_FifoAddrPtr         =   0x0D;
static const uint8_t REG_SX127x_FifoTxBaseAddr      =   0x0E;
static const uint8_t REG_SX127x_FifoRxBaseAddr      =   0x0F;
static const uint8_t REG_SX127x_FifoRxCurrentAddr   =   0x10;
static const uint8_t REG_SX127x_IrqFlagsMask        =   0x11;
static const uint8_t REG_SX127x_IrqFlags            =   0x12;
static const uint8_t REG_SX127x_RxNbBytes           =   0x13;
static const uint8_t REG_SX127x_RxHeaderCntValueMsb =   0x14;
static const uint8_t REG_SX127x_RxHeaderCntValueLsb =   0x15;
static const uint8_t REG_SX127x_RxPacketCntValueMsb =   0x16;
static const uint8_t REG_SX127x_RxPacketCntValueLsb =   0x17;
static const uint8_t REG_SX127x_ModemStat           =   0x18;
static const uint8_t REG_SX127x_PktSnrValue         =   0x19;
static const uint8_t REG_SX127x_PktRssiValue        =   0x1A;
static const uint8_t REG_SX127x_RssiValue           =   0x1B;
static const uint8_t REG_SX127x_HopChannel          =   0x1C;
static const uint8_t REG_SX127x_ModemConfig1        =   0x1D;
static const uint8_t REG_SX127x_ModemConfig2        =   0x1E;
static const uint8_t REG_SX127x_SymbTimeoutLsb      =   0x1F;
static const uint8_t REG_SX127x_PreambleMsb         =   0x20;
static const uint8_t REG_SX127x_PreambleLsb         =   0x21;
static const uint8_t REG_SX127x_PayloadLength       =   0x22;
static const uint8_t REG_SX127x_MaxPayloadLength    =   0x23;
static const uint8_t REG_SX127x_HopPeriod           =   0x24;
static const uint8_t REG_SX127x_FifoRxByteAddr      =   0x25;
static const uint8_t REG_SX127x_ModemConfig3        =   0x26;
static const uint8_t REG_SX127x_DioMapping1         =   0x40;
static const uint8_t REG_SX127x_DioMapping2         =   0x41;
static const uint8_t REG_SX127x_Version             =   0x42;
static const uint8_t REG_SX127x_Tcxo                =   0x4B;
static const uint8_t REG_SX127x_PaDac               =   0x4D;
static const uint8_t REG_SX127x_FormerTemp          =   0x5B;
static const uint8_t REG_SX127x_AgcRef              =   0x61;
static const uint8_t REG_SX127x_AgcThresh1          =   0x62;
static const uint8_t REG_SX127x_AgcThresh2          =   0x63;
static const uint8_t REG_SX127x_AgcThresh3          =   0x64;
static const uint8_t REG_SX127x_Pll                 =   0x70;

static void MAKE_REG_CONST_WARING(void)
{
    ( void ) REG_SX127x_Fifo                ;
    ( void ) REG_SX127x_OpMode              ;
    ( void ) REG_SX127x_FrMsb               ;
    ( void ) REG_SX127x_FrMid               ;
    ( void ) REG_SX127x_FrLsb               ;
    ( void ) REG_SX127x_PaConfig            ;
    ( void ) REG_SX127x_PaRamp              ;
    ( void ) REG_SX127x_Ocp                 ;
    ( void ) REG_SX127x_Lna                 ;
    ( void ) REG_SX127x_FifoAddrPtr         ;
    ( void ) REG_SX127x_FifoTxBaseAddr      ;
    ( void ) REG_SX127x_FifoRxBaseAddr      ;
    ( void ) REG_SX127x_FifoRxCurrentAddr   ;
    ( void ) REG_SX127x_IrqFlagsMask        ;
    ( void ) REG_SX127x_IrqFlags            ;
    ( void ) REG_SX127x_RxNbBytes           ;
    ( void ) REG_SX127x_RxHeaderCntValueMsb ;
    ( void ) REG_SX127x_RxHeaderCntValueLsb ;
    ( void ) REG_SX127x_RxPacketCntValueMsb ;
    ( void ) REG_SX127x_RxPacketCntValueLsb ;
    ( void ) REG_SX127x_ModemStat           ;
    ( void ) REG_SX127x_PktSnrValue         ;
    ( void ) REG_SX127x_PktRssiValue        ;
    ( void ) REG_SX127x_RssiValue           ;
    ( void ) REG_SX127x_HopChannel          ;
    ( void ) REG_SX127x_ModemConfig1        ;
    ( void ) REG_SX127x_ModemConfig2        ;
    ( void ) REG_SX127x_SymbTimeoutLsb      ;
    ( void ) REG_SX127x_PreambleMsb         ;
    ( void ) REG_SX127x_PreambleLsb         ;
    ( void ) REG_SX127x_PayloadLength       ;
    ( void ) REG_SX127x_MaxPayloadLength    ;
    ( void ) REG_SX127x_HopPeriod           ;
    ( void ) REG_SX127x_FifoRxByteAddr      ;
    ( void ) REG_SX127x_ModemConfig3        ;
    ( void ) REG_SX127x_DioMapping1         ;
    ( void ) REG_SX127x_DioMapping2         ;
    ( void ) REG_SX127x_Version             ;
    ( void ) REG_SX127x_Tcxo                ;
    ( void ) REG_SX127x_PaDac               ;
    ( void ) REG_SX127x_FormerTemp          ;
    ( void ) REG_SX127x_AgcRef              ;
    ( void ) REG_SX127x_AgcThresh1          ;
    ( void ) REG_SX127x_AgcThresh2          ;
    ( void ) REG_SX127x_AgcThresh3          ;
    ( void ) REG_SX127x_Pll                 ;
}

#include "stdbool.h"


static HARDWARE_RF_Handle_typedefstruct * current_handle=NULL;   //  使用的句柄指针

static void RX_SX127x_IO_DIO_IRQ_CALLBACK(void)
{
    volatile uint8_t flags = SX127x_IO_SPI_READ_REG(REG_SX127x_IrqFlags);
    if(flags){
        //  存在中断，进行中断处理
        SX127x_IO_SPI_WRITE_REG(REG_SX127x_IrqFlags, 0xFF); //  清除所有中断
        if(flags&0x01){
            //  CadDetected
        }
        
        if(flags&0x02){
            //  FhssChangeChannel
        }
        
        if(flags&0x04){
            //  CadDone
        }
        
        if(flags&0x08){
            //  TxDone
            SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x01);  //  待机
            if((current_handle!=NULL) && (current_handle->tx.done!=NULL)){
                current_handle->tx.done(current_handle);
            }
        }
        
        if(flags&0x10){
            //  ValidHeader
        }
        
        if(flags&0x20){
            //  PayloadCrcErro
        }
        
        if(flags&0x40){
            //  RxDone
            volatile uint8_t SX1278_RLEN = SX127x_IO_SPI_READ_REG(REG_SX127x_RxNbBytes);    //  本次收到的无线数据包长度
            volatile uint8_t CRCOn_Bit = SX127x_IO_SPI_READ_REG(REG_SX127x_ModemConfig2)&0x04;
            SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x01);  //  待机
            
            if(current_handle!=NULL){
                if((CRCOn_Bit==0) || ((flags&0x02)==0)){    //  未开启CRC校验，或则CRC校验通过，可以进行接收数据
                    if((current_handle->rx.len+current_handle->rx.key_len) == SX1278_RLEN){ //  接收到的数据长度正确
                        uint8_t buf[SX1278_RLEN+1];
                        
                        memset(buf, 0, sizeof(buf));
                        SX127x_IO_SPI_WRITE_REG(REG_SX127x_FifoAddrPtr, SX127x_IO_SPI_READ_REG(REG_SX127x_FifoRxBaseAddr));
                        buf[0] = 0x00;
                        SX127x_IO_SPI_TX_RX_MORE(buf, sizeof(buf));
                        if(memcmp(buf+1, current_handle->rx.key, current_handle->rx.key_len) == 0){
                            //  地址码校验通过，数据可以接收
                            current_handle->rx.heart++;
                            current_handle->rx.RSSI = SX127x_IO_SPI_READ_REG(REG_SX127x_PktRssiValue);
                            current_handle->rx.SNR = SX127x_IO_SPI_READ_REG(REG_SX127x_PktSnrValue);
                            memcpy(current_handle->rx.data, &(buf[current_handle->rx.key_len+1]), current_handle->rx.len);
                        }
                    }
                }
                if(current_handle->rx.done!=NULL){
                    current_handle->rx.done(current_handle);
                }
            }
        }
        
        if(flags&0x80){
            //  RxTimeout
        }
    }
}




static bool HARDWARE_SX127x_Check_Connect(HARDWARE_RF_Handle_typedefstruct *handle)
{
    static const uint8_t check_cnt_max = 10;   //  连续检测次数
    static const uint8_t ID = 0x12;            //  升特芯片的唯一ID
    
    for(uint8_t i=0; i<check_cnt_max; i++){
        if(SX127x_IO_SPI_READ_REG(REG_SX127x_Version) == ID){
            return true;
        }
    }
    (void)handle;
    return false;
}

static bool HARDWARE_SX127x_DeInit_config(HARDWARE_RF_Handle_typedefstruct *handle)
{
    //  初始化的配置
    uint8_t SX127x_Init_Config[][2]={
        {0x00, REG_SX127x_OpMode},          //  0   进入睡眠模式
    };
    
    for(uint32_t i=0; i<(sizeof(SX127x_Init_Config)/sizeof(SX127x_Init_Config[0])); i++){
        do{
            SX127x_IO_SPI_WRITE_REG(SX127x_Init_Config[i][1], SX127x_Init_Config[i][0]);
        }while(SX127x_IO_SPI_READ_REG(SX127x_Init_Config[i][1]) != SX127x_Init_Config[i][0]);
    }
    
    (void)handle;
    return true;
}

static bool HARDWARE_SX127x_Init_config(HARDWARE_RF_Handle_typedefstruct *handle , void const * InConfig)
{
    static const HARDWARE_RF_SX127x_CONFIG_typedefstruct default_config={
        .SF         =   7,
        .CR         =   2,
        .BW         =   9,
        .Preamble   =   7,
        .Header     =   1,
        .DE         =   1,
        .PL_CRC     =   1,
        .PA         =   20,
    };
    
    //  初始化的配置
    uint8_t SX127x_Init_Config[][2]={
        {0x00, REG_SX127x_OpMode},          //  0   进入睡眠模式  先切换为睡眠模式后，才能变更为lora模式
        {0x88, REG_SX127x_OpMode},          //  1   进入Lora模式
        {0x89, REG_SX127x_OpMode},          //  2   进入待机模式
        
        {0x00, REG_SX127x_PaDac},           //  3   输出功率，选择20dBm                        ，下面会生成，此处请零
        {0x00, REG_SX127x_PaConfig},        //  4   输出功率，选择20dBm                        ，下面会生成，此处请零
        {0xFF, REG_SX127x_IrqFlagsMask},    //  5   中断屏蔽，置1不会产生对应的中断
        {0x00, REG_SX127x_ModemConfig1},    //  6   设置带宽、编码率、报头                         ，下面会生成，此处请零
        {0x03, REG_SX127x_ModemConfig2},    //  7   设置扩频因子、模式、CRC、接收超时信息默认最大    ，下面会生成，此处请零
        {0xFF, REG_SX127x_SymbTimeoutLsb},  //  8   设置接收超时信息，默认最大
        {0x00, REG_SX127x_PreambleMsb},     //  9   前导码，下面会生成                           ，下面会生成，此处请零
        {0x00, REG_SX127x_PreambleLsb},     //  10
        {0x00, REG_SX127x_ModemConfig3},    //  11  配置 自动增益-默认值   低数据率优化            ，下面会生成，此处请零
    };
    HARDWARE_RF_SX127x_CONFIG_typedefstruct const * config;
    
    if(InConfig==NULL){
        config = &default_config;
    }else{
        config = InConfig;
    }
    
    //  功率
    if((config->PA>=2) && (config->PA<=17)){
        //  低功率版本
        SX127x_Init_Config[3][0] = 0x84;                //  不使用高功率模式
        SX127x_Init_Config[4][0] = 0x80+(config->PA-2); //  2 + OutputPower
    }else{
        //  未定义的值，全都认为是最大功率20dBm
        SX127x_Init_Config[3][0] = 0x87;
        SX127x_Init_Config[4][0] = 0x8F;
    }
    
    //  带宽
    do{
        static const uint8_t point = 6;
        static const uint8_t start_bit = 4;
        static const uint8_t len_bit = 4;
        static const int min = 0;
        static const int max = 9;
        static const int default_value = 9;
        int value = config->BW;
        
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;        
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    //  编码率
    do{
        static const uint8_t point = 6;
        static const uint8_t start_bit = 1;
        static const uint8_t len_bit = 3;
        static const int min = 1;
        static const int max = 4;
        static const int default_value = 1;
        int value = config->CR;
                
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;        
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    //  报头
    do{
        static const uint8_t point = 6;
        static const uint8_t start_bit = 0;
        static const uint8_t len_bit = 1;
        static const int min = 0;
        static const int max = 1;
        static const int default_value = 1;
        int value = config->Header;
                
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;        
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    //  扩频因子
    do{
        static const uint8_t point = 7;
        static const uint8_t start_bit = 4;
        static const uint8_t len_bit = 4;
        static const int min = 6;
        static const int max = 12;
        static const int default_value = 6;
        int value = config->SF;
        
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    //  CRC
    do{
        static const uint8_t point = 7;
        static const uint8_t start_bit = 2;
        static const uint8_t len_bit = 1;
        static const int min = 0;
        static const int max = 1;
        static const int default_value = 0;
        int value = config->PL_CRC;
        
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    //  前导码长度
    do{
        int value = config->PL_CRC;
        if(value>65535){
            value=6;
        }else if(value<6){
            value=6;
        }
        SX127x_Init_Config[9][0] = value>>8;
        SX127x_Init_Config[10][0] = value;
    }while(0);
    
    //  低数据速率优化
    do{
        static const uint8_t point = 11;
        static const uint8_t start_bit = 3;
        static const uint8_t len_bit = 1;
        static const int min = 0;
        static const int max = 1;
        static const int default_value = 0;
        int value = config->DE;
        
        static const uint8_t mask = (0xFF>>(8-len_bit))<<start_bit;
        if(value>max){
            value = default_value;
        }else if(value<min){
            value = default_value;
        }
        SX127x_Init_Config[point][0] &= (~mask);
        SX127x_Init_Config[point][0] |= value<<start_bit;
    }while(0);
    
    for(uint32_t i=0; i<(sizeof(SX127x_Init_Config)/sizeof(SX127x_Init_Config[0])); i++){
        do{
            SX127x_IO_SPI_WRITE_REG(SX127x_Init_Config[i][1], SX127x_Init_Config[i][0]);
        }while(SX127x_IO_SPI_READ_REG(SX127x_Init_Config[i][1]) != SX127x_Init_Config[i][0]);
    }
    
    MAKE_REG_CONST_WARING();
    (void) handle;
    return true;
}

static bool HARDWARE_SX127x_Rx_Data(HARDWARE_RF_Handle_typedefstruct *handle)
{
    if(handle->rx.begin(handle)==false){
        return false;
    }
    
    //  1、把无线模块设置为待机模式
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x01);
    
    //  2、设置无线模块的载波频率
    do{
        uint32_t fre_buf = handle->rx.fre*0.016384; //  0.016384,公式推出来的数值，见手册Frf相关
        uint8_t data[]={0x80|REG_SX127x_FrMsb, fre_buf>>16, fre_buf>>8, fre_buf};
        SX127x_IO_SPI_TX_RX_MORE(data, 4);
    }while(0);
    
    //  3、跳频配置
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_HopChannel, 0);  //  禁用跳频
    
    //  4、设置负载长度
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_PayloadLength, handle->rx.len + handle->rx.key_len);  //  接收字节的数量
    
    //  5、中断
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_IrqFlagsMask, 0xBF); //  启用接收完成中断
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_IrqFlags, 0xFF);     //  清空中断状态
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_DioMapping1, 0x00);  //  把接收中断，映射到DIO0引脚上
    
    //  6、FIFO
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_FifoRxBaseAddr, 0);  //  将接收数据的缓存的起始位置设置为FIFO的0号寄存器
    
    //  7、启动接收
    current_handle = handle;
    SX127x_IO_IRQ_Enable();
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x05);
    return true;
}

static bool HARDWARE_SX127x_Tx_Data(HARDWARE_RF_Handle_typedefstruct *handle)
{
    if(handle->tx.begin(handle)==false){
        return false;
    }
    
    //  1、把无线模块设置为待机模式
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x01);
    
    //  2、设置无线模块的载波频率
    do{
        uint32_t fre_buf = handle->tx.fre*0.016384; //  0.016384,公式推出来的数值，见手册Frf相关
        uint8_t data[]={0x80|REG_SX127x_FrMsb, fre_buf>>16, fre_buf>>8, fre_buf};
        SX127x_IO_SPI_TX_RX_MORE(data, 4);
    }while(0);
    
    //  3、跳频配置
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_HopChannel, 0);  //  禁用跳频
    
    //  4、负载长度
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_PayloadLength, handle->tx.len + handle->tx.key_len);  //  发送字节的数量
    
    //  5、中断
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_IrqFlagsMask, 0xF7); //  启用发送完成中断
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_IrqFlags, 0xFF);     //  启用发送完成中断
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_DioMapping1, 0x40);  //  把接收中断，映射到DIO0引脚上
    
    //  6、FIFO
    do{
        uint8_t da[1 + handle->tx.key_len + handle->tx.len];
        
        da[0]=0x80|REG_SX127x_Fifo;
        memcpy(&da[1], handle->tx.key, handle->tx.key_len);
        memcpy(&da[1 + handle->tx.key_len], handle->tx.data, handle->tx.len);
        
        SX127x_IO_SPI_WRITE_REG(REG_SX127x_FifoAddrPtr, 0);     //  复位SPI在FIFO里的指针位置
        SX127x_IO_SPI_WRITE_REG(REG_SX127x_FifoTxBaseAddr, 0);  //  将发送缓存的起始位置设置为FIFO的0号寄存器
        SX127x_IO_SPI_TX_RX_MORE(da, sizeof(da));               //  结合复位操作，此处以fifo的0号寄存器作为起点，以此向FIFO写入数据
    }while(0);
    
    //  7、启动发送
    current_handle = handle;
    SX127x_IO_IRQ_Enable();
    SX127x_IO_SPI_WRITE_REG(REG_SX127x_OpMode, 0x88|0x03);
    return true;
}


HARDWARE_RF_DEVICE_FUN_Typedefstruct const HARDWARE_SX127x_device={
    .Check_Connect  =   HARDWARE_SX127x_Check_Connect,
    .Config_DeInit  =   HARDWARE_SX127x_DeInit_config,
    .Config_Init    =   HARDWARE_SX127x_Init_config,
    .IO_DeInit      =   HARDWARE_SX127x_IO_DeInit,
    .IO_Init        =   HARDWARE_SX127x_IO_Init,
    .Rx             =   HARDWARE_SX127x_Rx_Data,
    .Tx             =   HARDWARE_SX127x_Tx_Data,
};
