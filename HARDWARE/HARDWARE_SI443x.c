
#include "HARDWARE_SI443x.h"

#include "HARDWARE.h"
#include "string.h"

//////////////////////////////////////////////////////////////////////////////////////
//  用到的外设
extern SPI_HandleTypeDef hspi2 ;
static SPI_HandleTypeDef *const handle_spi = &hspi2 ;
static SPI_TypeDef *const regs_spi = SPI2 ;

//  端口定义，SI443x的端口定义，按照443X芯片的引脚定义
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_SDI =
{
    .mode = HARDWARE_GPIO_MODE_AF_PP,
    .option = 0,
    .pin = RF_MOSI_Pin,
    .port = RF_MOSI_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_SDO =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = RF_MISO_Pin,
    .port = RF_MISO_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_SCLK =
{
    .mode = HARDWARE_GPIO_MODE_AF_PP,
    .option = 0,
    .pin = RF_SCK_Pin,
    .port = RF_SCK_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_nSEL =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_CSN_Pin,
    .port = RF_CSN_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_SDN =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = RF_CE_Pin,
    .port = RF_CE_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static void RX_SI443x_IO_DIO_IRQ_CALLBACK(void);
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_nIRQ =
{
    .mode = HARDWARE_GPIO_MODE_IT_FALLING,
    .option = 0,
    .pin = RF_IRQ_Pin,
    .port = RF_IRQ_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_UP,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
    .irq_callback = RX_SI443x_IO_DIO_IRQ_CALLBACK,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_GPIO_2 =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = RF_IO_Pin,
    .port = RF_IO_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
    .irq_callback = RX_SI443x_IO_DIO_IRQ_CALLBACK,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_GPIO_0 =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = RF_TX_Pin,
    .port = RF_TX_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static HARDWARE_GPIO_INFO_typedefstruct const RF_SI443x_IO_GPIO_1 =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = RF_RX_Pin,
    .port = RF_RX_GPIO_Port,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
static inline void SI443x_IO_IRQ_Disable(void)
{
    HARDWARE_FUN_GPIO.DisableIRQ(&RF_SI443x_IO_nIRQ);
}
static inline void SI443x_IO_IRQ_Enable(void)
{
    HARDWARE_FUN_GPIO.EnableIRQ(&RF_SI443x_IO_nIRQ);
}
static void RF_SI443x_IO_SPI_MspInit(SPI_HandleTypeDef * spiHandle)
{
    ( void ) spiHandle ;
    
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_SDI) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_SDO) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_SCLK) ;

    __HAL_RCC_SPI2_CLK_ENABLE() ;

    HAL_NVIC_SetPriority(SPI2_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(SPI2_IRQn) ;
}
static void RF_SI443x_IO_SPI_Init(HARDWARE_RF_Handle_typedefstruct *handle)
{
    //  SI443x,SPI总线，最高10MHz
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
    HAL_SPI_RegisterCallback(handle_spi, HAL_SPI_MSPINIT_CB_ID, RF_SI443x_IO_SPI_MspInit);
    if (HAL_SPI_Init(handle_spi) != HAL_OK)
    {
        Error_Handler() ;
    }
    (void)handle;
}

static void RF_SI443x_IO_SPI_MspDeInit(SPI_HandleTypeDef * spiHandle)
{
    ( void ) spiHandle ;
    
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SDI) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SDO) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SCLK) ;

    __HAL_RCC_SPI2_CLK_DISABLE();

    HAL_NVIC_DisableIRQ(SPI2_IRQn);
}
static void RF_SI443x_IO_SPI_DeInit(HARDWARE_RF_Handle_typedefstruct *handle)
{
    //  SI443x,SPI总线，最高10MHz
    handle_spi->Instance = regs_spi;
    HAL_SPI_RegisterCallback(handle_spi, HAL_SPI_MSPDEINIT_CB_ID, RF_SI443x_IO_SPI_MspDeInit);
    if (HAL_SPI_DeInit(handle_spi) != HAL_OK)
    {
        Error_Handler() ;
    }
    (void)handle;
}


static void HARDWARE_SI443x_IO_DeInit(HARDWARE_RF_Handle_typedefstruct *handle)
{
    SI443x_IO_IRQ_Disable();
    RF_SI443x_IO_SPI_DeInit(handle) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_nSEL) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SDN) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_nIRQ) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_GPIO_0) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_GPIO_1) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_GPIO_2) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SDI) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SDO) ;
    HARDWARE_FUN_GPIO.DeInit(&RF_SI443x_IO_SCLK) ;
    (void)handle;
}

