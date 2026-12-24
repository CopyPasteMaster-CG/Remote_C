
#include "HARDWARE_RS4851.h"

#include "HARDWARE.h"

//static HARDWARE_GPIO_INFO_typedefstruct const GPIO_TX =
//{
//    .mode = HARDWARE_GPIO_MODE_AF_PP,
//    .option = 0,
//    .pin = GPIO_PIN_10,
//    .port = GPIOC,
//    .pull = HARDWARE_GPIO_PULL_NO,
//    .speed = HARDWARE_GPIO_SPEED_HIGH,
//} ;

//static HARDWARE_GPIO_INFO_typedefstruct const GPIO_RX =
//{
//    .mode = HARDWARE_GPIO_MODE_AF_INPUT,
//    .option = 0,
//    .pin = GPIO_PIN_11,
//    .port = GPIOC,
//    .pull = HARDWARE_GPIO_PULL_NO,
//    .speed = HARDWARE_GPIO_SPEED_HIGH,
//} ;

static HARDWARE_GPIO_INFO_typedefstruct const GPIO_DE =
{
    .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
    .option = 0,
    .pin = GPIO_PIN_15,
    .port = GPIOA,
    .pull = HARDWARE_GPIO_PULL_NO,
    .speed = HARDWARE_GPIO_SPEED_HIGH,
} ;

extern UART_HandleTypeDef huart4;
static UART_HandleTypeDef *const handle = &huart4;
static USART_TypeDef *const regs = UART4;





static uint8_t rx_once_buf[40];
static const size_t rx_once_max = sizeof(rx_once_buf);
static HARDWARE_RS4851_RX_Callback rx_callback = NULL;
static volatile size_t rx_point=0;


//static void UART_IO_INIT(UART_HandleTypeDef *huart)
//{
//	if(huart->Instance == regs){
//		__HAL_RCC_UART4_CLK_ENABLE();
//		
//		HARDWARE_FUN_GPIO.Init(&GPIO_TX) ;
//		HARDWARE_FUN_GPIO.Init(&GPIO_RX) ;
//		
//		HAL_NVIC_SetPriority(UART4_IRQn, 0, 0);
//		HAL_NVIC_EnableIRQ(UART4_IRQn);
//	}
//}
//static void UART_IO_DEINIT(UART_HandleTypeDef *huart)
//{
//	if(huart->Instance == regs){
//		__HAL_RCC_UART4_CLK_DISABLE();
//		
//		HARDWARE_FUN_GPIO.DeInit(&GPIO_TX) ;
//		HARDWARE_FUN_GPIO.DeInit(&GPIO_RX) ;

//		HAL_NVIC_DisableIRQ(UART4_IRQn);
//	}
//}

static void UART_RX_DATA_IRQ_Callback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == regs){
//		HAL_UART_Receive_IT(handle, rx_once_buf, 1);
        volatile uint8_t dma_mode=0;
        if(huart->hdmarx!=NULL){
            if(huart->hdmarx->State==HAL_DMA_STATE_BUSY){
                dma_mode=1;
            }
        }
        if(dma_mode==0){
            if(rx_callback){
                if(rx_point){
                    rx_callback(rx_once_buf+rx_once_max-rx_point, rx_point);
                    rx_point=0;
                }else{
                    rx_callback(rx_once_buf, rx_once_max);
                }
            }
            HAL_UART_Receive_IT(handle, rx_once_buf, sizeof(rx_once_buf));
        }else{
            if(rx_callback){
                if(rx_point){
                    rx_callback(rx_once_buf+rx_once_max-rx_point, rx_point);
                    rx_point=0;
                }else{
                    rx_callback(rx_once_buf+(rx_once_max/2), (rx_once_max/2));
                }
            }
        }
	}
}
static void UART_RX_HALF_DATA_IRQ_Callback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == regs){
//		HAL_UART_Receive_IT(handle, rx_once_buf, 1);
		if(rx_callback){
            if(rx_point){
                rx_callback(rx_once_buf+rx_once_max-rx_point, (rx_point+(rx_once_max/2))%rx_once_max);
                rx_point=0;
            }else{
                rx_callback(rx_once_buf, (rx_once_max/2));
            }
		}
	}
}
static void UART_IDLE_Callback( UART_HandleTypeDef *huart )
{
	if(huart->Instance == regs){
        if(rx_callback){
            if((handle->hdmarx) && (handle->hdmarx->State==HAL_DMA_STATE_BUSY)){
                rx_point = huart->hdmarx->Instance->CNDTR%rx_once_max;
                if(rx_point==0){
                    return;
                }else{
                    if(rx_point>=(rx_once_max/2)){
                        rx_callback(rx_once_buf, rx_once_max-rx_point);
                    }else{
                        rx_callback(rx_once_buf+(rx_once_max/2), (rx_once_max/2)-rx_point);
                    }
                }
            }else{
                rx_point = huart->RxXferCount%rx_once_max;
                if(rx_point==0){
                    if(huart->RxState!=HAL_UART_STATE_BUSY_RX){
                        HAL_UART_Receive_IT(handle, rx_once_buf, sizeof(rx_once_buf));
                    }
                    return;
                }else{
                    rx_callback(rx_once_buf, rx_once_max-rx_point);
                }
            }
        }
	}
}

