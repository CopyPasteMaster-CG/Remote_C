
#include "HARDWARE.h"

#include "stdbool.h"
#include "string.h"

static inline bool ___FUN_GPIO_CLK_ENABLE(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    switch ((uint32_t)(info->port))
    {
#if defined ( GPIOA )
    case ((uint32_t)(GPIOA)) :
        __HAL_RCC_GPIOA_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOB )
    case ((uint32_t)(GPIOB)) :
        __HAL_RCC_GPIOB_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOC )
    case ((uint32_t)(GPIOC)) :
        __HAL_RCC_GPIOC_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOD )
    case ((uint32_t)(GPIOD)) :
        __HAL_RCC_GPIOD_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOE )
    case ((uint32_t)(GPIOE)) :
        __HAL_RCC_GPIOE_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOF )
    case ((uint32_t)(GPIOF)) :
        __HAL_RCC_GPIOF_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOG )
    case ((uint32_t)(GPIOG)) :
        __HAL_RCC_GPIOG_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOH )
    case ((uint32_t)(GPIOH)) :
        __HAL_RCC_GPIOH_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOI )
    case ((uint32_t)(GPIOI)) :
        __HAL_RCC_GPIOI_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOJ )
    case ((uint32_t)(GPIOJ)) :
        __HAL_RCC_GPIOJ_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOK )
    case ((uint32_t)(GPIOK)) :
        __HAL_RCC_GPIOK_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOL )
    case ((uint32_t)(GPIOL)) :
        __HAL_RCC_GPIOL_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOM )
    case ((uint32_t)(GPIOM)) :
        __HAL_RCC_GPIOM_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPION )
    case ((uint32_t)(GPION)) :
        __HAL_RCC_GPION_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOO )
    case ((uint32_t)(GPIOO)) :
        __HAL_RCC_GPIOO_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOP )
    case ((uint32_t)(GPIOP)) :
        __HAL_RCC_GPIOP_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOQ )
    case ((uint32_t)(GPIOQ)) :
        __HAL_RCC_GPIOQ_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOR )
    case ((uint32_t)(GPIOR)) :
        __HAL_RCC_GPIOR_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOS )
    case ((uint32_t)(GPIOS)) :
        __HAL_RCC_GPIOS_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOT )
    case ((uint32_t)(GPIOT)) :
        __HAL_RCC_GPIOT_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOU )
    case ((uint32_t)(GPIOU)) :
        __HAL_RCC_GPIOU_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOV )
    case ((uint32_t)(GPIOV)) :
        __HAL_RCC_GPIOV_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOW )
    case ((uint32_t)(GPIOW)) :
        __HAL_RCC_GPIOW_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOX )
    case ((uint32_t)(GPIOX)) :
        __HAL_RCC_GPIOX_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOY )
    case ((uint32_t)(GPIOY)) :
        __HAL_RCC_GPIOY_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIOZ )
    case ((uint32_t)(GPIOZ)) :
        __HAL_RCC_GPIOZ_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO0 )
    case ((uint32_t)(GPIOB)) :
        __HAL_RCC_GPIO0_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO1 )
    case ((uint32_t)(GPIO1)) :
        __HAL_RCC_GPIO1_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO2 )
    case ((uint32_t)(GPIO2)) :
        __HAL_RCC_GPIO2_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO3 )
    case ((uint32_t)(GPIO3)) :
        __HAL_RCC_GPIO3_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO4 )
    case ((uint32_t)(GPIO4)) :
        __HAL_RCC_GPIO4_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO5 )
    case ((uint32_t)(GPIO5)) :
        __HAL_RCC_GPIO5_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO6 )
    case ((uint32_t)(GPIO6)) :
        __HAL_RCC_GPIO6_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO7 )
    case ((uint32_t)(GPIO7)) :
        __HAL_RCC_GPIO7_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO8 )
    case ((uint32_t)(GPIO8)) :
        __HAL_RCC_GPIO8_CLK_ENABLE() ;
        break ;
#endif

#if defined ( GPIO9 )
    case ((uint32_t)(GPIO9)) :
        __HAL_RCC_GPIO9_CLK_ENABLE() ;
        break ;