static void HARDWARE_SI443x_IO_Init(HARDWARE_RF_Handle_typedefstruct *handle)
{
    HARDWARE_SI443x_IO_DeInit(handle);
    
    RF_SI443x_IO_SPI_Init(handle) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_nSEL) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_SDN) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_nIRQ) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_GPIO_0) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_GPIO_1) ;
    HARDWARE_FUN_GPIO.Init(&RF_SI443x_IO_GPIO_2) ;
    
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_nSEL);
    
    //  产生复位信号
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_SDN);
    handle->delay_ms(2);
    HARDWARE_FUN_GPIO.Reset(&RF_SI443x_IO_SDN);
    handle->delay_ms(7);
    (void)handle;
}




/****************************** BEFIN ********************************
**
**@Name       : SI443x_IO_SPI_READ_REG
**@Brief      : None
**@Param addr: 要读取的寄存器地址  
**@Return     : 寄存器的值
**@Author     : @DongQingJun
**@Data	      : 2025-12-11
******************************** END *********************************/
static uint8_t SI443x_IO_SPI_READ_REG(uint8_t addr)
{
    uint8_t buf[2];
    buf[0] = (addr&0x7F) | 0x00;
    buf[1] = 0;
    HARDWARE_FUN_GPIO.Reset(&RF_SI443x_IO_nSEL);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, sizeof(buf), 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_nSEL);
    return buf[1];
}

/****************************** BEFIN ********************************
**
**@Name       : SI443x_IO_SPI_WRITE_REG
**@Brief      : None
**@Param addr: 寄存器地址
**			 data: 待写入的寄存器数据  
**@Return     : None
**@Author     : @DongQingJun
**@Data	      : 2025-12-11
******************************** END *********************************/
static void SI443x_IO_SPI_WRITE_REG(uint8_t addr, uint8_t data)
{
    uint8_t buf[2];
    buf[0] = (addr&0x7F) | 0x80;
    buf[1] = data;
    HARDWARE_FUN_GPIO.Reset(&RF_SI443x_IO_nSEL);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, sizeof(buf), 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_nSEL);
}

static void SI443x_IO_SPI_TX_RX_MORE(uint8_t *buf, uint8_t len)
{
    HARDWARE_FUN_GPIO.Reset(&RF_SI443x_IO_nSEL);
    HAL_SPI_TransmitReceive(handle_spi, buf, buf, len, 0xFFFF);
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_nSEL);
}





