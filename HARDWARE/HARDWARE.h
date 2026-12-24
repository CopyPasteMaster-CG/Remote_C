
#ifndef __HARDWARE_H__
#define __HARDWARE_H__

#include "main.h"

//  端口模式
enum _HARDWARE_GPIO_MODE_enum{
    HARDWARE_GPIO_MODE_INPUT,               //  输入模式
    HARDWARE_GPIO_MODE_OUTPUT_PP,           //  推挽输出模式
    HARDWARE_GPIO_MODE_OUTPUT_OD,           //  开漏输出模式
    HARDWARE_GPIO_MODE_AF_PP,               //  端口复用，推挽输出
    HARDWARE_GPIO_MODE_AF_OD,               //  端口复用，开漏输出
    HARDWARE_GPIO_MODE_AF_INPUT,            //  端口复用，输入
    HARDWARE_GPIO_MODE_ANALOG,              //  模拟模式
    HARDWARE_GPIO_MODE_IT_RISING,           //  上升沿触发中断模式
    HARDWARE_GPIO_MODE_IT_FALLING,          //  下降沿触发中断模式
    HARDWARE_GPIO_MODE_IT_RISING_FALLING,   //  上升或者下降沿都能触发中断模式
    HARDWARE_GPIO_MODE_EVT_RISING,          //  上升沿触发事件模式
    HARDWARE_GPIO_MODE_EVT_FALLING,         //  下降沿触发事件模式
    HARDWARE_GPIO_MODE_EVT_RISING_FALLING,  //  上升或者下降沿都能触发事件模式
};
typedef enum _HARDWARE_GPIO_MODE_enum HARDWARE_GPIO_MODE_typedefenum;

//  端口上下拉状态
enum _HARDWARE_GPIO_PULL_enum{
    HARDWARE_GPIO_PULL_UP,      //  上拉
    HARDWARE_GPIO_PULL_DOWN,    //  下拉
    HARDWARE_GPIO_PULL_NO,      //  浮空
};
typedef enum _HARDWARE_GPIO_PULL_enum HARDWARE_GPIO_PULL_typedefenum;

//  端口上下拉状态
enum _HARDWARE_GPIO_SPEED_enum{
    HARDWARE_GPIO_SPEED_HIGH,   //  高速
    HARDWARE_GPIO_SPEED_MID,    //  中速
    HARDWARE_GPIO_SPEED_LOW,    //  低速
};
typedef enum _HARDWARE_GPIO_SPEED_enum HARDWARE_GPIO_SPEED_typedefenum;

typedef void ( * HARDWARE_GPIO_IRQ_Callback_typedef ) ( void ) ;

struct _HARDWARE_GPIO_INFO_struct{
    uint32_t pin;
    GPIO_TypeDef * port;
    HARDWARE_GPIO_MODE_typedefenum mode;
    HARDWARE_GPIO_PULL_typedefenum pull;
    HARDWARE_GPIO_SPEED_typedefenum speed;
    HARDWARE_GPIO_IRQ_Callback_typedef irq_callback;
    uint32_t option;
};
typedef struct _HARDWARE_GPIO_INFO_struct HARDWARE_GPIO_INFO_typedefstruct;


struct _HARDWARE_FUN_GPIO_struct{
    void ( * Init ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    void ( * DeInit ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    void ( * Set ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    void ( * Reset ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    void ( * Toggle ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    char ( * Read ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    char ( * EnableIRQ ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
    char ( * DisableIRQ ) ( HARDWARE_GPIO_INFO_typedefstruct const * const info ) ;
} ;
typedef const struct _HARDWARE_FUN_GPIO_struct HARDWARE_FUN_GPIO_typestruct;
extern HARDWARE_FUN_GPIO_typestruct HARDWARE_FUN_GPIO;  //  GPIO 相关的函数指针结构体

void HARDWARE_FUN_Delay_us ( uint32_t us ) ;


#endif