#endif

    default :
        return false ;
    }
    return true ;
}
static struct{
    HARDWARE_GPIO_IRQ_Callback_typedef ptr;
    GPIO_TypeDef * port;
} gpio_irq_callback [ 16 ] ;
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    for (uint8_t i = 0 ; i < (sizeof(gpio_irq_callback) / sizeof(gpio_irq_callback [ 0 ])) ; i++)
    {
        if ((GPIO_Pin & (0x01 << i)) && (gpio_irq_callback [ i ].ptr != NULL))
        {
            gpio_irq_callback [ i ].ptr() ;
        }
    }
}
static void FUN_GPIO_Init(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    GPIO_InitTypeDef GPIO_InitStruct = { 0 } ;

    switch (info->mode)
    {
    case HARDWARE_GPIO_MODE_INPUT :
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT ;
        break ;

    case HARDWARE_GPIO_MODE_OUTPUT_PP :
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP ;
        break ;

    case HARDWARE_GPIO_MODE_OUTPUT_OD :
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD ;
        break ;

    case HARDWARE_GPIO_MODE_AF_PP :
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP ;
        break ;

    case HARDWARE_GPIO_MODE_AF_OD :
        GPIO_InitStruct.Mode = GPIO_MODE_AF_OD ;
        break ;

    case HARDWARE_GPIO_MODE_AF_INPUT :
        GPIO_InitStruct.Mode = GPIO_MODE_AF_INPUT ;
        break ;

    case HARDWARE_GPIO_MODE_ANALOG :
        GPIO_InitStruct.Mode = GPIO_MODE_ANALOG ;
        break ;

    case HARDWARE_GPIO_MODE_IT_RISING :
        GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING ;
        break ;

    case HARDWARE_GPIO_MODE_IT_FALLING :
        GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING ;
        break ;

    case HARDWARE_GPIO_MODE_IT_RISING_FALLING :
        GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING ;
        break ;

    case HARDWARE_GPIO_MODE_EVT_RISING :
        GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING ;
        break ;

    case HARDWARE_GPIO_MODE_EVT_FALLING :
        GPIO_InitStruct.Mode = GPIO_MODE_EVT_FALLING ;
        break ;

    case HARDWARE_GPIO_MODE_EVT_RISING_FALLING :
        GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING_FALLING ;
        break ;

    default :
        return ;
    }

    switch (info->pull)
    {
    case HARDWARE_GPIO_PULL_UP :
        GPIO_InitStruct.Pull = GPIO_PULLUP ;
        break ;

    case HARDWARE_GPIO_PULL_DOWN :
        GPIO_InitStruct.Pull = GPIO_PULLDOWN ;
        break ;

    case HARDWARE_GPIO_PULL_NO :
        GPIO_InitStruct.Pull = GPIO_NOPULL ;
        break ;
    default :
        return ;
    }

    switch (info->speed)
    {
    case HARDWARE_GPIO_SPEED_HIGH :
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH ;
        break ;

    case HARDWARE_GPIO_SPEED_MID :
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM ;
        break ;

    case HARDWARE_GPIO_SPEED_LOW :
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW ;
        break ;
    default :
        return ;
    }

    if (___FUN_GPIO_CLK_ENABLE(info) == false)
    {
        return ;
    }
    GPIO_InitStruct.Pin = info->pin ;
    HAL_GPIO_Init(info->port, &GPIO_InitStruct) ;

}

static void FUN_GPIO_DeInit(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    HARDWARE_FUN_GPIO.DisableIRQ(info);
    HAL_GPIO_DeInit(info->port, info->pin) ;
}

static void FUN_GPIO_Set(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    HAL_GPIO_WritePin(info->port, info->pin, GPIO_PIN_SET) ;
}

static void FUN_GPIO_Reset(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    HAL_GPIO_WritePin(info->port, info->pin, GPIO_PIN_RESET) ;
}

static void FUN_GPIO_Toggle(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    HAL_GPIO_TogglePin(info->port, info->pin) ;
}

static char FUN_GPIO_Read(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    return HAL_GPIO_ReadPin(info->port, info->pin) == GPIO_PIN_SET ;
}