//  SI443x的寄存器
static const uint8_t REG_SI443x_DeviceType                              =   0x00;
static const uint8_t REG_SI443x_DeviceVersion                           =   0x01;
static const uint8_t REG_SI443x_DeviceStatus                            =   0x02;
static const uint8_t REG_SI443x_InterruptStatus1                        =   0x03;
static const uint8_t REG_SI443x_InterruptStatus2                        =   0x04;
static const uint8_t REG_SI443x_InterruptEnable1                        =   0x05;
static const uint8_t REG_SI443x_InterruptEnable2                        =   0x06;
static const uint8_t REG_SI443x_OperatingFunctionControl1               =   0x07;
static const uint8_t REG_SI443x_OperatingFunctionControl2               =   0x08;
static const uint8_t REG_SI443x_CrystalOscillatorLoadCapacitance        =   0x09;
static const uint8_t REG_SI443x_MicrocontrollerOutputClock              =   0x0A;
static const uint8_t REG_SI443x_GPIO0Configuration                      =   0x0B;
static const uint8_t REG_SI443x_GPIO1Configuration                      =   0x0C;
static const uint8_t REG_SI443x_GPIO2Configuration                      =   0x0D;
static const uint8_t REG_SI443x_IOPortConfiguration                     =   0x0E;
static const uint8_t REG_SI443x_ADCConfiguration                        =   0x0F;
static const uint8_t REG_SI443x_ADCSensorAmplifierOffset                =   0x10;
static const uint8_t REG_SI443x_ADCValue                                =   0x11;
static const uint8_t REG_SI443x_TemperatureSensorControl                =   0x12;
static const uint8_t REG_SI443x_TemperatureValueOffset                  =   0x13;
static const uint8_t REG_SI443x_WakeUpTimerPeriod1                      =   0x14;
static const uint8_t REG_SI443x_WakeUpTimerPeriod2                      =   0x15;
static const uint8_t REG_SI443x_WakeUpTimerPeriod3                      =   0x16;
static const uint8_t REG_SI443x_WakeUpTimerValue1                       =   0x17;
static const uint8_t REG_SI443x_WakeUpTimerValue2                       =   0x18;
static const uint8_t REG_SI443x_LowDutyCycleModeDuration                =   0x19;
static const uint8_t REG_SI443x_LowBatteryDetectorThreshold             =   0x1A;
static const uint8_t REG_SI443x_BatteryVoltageLevel                     =   0x1B;
static const uint8_t REG_SI443x_IFFilterBandwidth                       =   0x1C;
static const uint8_t REG_SI443x_AFCLoopGearshiftOverride                =   0x1D;
static const uint8_t REG_SI443x_AFCTimingControl                        =   0x1E;
static const uint8_t REG_SI443x_ClockRecoveryGearshiftOverride          =   0x1F;
static const uint8_t REG_SI443x_ClockRecoveryOversamplingRatio          =   0x20;
static const uint8_t REG_SI443x_ClockRecoveryOffset2                    =   0x21;
static const uint8_t REG_SI443x_ClockRecoveryOffset1                    =   0x22;
static const uint8_t REG_SI443x_ClockRecoveryOffset0                    =   0x23;
static const uint8_t REG_SI443x_ClockRecoveryTimingLoopGain1            =   0x24;
static const uint8_t REG_SI443x_ClockRecoveryTimingLoopGain0            =   0x25;
static const uint8_t REG_SI443x_ReceivedSignalStrengthIndicator         =   0x26;
static const uint8_t REG_SI443x_RSSIThresholdforClearChannelIndicator   =   0x27;
static const uint8_t REG_SI443x_AntennaDiversityRegister1               =   0x28;
static const uint8_t REG_SI443x_AntennaDiversityRegister2               =   0x29;
static const uint8_t REG_SI443x_AFCLimiter                              =   0x2A;
static const uint8_t REG_SI443x_AFCCorrectionRead                       =   0x2B;
static const uint8_t REG_SI443x_OOKCounterValue1                        =   0x2C;
static const uint8_t REG_SI443x_OOKCounterValue2                        =   0x2D;
static const uint8_t REG_SI443x_SlicerPeakHold                          =   0x2F;
static const uint8_t REG_SI443x_DataAccessControl                       =   0x30;
static const uint8_t REG_SI443x_EzMACstatus                             =   0x31;
static const uint8_t REG_SI443x_HeaderControl1                          =   0x32;
static const uint8_t REG_SI443x_HeaderControl2                          =   0x33;
static const uint8_t REG_SI443x_PreambleLength                          =   0x34;
static const uint8_t REG_SI443x_PreambleDetectionControl                =   0x35;
static const uint8_t REG_SI443x_SyncWord3                               =   0x36;
static const uint8_t REG_SI443x_SyncWord2                               =   0x37;
static const uint8_t REG_SI443x_SyncWord1                               =   0x38;
static const uint8_t REG_SI443x_SyncWord0                               =   0x39;
static const uint8_t REG_SI443x_TransmitHeader3                         =   0x3A;
static const uint8_t REG_SI443x_TransmitHeader2                         =   0x3B;
static const uint8_t REG_SI443x_TransmitHeader1                         =   0x3C;
static const uint8_t REG_SI443x_TransmitHeader0                         =   0x3D;
static const uint8_t REG_SI443x_TransmitPacketLength                    =   0x3E;
static const uint8_t REG_SI443x_CheckHeader3                            =   0x3F;
static const uint8_t REG_SI443x_CheckHeader2                            =   0x40;
static const uint8_t REG_SI443x_CheckHeader1                            =   0x41;
static const uint8_t REG_SI443x_CheckHeader0                            =   0x42;
static const uint8_t REG_SI443x_HeaderEnable3                           =   0x43;
static const uint8_t REG_SI443x_HeaderEnable2                           =   0x44;
static const uint8_t REG_SI443x_HeaderEnable1                           =   0x45;
static const uint8_t REG_SI443x_HeaderEnable0                           =   0x46;
static const uint8_t REG_SI443x_ReceivedHeader3                         =   0x47;
static const uint8_t REG_SI443x_ReceivedHeader2                         =   0x48;
static const uint8_t REG_SI443x_ReceivedHeader1                         =   0x49;
static const uint8_t REG_SI443x_ReceivedHeader0                         =   0x4A;
static const uint8_t REG_SI443x_ReceivedPacketLength                    =   0x4B;
static const uint8_t REG_SI443x_ADC8Control                             =   0x4F;
static const uint8_t REG_SI443x_ChannelFilterCoefficientAddress         =   0x60;
static const uint8_t REG_SI443x_CrystalOscillatorControlTest            =   0x62;
static const uint8_t REG_SI443x_AGCOverride1                            =   0x69;
static const uint8_t REG_SI443x_TXPower                                 =   0x6D;
static const uint8_t REG_SI443x_TXDataRate1                             =   0x6E;
static const uint8_t REG_SI443x_TXDataRate0                             =   0x6F;
static const uint8_t REG_SI443x_ModulationModeControl1                  =   0x70;
static const uint8_t REG_SI443x_ModulationModeControl2                  =   0x71;
static const uint8_t REG_SI443x_FrequencyDeviation                      =   0x72;
static const uint8_t REG_SI443x_FrequencyOffset1                        =   0x73;
static const uint8_t REG_SI443x_FrequencyOffset2                        =   0x74;
static const uint8_t REG_SI443x_FrequencyBandSelect                     =   0x75;
static const uint8_t REG_SI443x_NominalCarrierFrequency1                =   0x76;
static const uint8_t REG_SI443x_NominalCarrierFrequency0                =   0x77;
static const uint8_t REG_SI443x_FrequencyHoppingChannelSelect           =   0x79;
static const uint8_t REG_SI443x_FrequencyHoppingStepSize                =   0x7A;
static const uint8_t REG_SI443x_TXFIFOControl1                          =   0x7C;
static const uint8_t REG_SI443x_TXFIFOControl2                          =   0x7D;
static const uint8_t REG_SI443x_RXFIFOControl                           =   0x7E;
static const uint8_t REG_SI443x_FIFOAccess                              =   0x7F;

