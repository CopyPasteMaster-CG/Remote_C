
#ifndef __HARDWARE_SX127x_H__
#define __HARDWARE_SX127x_H__

#include "HARDWARE_RF.h"

//  SX127X无线模块，配置参数
struct _HARDWARE_RF_SX127x_CONFIG_struct {
    uint8_t SF ;        //  扩频因子,6~12                   其它值按照6处理
    uint8_t CR;         //  编码率，1~4                     其它值按照1处理
    uint8_t BW;         //  扩频带宽，0~9    0 - 7.8kHz      其他值按照9处理
                        //                  1 - 10.4kHz
                        //                  2 - 15.6kHz
                        //                  3 - 20.8kHz
                        //                  4 - 31.25kHz
                        //                  5 - 41.7kHz
                        //                  6 - 62.5kHz
                        //                  7 - 125kHz
                        //                  8 - 250kHz
                        //                  9 - 500kHz
    uint8_t Header;     //  报头，0-启用报头；1-禁用报头    其他值按照1处理
    uint8_t DE;         //  低数据速率优化，单个符号的传输时间高于16ms，必须打开，0-启用，1-禁用  其他值按照1处理
    uint8_t PL_CRC;     //  是否开启负载CRC       其他值按照0处理
    int8_t PA;          //  功率，2~17，不是其它数值，全部判定成20dBm
    uint16_t Preamble;  //  前导码长度 6~65535，其他值按照6处理
} ;
typedef struct _HARDWARE_RF_SX127x_CONFIG_struct HARDWARE_RF_SX127x_CONFIG_typedefstruct ;

extern HARDWARE_RF_DEVICE_FUN_Typedefstruct const HARDWARE_SX127x_device;   //  SX127x无线模块的驱动表

#endif
