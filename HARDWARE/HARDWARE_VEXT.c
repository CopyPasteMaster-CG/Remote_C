
#include "HARDWARE_VEXT.h"

#include "HARDWARE.h"

static HARDWARE_GPIO_INFO_typedefstruct const GPIO_IO[HARDWARE_VEXT_PORT_MAX] ={
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_5V_1_Pin,
        .port = PWR_5V_1_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_12V_CH1_Pin,
        .port = PWR_12V_CH1_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_12V_CH2_Pin,
        .port = PWR_12V_CH2_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_12V_CH3_Pin,
        .port = PWR_12V_CH3_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_24V_CH1_Pin,
        .port = PWR_24V_CH1_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_24V_CH2_Pin,
        .port = PWR_24V_CH2_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = PWR_24V_CH3_Pin,
        .port = PWR_24V_CH3_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
};

static void FUN_VEXT_DeInit(void)
{
    for(uint8_t i=0; i<HARDWARE_VEXT_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.DeInit(&GPIO_IO[i]) ;
    }
}

static void FUN_VEXT_Init(void)
{
    for(uint8_t i=0; i<HARDWARE_VEXT_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.Reset(&GPIO_IO[i]) ;
        HARDWARE_FUN_GPIO.Init(&GPIO_IO[i]) ;
    }
}

static bool FUN_VEXT_Read(enum HARDWARE_VEXT_PORT_enum port)
{
    if(port>=HARDWARE_VEXT_PORT_MAX){
        return false;
    }
    return HARDWARE_FUN_GPIO.Read(&GPIO_IO[port]);
}

static void FUN_VEXT_On(enum HARDWARE_VEXT_PORT_enum port)
{
    if(port>=HARDWARE_VEXT_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Set(&GPIO_IO[port]);
}

static void FUN_VEXT_Off(enum HARDWARE_VEXT_PORT_enum port)
{
    if(port>=HARDWARE_VEXT_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Reset(&GPIO_IO[port]);
}

HARDWARE_VEXT_FUN_typestruct HARDWARE_VEXT_FUN =
{
    .DeInit = FUN_VEXT_DeInit,
    .Init = FUN_VEXT_Init,
    .Read = FUN_VEXT_Read,
    .On = FUN_VEXT_On,
    .Off = FUN_VEXT_Off,
} ;