static void MAKE_REG_CONST_WARING(void)
{
    ( void ) REG_SI443x_DeviceType                              ;
    ( void ) REG_SI443x_DeviceVersion                           ;
    ( void ) REG_SI443x_DeviceStatus                            ;
    ( void ) REG_SI443x_InterruptStatus1                        ;
    ( void ) REG_SI443x_InterruptStatus2                        ;
    ( void ) REG_SI443x_InterruptEnable1                        ;
    ( void ) REG_SI443x_InterruptEnable2                        ;
    ( void ) REG_SI443x_OperatingFunctionControl1               ;
    ( void ) REG_SI443x_OperatingFunctionControl2               ;
    ( void ) REG_SI443x_CrystalOscillatorLoadCapacitance        ;
    ( void ) REG_SI443x_MicrocontrollerOutputClock              ;
    ( void ) REG_SI443x_GPIO0Configuration                      ;
    ( void ) REG_SI443x_GPIO1Configuration                      ;
    ( void ) REG_SI443x_GPIO2Configuration                      ;
    ( void ) REG_SI443x_IOPortConfiguration                     ;
    ( void ) REG_SI443x_ADCConfiguration                        ;
    ( void ) REG_SI443x_ADCSensorAmplifierOffset                ;
    ( void ) REG_SI443x_ADCValue                                ;
    ( void ) REG_SI443x_TemperatureSensorControl                ;
    ( void ) REG_SI443x_TemperatureValueOffset                  ;
    ( void ) REG_SI443x_WakeUpTimerPeriod1                      ;
    ( void ) REG_SI443x_WakeUpTimerPeriod2                      ;
    ( void ) REG_SI443x_WakeUpTimerPeriod3                      ;
    ( void ) REG_SI443x_WakeUpTimerValue1                       ;
    ( void ) REG_SI443x_WakeUpTimerValue2                       ;
    ( void ) REG_SI443x_LowDutyCycleModeDuration                ;
    ( void ) REG_SI443x_LowBatteryDetectorThreshold             ;
    ( void ) REG_SI443x_BatteryVoltageLevel                     ;
    ( void ) REG_SI443x_IFFilterBandwidth                       ;
    ( void ) REG_SI443x_AFCLoopGearshiftOverride                ;
    ( void ) REG_SI443x_AFCTimingControl                        ;
    ( void ) REG_SI443x_ClockRecoveryGearshiftOverride          ;
    ( void ) REG_SI443x_ClockRecoveryOversamplingRatio          ;
    ( void ) REG_SI443x_ClockRecoveryOffset2                    ;
    ( void ) REG_SI443x_ClockRecoveryOffset1                    ;
    ( void ) REG_SI443x_ClockRecoveryOffset0                    ;
    ( void ) REG_SI443x_ClockRecoveryTimingLoopGain1            ;
    ( void ) REG_SI443x_ClockRecoveryTimingLoopGain0            ;
    ( void ) REG_SI443x_ReceivedSignalStrengthIndicator         ;
    ( void ) REG_SI443x_RSSIThresholdforClearChannelIndicator   ;
    ( void ) REG_SI443x_AntennaDiversityRegister1               ;
    ( void ) REG_SI443x_AntennaDiversityRegister2               ;
    ( void ) REG_SI443x_AFCLimiter                              ;
    ( void ) REG_SI443x_AFCCorrectionRead                       ;
    ( void ) REG_SI443x_OOKCounterValue1                        ;
    ( void ) REG_SI443x_OOKCounterValue2                        ;
    ( void ) REG_SI443x_SlicerPeakHold                          ;
    ( void ) REG_SI443x_DataAccessControl                       ;
    ( void ) REG_SI443x_EzMACstatus                             ;
    ( void ) REG_SI443x_HeaderControl1                          ;
    ( void ) REG_SI443x_HeaderControl2                          ;
    ( void ) REG_SI443x_PreambleLength                          ;
    ( void ) REG_SI443x_PreambleDetectionControl                ;
    ( void ) REG_SI443x_SyncWord3                               ;
    ( void ) REG_SI443x_SyncWord2                               ;
    ( void ) REG_SI443x_SyncWord1                               ;
    ( void ) REG_SI443x_SyncWord0                               ;
    ( void ) REG_SI443x_TransmitHeader3                         ;
    ( void ) REG_SI443x_TransmitHeader2                         ;
    ( void ) REG_SI443x_TransmitHeader1                         ;
    ( void ) REG_SI443x_TransmitHeader0                         ;
    ( void ) REG_SI443x_TransmitPacketLength                    ;
    ( void ) REG_SI443x_CheckHeader3                            ;
    ( void ) REG_SI443x_CheckHeader2                            ;
    ( void ) REG_SI443x_CheckHeader1                            ;
    ( void ) REG_SI443x_CheckHeader0                            ;
    ( void ) REG_SI443x_HeaderEnable3                           ;
    ( void ) REG_SI443x_HeaderEnable2                           ;
    ( void ) REG_SI443x_HeaderEnable1                           ;
    ( void ) REG_SI443x_HeaderEnable0                           ;
    ( void ) REG_SI443x_ReceivedHeader3                         ;
    ( void ) REG_SI443x_ReceivedHeader2                         ;
    ( void ) REG_SI443x_ReceivedHeader1                         ;
    ( void ) REG_SI443x_ReceivedHeader0                         ;
    ( void ) REG_SI443x_ReceivedPacketLength                    ;
    ( void ) REG_SI443x_ADC8Control                             ;
    ( void ) REG_SI443x_ChannelFilterCoefficientAddress         ;
    ( void ) REG_SI443x_CrystalOscillatorControlTest            ;
    ( void ) REG_SI443x_AGCOverride1                            ;
    ( void ) REG_SI443x_TXPower                                 ;
    ( void ) REG_SI443x_TXDataRate1                             ;
    ( void ) REG_SI443x_TXDataRate0                             ;
    ( void ) REG_SI443x_ModulationModeControl1                  ;
    ( void ) REG_SI443x_ModulationModeControl2                  ;
    ( void ) REG_SI443x_FrequencyDeviation                      ;
    ( void ) REG_SI443x_FrequencyOffset1                        ;
    ( void ) REG_SI443x_FrequencyOffset2                        ;
    ( void ) REG_SI443x_FrequencyBandSelect                     ;
    ( void ) REG_SI443x_NominalCarrierFrequency1                ;
    ( void ) REG_SI443x_NominalCarrierFrequency0                ;
    ( void ) REG_SI443x_FrequencyHoppingChannelSelect           ;
    ( void ) REG_SI443x_FrequencyHoppingStepSize                ;
    ( void ) REG_SI443x_TXFIFOControl1                          ;
    ( void ) REG_SI443x_TXFIFOControl2                          ;
    ( void ) REG_SI443x_RXFIFOControl                           ;
    ( void ) REG_SI443x_FIFOAccess                              ;
}

