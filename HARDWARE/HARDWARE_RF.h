
#ifndef __HARDWARE_RF_H__
#define __HARDWARE_RF_H__

#include "stdint.h"
#include "stdbool.h"

//  前向声明无线模块的句柄类型
struct _HARDWARE_RF_Handle_struct;

/*  
 *  无线模块的驱动函数表
 */
typedef struct{
    void (*IO_Init)(struct _HARDWARE_RF_Handle_struct *);                           //  端口初始化
    void (*IO_DeInit)(struct _HARDWARE_RF_Handle_struct *);                         //  端口反初始化
    bool (*Config_Init)(struct _HARDWARE_RF_Handle_struct *, void const * config);  //  配置参数初始化
    bool (*Config_DeInit)(struct _HARDWARE_RF_Handle_struct *);                     //  配置参数反初始化
    bool (*Check_Connect)(struct _HARDWARE_RF_Handle_struct *);                     //  检测与模块之间的通信是否正常
    bool (*Tx)(struct _HARDWARE_RF_Handle_struct *);                                //  发送无线信号
    bool (*Rx)(struct _HARDWARE_RF_Handle_struct *);                                //  接收无线信号
} HARDWARE_RF_DEVICE_FUN_Typedefstruct;

//  无线模块的类型
typedef enum {
    RF_MODE_SX1278 ,    //  必须使用SX1278的配置，配置参数可以指定，也可以选择默认参数
    RF_MODE_SI4432 ,    //  必须使用SI4432的配置，配置参数可以指定，也可以选择默认参数
    RF_MODE_AUTO ,      //  全自动识别无线模块（放在最后一个枚举上，特殊意义）
} HARDWARE_RF_MODE_Typedefenum ;

//  无线模块的句柄
struct _HARDWARE_RF_Handle_struct {
    //  通用的参数
    struct {
        void * data ;       //  数据指针
        uint8_t len;        //  待发送的数据长度
        uint32_t fre ;      //  使用的频率
        uint8_t const * key ;     //  密钥
        uint8_t key_len ;   //  密钥长度
        bool ( * begin ) ( struct _HARDWARE_RF_Handle_struct * handle ) ; //  动作开始_回调函数，返回true，则继续运行，否则发送失败
        bool ( * done ) ( struct _HARDWARE_RF_Handle_struct * handle ) ;  //  动作完成_回调函数，异步中断
    } tx;
    struct {
        void * data ;       //  数据指针
        uint8_t len;        //  待接收的数据长度
        uint32_t fre ;      //  使用的频率
        uint8_t const * key ;     //  密钥
        uint8_t key_len ;   //  密钥长度
        uint8_t RSSI;       //  最后一包无线信号的强度
        uint8_t SNR;        //  最后一包的信噪比估值
        uint8_t Signal_level;   //  预估的信号强度等级
        uint8_t heart;      //  每收到一包无线信号，心跳都会自增1
        bool ( * begin ) ( struct _HARDWARE_RF_Handle_struct * handle ) ; //  动作开始_回调函数，返回true，则继续运行，否则发送失败
        bool ( * done ) ( struct _HARDWARE_RF_Handle_struct * handle ) ;  //  动作完成_回调函数，异步中断
    } rx ;
    
    void (*delay_ms)(uint32_t ms); //   延时函数，可以外部指定，若为空指针，则使用默认的延时函数
    
    //  特殊参数
    HARDWARE_RF_MODE_Typedefenum RF_MODE;
} ;
typedef struct _HARDWARE_RF_Handle_struct HARDWARE_RF_Handle_typedefstruct ; 

//  无线模块的实际控制函数
struct _HARDWARE_RF_FUN_struct{
    bool ( * Init ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;         //  初始化无线模块
    bool ( * DeInit ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;       //  反初始化无线模块
    bool ( * Tx ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;           //  无线发送数据，异步，会触发中断回调
    bool ( * Rx ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;           //  无线接收数据，异步，会触发中断回调
    bool ( * Sleep ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;        //  无线模块设置为睡眠模式
    bool ( * Find ) ( HARDWARE_RF_Handle_typedefstruct * handle ) ;         //  检测无线模块是否连接正常
} ;
typedef const struct _HARDWARE_RF_FUN_struct HARDWARE_RF_FUN_typestruct;
extern HARDWARE_RF_FUN_typestruct HARDWARE_RF_FUN;  // RF 相关的函数指针结构体

#endif
