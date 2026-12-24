
#include "HARDWARE_DO.h"

#include "HARDWARE.h"


static HARDWARE_GPIO_INFO_typedefstruct const GPIO_IO[HARDWARE_DO_PORT_MAX] ={
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = DO_1_Pin,
        .port = DO_1_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = DO_2_Pin,
        .port = DO_2_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = DO_3_Pin,
        .port = DO_3_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
    {
        .mode = HARDWARE_GPIO_MODE_OUTPUT_PP,
        .option = 0,
        .pin = DO_4_Pin,
        .port = DO_4_GPIO_Port,
        .pull = HARDWARE_GPIO_PULL_NO,
        .speed = HARDWARE_GPIO_SPEED_HIGH,
    },
};

static void FUN_DO_DeInit(void)
{
    for(uint8_t i=0; i<HARDWARE_DO_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.DeInit(&GPIO_IO[i]) ;
    }
}

static void FUN_DO_Init(void)
{
    for(uint8_t i=0; i<HARDWARE_DO_PORT_MAX; i++){
        HARDWARE_FUN_GPIO.Reset(&GPIO_IO[i]) ;
        HARDWARE_FUN_GPIO.Init(&GPIO_IO[i]) ;
    }
}

static bool FUN_DO_Read(enum HARDWARE_DO_PORT_enum port)
{
    if(port>=HARDWARE_DO_PORT_MAX){
        return false;
    }
    return HARDWARE_FUN_GPIO.Read(&GPIO_IO[port]);
}

static void FUN_DO_On(enum HARDWARE_DO_PORT_enum port)
{
    if(port>=HARDWARE_DO_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Set(&GPIO_IO[port]);
}

static void FUN_DO_Off(enum HARDWARE_DO_PORT_enum port)
{
    if(port>=HARDWARE_DO_PORT_MAX){
        return;
    }
    return HARDWARE_FUN_GPIO.Reset(&GPIO_IO[port]);
}

HARDWARE_DO_FUN_typestruct HARDWARE_DO_FUN =
{
    .DeInit = FUN_DO_DeInit,
    .Init = FUN_DO_Init,
    .Read = FUN_DO_Read,
    .On = FUN_DO_On,
    .Off = FUN_DO_Off,
} ;