#include "stdbool.h"


static HARDWARE_RF_Handle_typedefstruct * current_handle=NULL;   //  使用的句柄指针

static void RX_SI443x_IO_DIO_IRQ_CALLBACK(void)
{
    volatile uint8_t flags_1 = SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus1);
    volatile uint8_t flags_2 = SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus2);
    
    static const uint8_t ifferr     = 0x80; //  FIFO下溢/上溢.当设置“1”发射或接收FIFO有上溢或下溢
    static const uint8_t itxffafull = 0x40; //  TX FIFO 几乎满. 当设置“1”TX FIFO遇到他几乎满的门限需要发射
    static const uint8_t itxffaem   = 0x20; //  TX FIFO 几乎空. 当设置“1”，TX FIFO几乎空并需要填充。
    static const uint8_t irxffafull = 0x10; //  RX FIFO 几乎满。当设置“1”, RX FIFO遇到几乎满的门限需要由单片机读走。
    static const uint8_t iext       = 0x08; //  外部中断. 当设置“1”一个中断发生其中一个GPIO‘s上，当设置“1”一个中断发生一个GPIO’s，如果它也是可编程，状态能在寄存器0Eh被检测查看GPIOx详细的配置选择
    static const uint8_t ipksent    = 0x04; //  包发送中断. 当设置“1”已经发射一个有效的包。
    static const uint8_t ipkvalid   = 0x02; //  接收到有效的包.当设置“1”已经接收到一个有效的包。
    static const uint8_t icrcerror  = 0x01; //  CRC 错误.当设置“1”循环冗余校验失败。
    
    static const uint8_t iswdet     = 0x80; //  侦测到同步字，当侦测到一个同步字这个位设置为“1”
    static const uint8_t ipreaval   = 0x40; //  侦测到有效引导码，当侦测到一个引导码这个位设置为“1”
    static const uint8_t ipreainval = 0x20; //  侦测到无效引导码，当引导码侦测失败这个位设置为“1”
    static const uint8_t irssi      = 0x10; //  RSSI. 当RSSI等级超过可编程门槛这个位置为“1”
    static const uint8_t iwut       = 0x08; //  定时唤醒. 可编程唤醒定时器溢出这个位设置为“1”
    static const uint8_t ilbd       = 0x04; //  电池欠电压侦测. 当侦测到一个电池欠压事件这个位设置为“1”，这个中断时间保存，那么如果它通过mask寄存器位没有使能并且在它使能后导。
    static const uint8_t ichiprdy   = 0x02; //  芯片预备(XTAL). 当已经侦测到一个芯片预备时间这个位设置为“1”.
    static const uint8_t ipor       = 0x01; //  上电复位(POR).当侦测一个上电复位在要求以上这个位设置为“1”
        
    
    
    
    if ( flags_1 & icrcerror ) {
    }
    
    if ( flags_1 & ipkvalid ) {
        if (current_handle!=NULL) {
            uint8_t rx_buf[current_handle->rx.len+1];
            memset(rx_buf,0,sizeof(rx_buf));
            rx_buf[0]=REG_SI443x_FIFOAccess;
            SI443x_IO_SPI_TX_RX_MORE(rx_buf, sizeof(rx_buf));
            current_handle->rx.heart++;
            memcpy(current_handle->rx.data, &rx_buf[1], current_handle->rx.len);
            
            if(current_handle->rx.done!=NULL){
                current_handle->rx.done(current_handle);
            }
        }
    }
    
    if ( flags_1 & ipksent ) {
        if ( (current_handle!=NULL) && (current_handle->tx.done!=NULL) ) {
            current_handle->tx.done(current_handle);
        }
    }
    
    if ( flags_1 & iext ) {
    }
    
    if ( flags_1 & irxffafull ) {
    }
    
    if ( flags_1 & itxffaem ) {
    }
    
    if ( flags_1 & itxffafull ) {
    }
    
    if ( flags_1 & ifferr ) {
    }
    
    if ( flags_2 & ipor ) {
    }
    
    if ( flags_2 & ichiprdy ) {
    }
    
    if ( flags_2 & ilbd ) {
    }
    
    if ( flags_2 & iwut ) {
    }
    
    if ( flags_2 & irssi ) {
    }
    
    if ( flags_2 & ipreainval ) {
    }
    
    if ( flags_2 & ipreaval ) {
        if (current_handle!=NULL) {
            //  接收到有效包头，读取一下RSSI
            current_handle->rx.RSSI = SI443x_IO_SPI_READ_REG(REG_SI443x_ReceivedSignalStrengthIndicator);
            current_handle->rx.SNR = 0;
        }
    }
    
    if ( flags_2 & iswdet ) {
    }
}