static char FUN_GPIO_Enable_IRQ(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    int i = (sizeof(gpio_irq_callback) / sizeof(gpio_irq_callback [ 0 ])) - 1 ;
    for (; i >= 0 ; i--)
    {
        if (info->pin == (0x01 << i))
        {
            break ;
        }
    }
    if (i < 0)
    {
        return 0;
    }
    
    if ((gpio_irq_callback [ i ] . ptr != NULL)
    ||  (info->irq_callback==NULL))
    {
        return 0;
    }
    else
    {
        IRQn_Type irq = EXTI0_IRQn;
        if(i==0){
            irq = EXTI0_IRQn;
        }else if(i==1){
            irq = EXTI1_IRQn;
        }else if(i==2){
            irq = EXTI2_IRQn;
        }else if(i==3){
            irq = EXTI3_IRQn;
        }else if(i==4){
            irq = EXTI4_IRQn;
        }else if((i>=5)&&(i<=9)){
            irq = EXTI9_5_IRQn;
        }else if((i>=10)&&(i<=15)){
            irq = EXTI15_10_IRQn;
        }else{
            return 0;
        }
        gpio_irq_callback [ i ].ptr = info->irq_callback ;
        gpio_irq_callback [ i ].port = info->port ;
        
        HAL_NVIC_SetPriority(irq, 0, 0);
        HAL_NVIC_EnableIRQ(irq);
    }

    return 1;
}

static char FUN_GPIO_Disable_IRQ(HARDWARE_GPIO_INFO_typedefstruct const * const info)
{
    int i = (sizeof(gpio_irq_callback) / sizeof(gpio_irq_callback [ 0 ])) - 1 ;
    for (; i >= 0 ; i--)
    {
        if (info->pin == (0x01 << i))
        {
            break ;
        }
    }
    if (i < 0)
    {
        return 0;
    }
    
    if ((gpio_irq_callback [ i ] . ptr == NULL)
    ||  (info->irq_callback==NULL))
    {
        return 0;
    }
    else
    {
        IRQn_Type irq = EXTI0_IRQn;
        if(i==0){
            irq = EXTI0_IRQn;
        }else if(i==1){
            irq = EXTI1_IRQn;
        }else if(i==2){
            irq = EXTI2_IRQn;
        }else if(i==3){
            irq = EXTI3_IRQn;
        }else if(i==4){
            irq = EXTI4_IRQn;
        }else if((i>=5)&&(i<=9)){
            irq = EXTI9_5_IRQn;
        }else if((i>=10)&&(i<=15)){
            irq = EXTI15_10_IRQn;
        }else{
            return 0;
        }
        gpio_irq_callback [ i ].ptr = NULL ;
        gpio_irq_callback [ i ].port = NULL ;
        
        HAL_NVIC_DisableIRQ(irq);
    }

    return 1;
}

HARDWARE_FUN_GPIO_typestruct HARDWARE_FUN_GPIO =
{
    .Init = FUN_GPIO_Init,
    .DeInit = FUN_GPIO_DeInit,
    .Set = FUN_GPIO_Set,
    .Reset = FUN_GPIO_Reset,
    .Toggle = FUN_GPIO_Toggle,
    .Read = FUN_GPIO_Read,
    .EnableIRQ = FUN_GPIO_Enable_IRQ,
    .DisableIRQ = FUN_GPIO_Disable_IRQ,
} ;


void HARDWARE_FUN_Delay_us(uint32_t us)
{
    volatile uint32_t last_val = SysTick->VAL ; // 计数值辅助判断的
    uint32_t zero_cnt ; //  计数器归零次数
    uint32_t end_val ;  //  计数器退出时的数值

    zero_cnt = ((last_val * ((SysTick->LOAD + 1) / 1000) < (us % 1000)) ? 1 : 0) + (us / 1000) ;
    end_val = (((SysTick->LOAD + 1) - (us % 1000) * ((SysTick->LOAD + 1) / 1000)) + last_val) % (SysTick->LOAD + 1) ;

    //  等待计数值归零的次数耗尽
    while (zero_cnt)
    {
        if (SysTick->VAL > last_val)
        {
            zero_cnt -- ;
        }
        last_val = SysTick->VAL ;
    }

    //  等待计数值到达指定数值
    while (1)
    {
        if (end_val > SysTick->VAL)     //  到达延时的极限
        {
            return ;
        }
        if (SysTick->VAL > last_val)     // 防止没有抓到极限值，定时器就复位的情况
        {
            return ;
        }
    }
}
