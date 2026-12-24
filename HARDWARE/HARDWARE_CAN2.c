
#include "HARDWARE_CAN2.h"

#include "HARDWARE.h"

static HARDWARE_GPIO_INFO_typedefstruct const GPIO_TX =
{
    .mode = HARDWARE_GPIO_MODE_AF_PP,
    .option = 0,
    .pin = GPIO_PIN_6,
    .port = GPIOB,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;

static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RX =
{
    .mode = HARDWARE_GPIO_MODE_INPUT,
    .option = 0,
    .pin = GPIO_PIN_5,
    .port = GPIOB,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;
extern CAN_HandleTypeDef hcan2;
static CAN_HandleTypeDef *const handle = &hcan2 ;
static CAN_TypeDef *const regs = CAN2;

static const uint32_t baud_mode[ ] [ 4 ] =
{
    { CAN_BS1_8TQ,  CAN_BS2_3TQ,    3,      CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_1Mbps
    { CAN_BS1_11TQ, CAN_BS2_3TQ,    3,      CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_800kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    9,      CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_500kbps
    { CAN_BS1_13TQ, CAN_BS2_2TQ,    9,      CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_250kbps
    { CAN_BS1_13TQ, CAN_BS2_2TQ,    18,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_125kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    45,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_100kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    47,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_95kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    54,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_83kbps
    { CAN_BS1_13TQ, CAN_BS2_2TQ,    45,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_50kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    96,     CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_47kbps
    { CAN_BS1_5TQ,  CAN_BS2_1TQ,    156,    CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_33kbps
    { CAN_BS1_6TQ,  CAN_BS2_1TQ,    225,    CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_20kbps
    { CAN_BS1_13TQ, CAN_BS2_2TQ,    225,    CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_10kbps
    { CAN_BS1_13TQ, CAN_BS2_2TQ,    450,    CAN_SJW_1TQ },  //  _HARDWARE_CAN_BAUD_5kbps
} ;

static HARDWARE_CAN2_Tx_Callback_typedef CAN2_Tx_Callback = NULL ;
static HARDWARE_CAN2_Rx_Callback_typedef CAN2_Rx_Callback = NULL ;

static void GPIO_INIT(CAN_HandleTypeDef* canHandle)
{
    ( void ) canHandle ;
    HARDWARE_FUN_GPIO.Init(&GPIO_TX) ;
    HARDWARE_FUN_GPIO.Init(&GPIO_RX) ;

    __HAL_AFIO_REMAP_CAN2_ENABLE() ;
    __HAL_RCC_CAN1_CLK_ENABLE();
    __HAL_RCC_CAN2_CLK_ENABLE() ;

    /* CAN2 interrupt Init */
    HAL_NVIC_SetPriority(CAN2_TX_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(CAN2_TX_IRQn) ;
    HAL_NVIC_SetPriority(CAN2_RX0_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(CAN2_RX0_IRQn) ;
    HAL_NVIC_SetPriority(CAN2_RX1_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(CAN2_RX1_IRQn) ;
    HAL_NVIC_SetPriority(CAN2_SCE_IRQn, 0, 0) ;
    HAL_NVIC_EnableIRQ(CAN2_SCE_IRQn) ;
}

static void CAN2_TX_CALLBACK(CAN_HandleTypeDef* canHandle)
{
    ( void ) canHandle ;
    if (CAN2_Tx_Callback != NULL)
    {
        CAN2_Tx_Callback(0) ;
    }
}

static void CAN2_RX_CALLBACK_0(CAN_HandleTypeDef* canHandle)
{
    if (CAN2_Rx_Callback != NULL)
    {
        HARDWARE_CAN2_DATA_typedefstruct RX_BUFF ;
        CAN_RxHeaderTypeDef RxHeader ;
        uint8_t data [ 8 ] ;

        HAL_CAN_GetRxMessage(canHandle, CAN_RX_FIFO0, &RxHeader, data) ;

        if (RxHeader.IDE == CAN_ID_STD)
        {
            RX_BUFF.id = RxHeader.StdId ;
            RX_BUFF.type = HARDWARE_CAN2_TYPE_STD ;
        }
        else if (RxHeader.IDE == CAN_ID_EXT)
        {
            RX_BUFF.id = RxHeader.ExtId ;
            RX_BUFF.type = HARDWARE_CAN2_TYPE_EXT ;
        }
        else
        {
            return ;
        }
        RX_BUFF.rtr = RxHeader.RTR ;
        RX_BUFF.dlc = RxHeader.DLC ;
        RX_BUFF.data [ 0 ] = data [ 0 ] ;
        RX_BUFF.data [ 1 ] = data [ 1 ] ;
        RX_BUFF.data [ 2 ] = data [ 2 ] ;
        RX_BUFF.data [ 3 ] = data [ 3 ] ;
        RX_BUFF.data [ 4 ] = data [ 4 ] ;
        RX_BUFF.data [ 5 ] = data [ 5 ] ;
        RX_BUFF.data [ 6 ] = data [ 6 ] ;
        RX_BUFF.data [ 7 ] = data [ 7 ] ;
        CAN2_Rx_Callback(&RX_BUFF) ;
    }
}

static void CAN2_RX_CALLBACK_1(CAN_HandleTypeDef* canHandle)
{
    if (CAN2_Rx_Callback != NULL)
    {
        HARDWARE_CAN2_DATA_typedefstruct RX_BUFF ;
        CAN_RxHeaderTypeDef RxHeader ;
        uint8_t data [ 8 ] ;

        HAL_CAN_GetRxMessage(canHandle, CAN_RX_FIFO1, &RxHeader, data) ;

        if (RxHeader.IDE == CAN_ID_STD)
        {
            RX_BUFF.id = RxHeader.StdId ;
            RX_BUFF.type = HARDWARE_CAN2_TYPE_STD ;
        }
        else if (RxHeader.IDE == CAN_ID_EXT)
        {
            RX_BUFF.id = RxHeader.ExtId ;
            RX_BUFF.type = HARDWARE_CAN2_TYPE_EXT ;
        }
        else
        {
            return ;
        }
        RX_BUFF.rtr = RxHeader.RTR ;
        RX_BUFF.dlc = RxHeader.DLC ;
        RX_BUFF.data [ 0 ] = data [ 0 ] ;
        RX_BUFF.data [ 1 ] = data [ 1 ] ;
        RX_BUFF.data [ 2 ] = data [ 2 ] ;
        RX_BUFF.data [ 3 ] = data [ 3 ] ;
        RX_BUFF.data [ 4 ] = data [ 4 ] ;
        RX_BUFF.data [ 5 ] = data [ 5 ] ;
        RX_BUFF.data [ 6 ] = data [ 6 ] ;
        RX_BUFF.data [ 7 ] = data [ 7 ] ;
        CAN2_Rx_Callback(&RX_BUFF) ;
    }
}



static char FUN_CAN2_Init(HARDWARE_CAN2_BAUD_typedefenum baud, HARDWARE_CAN2_Tx_Callback_typedef TxCallBack, HARDWARE_CAN2_Rx_Callback_typedef RxCallBack)
{
    CAN_FilterTypeDef config ;

    if ((baud < HARDWARE_CAN2_BAUD_1Mbps) || (baud > HARDWARE_CAN2_BAUD_5kbps))
    {
        return 0;
    }
    CAN2_Tx_Callback = TxCallBack ;
    CAN2_Rx_Callback = RxCallBack ;

    handle->Instance = regs ;
    handle->Init.Prescaler = baud_mode [ baud ] [ 2 ] ;
    handle->Init.Mode = CAN_MODE_NORMAL ;
    handle->Init.SyncJumpWidth = baud_mode [ baud ] [ 3 ] ;
    handle->Init.TimeSeg1 = baud_mode [ baud ] [ 0 ] ;
    handle->Init.TimeSeg2 = baud_mode [ baud ] [ 1 ] ;
    handle->Init.TimeTriggeredMode = DISABLE ;
    handle->Init.AutoBusOff = ENABLE ;
    handle->Init.AutoWakeUp = DISABLE ;
    handle->Init.AutoRetransmission = ENABLE ;
    handle->Init.ReceiveFifoLocked = DISABLE ;
    handle->Init.TransmitFifoPriority = DISABLE ;
    __HAL_CAN_RESET_HANDLE_STATE(handle) ;
    HAL_CAN_RegisterCallback(handle, HAL_CAN_MSPINIT_CB_ID, GPIO_INIT) ;
    if (HAL_CAN_Init(handle) != HAL_OK)
    {
        Error_Handler() ;
    }


    config.FilterIdHigh = 0 ;
    config.FilterIdLow = 0 ;
    config.FilterMaskIdHigh = 0 ;
    config.FilterMaskIdLow = 0 ;
    config.FilterMode = CAN_FILTERMODE_IDMASK ;
    config.FilterScale = CAN_FILTERSCALE_32BIT ;
    config.FilterFIFOAssignment = CAN_FILTER_FIFO0 ;
    config.FilterActivation = CAN_FILTER_ENABLE ;
    config.FilterActivation = CAN_FILTER_ENABLE ;
    config.SlaveStartFilterBank = 14;
    config.FilterBank = 14 ;
    HAL_CAN_ConfigFilter(handle, &config) ;


    HAL_CAN_RegisterCallback(handle, HAL_CAN_TX_MAILBOX0_COMPLETE_CB_ID, CAN2_TX_CALLBACK) ;
    HAL_CAN_RegisterCallback(handle, HAL_CAN_TX_MAILBOX1_COMPLETE_CB_ID, CAN2_TX_CALLBACK) ;
    HAL_CAN_RegisterCallback(handle, HAL_CAN_TX_MAILBOX2_COMPLETE_CB_ID, CAN2_TX_CALLBACK) ;
    HAL_CAN_RegisterCallback(handle, HAL_CAN_RX_FIFO0_MSG_PENDING_CB_ID, CAN2_RX_CALLBACK_0) ;
    HAL_CAN_RegisterCallback(handle, HAL_CAN_RX_FIFO1_MSG_PENDING_CB_ID, CAN2_RX_CALLBACK_1) ;

    HAL_CAN_ActivateNotification(handle, CAN_IT_TX_MAILBOX_EMPTY |  CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_RX_FIFO1_MSG_PENDING) ;

    HAL_CAN_Start(handle) ;

    return 1;
}

static char FUN_CAN2_Tx(HARDWARE_CAN2_DATA_typedefstruct * config)
{
    CAN_TxHeaderTypeDef TxHeader ;
    uint8_t data [ 8 ] ;
    uint32_t TxMail ;

    TxHeader.DLC = config->dlc ;
    TxHeader.ExtId = config->id ;
    TxHeader.StdId = config->id ;
    TxHeader.IDE = config->type ;
    TxHeader.RTR = config->rtr ;
    data [ 0 ] = config->data [ 0 ] ;
    data [ 1 ] = config->data [ 1 ] ;
    data [ 2 ] = config->data [ 2 ] ;
    data [ 3 ] = config->data [ 3 ] ;
    data [ 4 ] = config->data [ 4 ] ;
    data [ 5 ] = config->data [ 5 ] ;
    data [ 6 ] = config->data [ 6 ] ;
    data [ 7 ] = config->data [ 7 ] ;

    if (HAL_OK == HAL_CAN_AddTxMessage(handle, &TxHeader, data, &TxMail))
    {
        return 1 ;
    }
    else
    {
        return 0 ;
    }
}

static bool HARDWARE_CAN2_IsFull(void)
{
    return HAL_CAN_GetTxMailboxesFreeLevel(handle) == 0;
}
static bool HARDWARE_CAN2_IsEmpty(void)
{
    return HAL_CAN_GetTxMailboxesFreeLevel(handle) > 0;
}

HARDWARE_CAN2_FUN_typestruct HARDWARE_CAN2_FUN =
{
    .Init = FUN_CAN2_Init,
    .Tx = FUN_CAN2_Tx,
    .IsFull = HARDWARE_CAN2_IsFull,
    .IsEmpty = HARDWARE_CAN2_IsEmpty,
} ;