static bool HARDWARE_SI443x_Check_Connect(HARDWARE_RF_Handle_typedefstruct *handle)
{
    static const uint8_t check_cnt_max = 10;   //  连续检测次数
    static const uint8_t data = 0xF4;
    
    for(uint8_t i=0; i<check_cnt_max; i++){
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_GPIO2Configuration, data);
        handle->delay_ms(1);
        if(SI443x_IO_SPI_READ_REG(REG_SI443x_GPIO2Configuration) == data){
            return true;
        }
        handle->delay_ms(1);
    }
    (void)handle;
    return false;
}

static bool HARDWARE_SI443x_DeInit_config(HARDWARE_RF_Handle_typedefstruct *handle)
{
    HARDWARE_FUN_GPIO.Set(&RF_SI443x_IO_SDN);
    (void)handle;
    return true;
}

static bool HARDWARE_SI443x_Init_config(HARDWARE_RF_Handle_typedefstruct *handle , void const * InConfig)
{
    static const HARDWARE_RF_SI443x_CONFIG_typedefstruct default_config={
        .AirBauds = 57600,
        .pwr = 7,
    };
    
    HARDWARE_RF_SI443x_CONFIG_typedefstruct const * config;
    
    if(InConfig==NULL){
        config = &default_config;
    }else{
        config = InConfig;
    }
    
    //  初始配置
    do{
        SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus1);                        //  清RF模块中断	
        SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus2);                        //  清RF模块中断
        
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_InterruptEnable2, 0);                    //  关闭不需要的中断
        
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl1, 0x01);        //  进入 Ready 模式
        
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_CrystalOscillatorLoadCapacitance, 0x7f); //  负载电容= 12P
        
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_MicrocontrollerOutputClock, 0x05);       //  关闭低频输出
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_GPIO0Configuration, 0xea);               //  GPIO 0 当做普通输出口
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_GPIO1Configuration, 0xea);               //  GPIO 1 当做普通输出口
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_GPIO2Configuration, 0xf4);               //  GPIO 2 当做普通输出口
    }while(0);
    
    // 空中速率
    do{
        static const uint8_t AirBaudcfg[]={
            0x16,0x83,0xc0,0x13,0xa9,0x00,0x04,0x14,0x09,0xd5,		// 1.2K		Fd=9.6K
            0x16,0x41,0x60,0x27,0x52,0x00,0x0C,0x14,0x13,0xA9,		// 2.4		Fd=9.6K			
            0x16,0xA1,0x20,0x4E,0xA5,0x00,0x29,0x14,0x27,0x52,		// 4.8		Fd=9.6K		
            0x16,0xD0,0x00,0x9D,0x49,0x00,0xA0,0x14,0x4E,0xA5,		// 9.6		Fd=9.6K	
            0x16,0x68,0x01,0x3A,0x93,0x01,0x3D,0x14,0x9D,0x49,		// 19.2		Fd=19.2K  	// 超过9600的有问题测试不通过，需测试
            0xAB,0x4E,0x01,0xA3,0x6E,0x01,0xA6,0x14,0x09,0xD5,		// 38.4		Fd=38.4K	
            0x9A,0x68,0x01,0x3A,0x93,0x00,0xF4,0x14,0x0E,0xBF,		// 57.6		Fd=75K	
            0x83,0x68,0x01,0x3A,0x93,0x01,0xE6,0x14,0x1D,0x7E,		// 115.2	Fd=75K		
        };
        uint8_t num;
        if	   (config->AirBauds<=1200  )num=0;
        else if(config->AirBauds<=2400  )num=1;
        else if(config->AirBauds<=4800  )num=2;
        else if(config->AirBauds<=9600  )num=3;
        else if(config->AirBauds<=19200 )num=4;
        else if(config->AirBauds<=38400 )num=5;
        else if(config->AirBauds<=57600 )num=6;
        else num=7;
        
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_IFFilterBandwidth, AirBaudcfg[10*num+0]);	
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryOversamplingRatio, AirBaudcfg[10*num+1]);   	 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryOffset2, AirBaudcfg[10*num+2]); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryOffset1, AirBaudcfg[10*num+3]); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryOffset0, AirBaudcfg[10*num+4]); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryTimingLoopGain1, AirBaudcfg[10*num+5]); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ClockRecoveryTimingLoopGain0, AirBaudcfg[10*num+6]); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_AFCLimiter, AirBaudcfg[10*num+7]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TXDataRate1, AirBaudcfg[10*num+8]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TXDataRate0, AirBaudcfg[10*num+9]);	
    }while(0);
    
    //  地址码设置
    do{
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_DataAccessControl, 0x8d);   	// 使能PH+ FIFO模式，高位在前面，使能CRC校验
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderControl1, 0xff);  	// byte 0,1,2,3 作为头码
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderControl2, 0x42);	// byte 0,1,2,3 是头码，同步字3,2 是同步字

        SI443x_IO_SPI_WRITE_REG(REG_SI443x_PreambleLength, 16);  	// 发射16个Nibble的Preamble		// 前导码
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_PreambleDetectionControl, 0x20);  	// 需要检测4个nibble的Preamble
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_SyncWord3, 0x2d);  	// 同步字为 0x2dd4
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_SyncWord2, 0xd4);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_SyncWord1, 0x00);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_SyncWord0, 0x00);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TransmitHeader3, handle->tx.key[0]);  // 发射地址
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TransmitHeader2, handle->tx.key[1]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TransmitHeader1, handle->tx.key[2]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TransmitHeader0, handle->tx.key[3]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_CheckHeader3, handle->rx.key[0]);  // 接收地址
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_CheckHeader2, handle->rx.key[1]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_CheckHeader1, handle->rx.key[2]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_CheckHeader0, handle->rx.key[3]);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderEnable3, 0xff);  	// 头码1,2,3,4 的所有位都需要校验（验证所有地址）
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderEnable2, 0xff); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderEnable1, 0xff);  
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_HeaderEnable0, 0xff); 
    }while(0);
    
    //  发射功率
    do{
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TXPower, config->pwr);   	// 使能PH+ FIFO模式，高位在前面，使能CRC校验
    }while(0);
    
    //  频率设置
    do{
        static const uint32_t _1MHz = 1000*1000;
        uint8_t hbsel;
        uint8_t fb;	
        uint32_t fc;
        uint8_t fretepH;
        uint8_t fretepL;
        if(config->AirBauds<30000)
            SI443x_IO_SPI_WRITE_REG(REG_SI443x_ModulationModeControl1, 0x2c);  					// 调制模式
        else					   
            SI443x_IO_SPI_WRITE_REG(REG_SI443x_ModulationModeControl1, 0x0c);  					// 调制模式

        // 下面的设置根据Silabs 的Excel
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_AFCLoopGearshiftOverride, 0x40);  					// 使能 afc
        // 频偏跳频等
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyHoppingChannelSelect, 0x0);  	// 不需要跳频
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyHoppingStepSize, 0x0);  	// 不需要跳频
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_ModulationModeControl2, 0x23); 	// 发射不需要 CLK，FiFo ， FSK模式
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyDeviation, 0x78);  	// 频偏为 30KHz	
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyOffset1, 0x0);  	// 没有频率偏差
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyOffset2, 0x0);  	// 没有频率偏差
        if(handle->tx.fre>(960*_1MHz)){
            handle->tx.fre = (960*_1MHz);
            hbsel = 0x20;
        }else if(handle->tx.fre>=(480*_1MHz)){
            hbsel = 0x20;
        }else if(handle->tx.fre>=(240*_1MHz)){
            hbsel = 0x00;
        }else{
            handle->tx.fre = (240*_1MHz);
            hbsel = 0x00;
        }
        fb=(handle->tx.fre/((10*_1MHz)*(hbsel?2:1)))-24;	
        fc=((64*(handle->tx.fre/1000))/(10*(hbsel?2:1)))-((fb+24)*64000);
        fretepH=(uint8_t)(fc/256);
        fretepL=(uint8_t)(fc%256);
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_FrequencyBandSelect, 0x40|hbsel|fb); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_NominalCarrierFrequency1, fretepH); 
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_NominalCarrierFrequency0, fretepL);	
    }while(0);
    
    //  发送长度设置
    do{
        SI443x_IO_SPI_WRITE_REG(REG_SI443x_TransmitPacketLength, handle->tx.len);   	// 使能PH+ FIFO模式，高位在前面，使能CRC校验
    }while(0);
    
    
    
    MAKE_REG_CONST_WARING();
    (void) handle;
    return true;
}