static void UART_ERR_IRQ_Callback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == regs){
        __HAL_UART_CLEAR_OREFLAG(handle);
        HAL_UART_Receive_IT(handle, rx_once_buf, 1);
	}
}


static void FUN_RS4851_DeInit(void)
{
	handle->Instance = regs;
//	HAL_UART_RegisterCallback(handle, HAL_UART_MSPDEINIT_CB_ID, UART_IO_DEINIT) ;
	HAL_UART_DeInit(handle);
}

static void FUN_RS4851_Init(uint32_t baud , HARDWARE_RS4851_RX_Callback rx)
{
	handle->Instance = regs;
	handle->Init.BaudRate = baud;
	handle->Init.WordLength = UART_WORDLENGTH_8B;
	handle->Init.StopBits = UART_STOPBITS_1;
	handle->Init.Parity = UART_PARITY_NONE;
	handle->Init.Mode = UART_MODE_TX_RX;
	handle->Init.HwFlowCtl = UART_HWCONTROL_NONE;
	handle->Init.OverSampling = UART_OVERSAMPLING_16;
    __HAL_UART_RESET_HANDLE_STATE(handle) ;
//    HAL_UART_RegisterCallback(handle, HAL_UART_MSPINIT_CB_ID, UART_IO_INIT) ;
	if (HAL_UART_Init(handle) != HAL_OK)
	{
		Error_Handler();
	}
	
    HARDWARE_FUN_GPIO.Init(&GPIO_DE) ;
    
    HARDWARE_FUN_GPIO.Reset(&GPIO_DE) ;
    
    __HAL_UART_ENABLE_IT(handle, UART_IT_IDLE);
	
	rx_callback = rx;
    HAL_UART_RegisterCallback(handle, HAL_UART_RX_COMPLETE_CB_ID, UART_RX_DATA_IRQ_Callback) ;
    HAL_UART_RegisterCallback(handle, HAL_UART_RX_HALFCOMPLETE_CB_ID, UART_RX_HALF_DATA_IRQ_Callback) ;
    HAL_UART_RegisterCallback(handle, HAL_UART_WAKEUP_CB_ID, UART_IDLE_Callback);
    HAL_UART_RegisterCallback(handle, HAL_UART_ERROR_CB_ID, UART_ERR_IRQ_Callback) ;
	HAL_UART_Receive_IT(handle, rx_once_buf, sizeof(rx_once_buf));
    
//    HAL_UART_Receive_DMA(handle, rx_once_buf, sizeof(rx_once_buf));
}

static void FUN_RS4851_Tx( void * data , uint32_t len )
{
    HARDWARE_FUN_GPIO.Set(&GPIO_DE) ;
	HAL_UART_Transmit(handle, data, len, 0xFFFF);
    HARDWARE_FUN_GPIO.Reset(&GPIO_DE) ;
}

HARDWARE_RS4851_FUN_typestruct HARDWARE_RS4851_FUN =
{
    .DeInit = FUN_RS4851_DeInit,
    .Init = FUN_RS4851_Init,
	.Tx = FUN_RS4851_Tx,
} ;
