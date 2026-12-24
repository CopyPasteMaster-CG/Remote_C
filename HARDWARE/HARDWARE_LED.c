
#include "HARDWARE_LED.h"

#include "HARDWARE.h"

static HARDWARE_GPIO_INFO_typedefstruct const GPIO_IO[HARDWARE_LED_PORT_MAX] ={
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = LED_R_Pin,
        .port = LED_R_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = LED_Y_Pin,
        .port = LED_Y_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = LED_B_Pin,
        .port = LED_B_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
};

static void FUN_LED_DeInit(void)
{
    for(uint8_t i=0; i<HARDWARE_LED_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.DeInit(&GPIO_IO[i]) ;
    }
}

static void FUN_LED_Init(void)
{
    for(uint8_t i=0; i<HARDWARE_LED_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.Reset(&GPIO_IO[i]) ;
        HARDWARE_FUN_GPIO.Init(&GPIO_IO[i]) ;
    }
}

static bool FUN_LED_Read(enum HARDWARE_LED_PORT_enum port)
{
    if(port>=HARDWARE_LED_PORT_MAX){
        return false;
    }
    return HARDWARE_FUN_GPIO.Read(&GPIO_IO[port]);
}

static void FUN_LED_On(enum HARDWARE_LED_PORT_enum port)
{
    if(port>=HARDWARE_LED_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Set(&GPIO_IO[port]);
}

static void FUN_LED_Off(enum HARDWARE_LED_PORT_enum port)
{
    if(port>=HARDWARE_LED_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Reset(&GPIO_IO[port]);
}

HARDWARE_LED_FUN_typestruct HARDWARE_LED_FUN =
{
    .DeInit = FUN_LED_DeInit,
    .Init = FUN_LED_Init,
    .Read = FUN_LED_Read,
    .On = FUN_LED_On,
    .Off = FUN_LED_Off,
} ;