static bool HARDWARE_SI443x_Rx_Data(HARDWARE_RF_Handle_typedefstruct *handle)
{
    if(handle->rx.begin(handle)==false){
        return false;
    }
    
    //  1、进入 Ready 模式
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl1, 0x03);
    
    //  2、等待一下系统稳定
    handle->delay_ms(3);
    
    //  3、设置天线开关
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_IOPortConfiguration, 0x02);
    
    //  4、清发射，接收缓冲区 
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl2, 0x03);
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl2, 0x0);
    
    //  5、进入接收模式
    current_handle = handle;
    SI443x_IO_IRQ_Enable();
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl1, 0x05);  //  接收字节的数量
    
    //  6、中断
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_InterruptEnable1, 0x06);
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_InterruptEnable2, 0x40);
    SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus1);
    SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus2);
    
    return true;
}

static bool HARDWARE_SI443x_Tx_Data(HARDWARE_RF_Handle_typedefstruct *handle)
{
    if(handle->tx.begin(handle)==false){
        return false;
    }
    //  1、清空发送和接收的FIFO
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl2, 0x03);
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl2, 0x00);
    
    //  2、发射40个Nibble 的前导码
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_PreambleLength, 40);
    
    //  3、写发送FIFO
    do{
        uint8_t da[1 + handle->tx.len];
        
        da[0]=0x80|REG_SI443x_FIFOAccess;
        memcpy(&da[1], handle->tx.data, handle->tx.len);
    
        SI443x_IO_SPI_TX_RX_MORE(da, sizeof(da));               //  向FIFO写入数据
    }while(0);
    
    //  4、把无线模块设置为Ready模式
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl1, 0x01);
    
    //  5、把模块设置为发送模式
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_IOPortConfiguration, 0x01);
    
    //  6、延时，等待系统正常
    handle->delay_ms(3);
    
    //  7、整包数据发射完后，产生中断
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_InterruptEnable1, 0x06);
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_InterruptEnable2, 0x00);
    
    //  8、清除中断
    SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus1);
    SI443x_IO_SPI_READ_REG(REG_SI443x_InterruptStatus2);
    
    //  9、进入发射模式
    current_handle = handle;
    SI443x_IO_IRQ_Enable();
    SI443x_IO_SPI_WRITE_REG(REG_SI443x_OperatingFunctionControl1, 0x09);
    return true;
}


HARDWARE_RF_DEVICE_FUN_Typedefstruct const HARDWARE_SI443x_device={
    .Check_Connect  =   HARDWARE_SI443x_Check_Connect,
    .Config_DeInit  =   HARDWARE_SI443x_DeInit_config,
    .Config_Init    =   HARDWARE_SI443x_Init_config,
    .IO_DeInit      =   HARDWARE_SI443x_IO_DeInit,
    .IO_Init        =   HARDWARE_SI443x_IO_Init,
    .Rx             =   HARDWARE_SI443x_Rx_Data,
    .Tx             =   HARDWARE_SI443x_Tx_Data,
};
