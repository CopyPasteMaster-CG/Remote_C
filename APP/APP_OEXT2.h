
#ifndef __APP_OEXT2_H__
#define __APP_OEXT2_H__

#include "APP.h"

struct _APP_OEXT2_DATA_struct {
    uint8_t buf [ 256 ] ;
    uint8_t long_connect;
    uint32_t last_tick;
} ;
typedef struct _APP_OEXT2_DATA_struct APP_OEXT2_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_OEXT2 ;



#define APP_OEXT2__KEY_BeiYong1             (-1+ 1) //  备用1
#define APP_OEXT2__KEY_BeiYong2             (-1+ 2) //  备用2
#define APP_OEXT2__KEY_BeiYong3             (-1+ 3) //  备用3
#define APP_OEXT2__KEY_BeiYong4             (-1+ 4) //  备用4
#define APP_OEXT2__KEY_BeiYong5             (-1+13) //  备用5
#define APP_OEXT2__KEY_BeiYong6             (-1+14) //  备用6
#define APP_OEXT2__KEY_BeiYong7             (-1+ 5) //  备用7
#define APP_OEXT2__KEY_BeiYong8             (-1+ 6) //  备用8
#define APP_OEXT2__KEY_CheZaiDianYvan       (-1+15) //  车载电源
#define APP_OEXT2__KEY_FaDongJiQiDong       (-1+16) //  发动机启动
#define APP_OEXT2__KEY_FaDongJiTingZhi      (-1+17) //  发动机停止
#define APP_OEXT2__KEY_QianDaDeng           (-1+12) //  前大灯
#define APP_OEXT2__KEY_GongZuoDeng          (-1+11) //  工作灯
#define APP_OEXT2__KEY_XiuPo                (-1+10) //  修坡 
#define APP_OEXT2__KEY_YeYaGao              (-1+ 9) //  液压搞
#define APP_OEXT2__KEY_GaoSu                (-1+ 8) //  高速
#define APP_OEXT2__KEY_XianDao              (-1+ 7) //  先导
#define APP_OEXT2__KEY_FangDa               (-1+20) //  放大
#define APP_OEXT2__KEY_SuoXiao              (-1+21) //  缩小
#define APP_OEXT2__KEY_PoSui                (-1+18) //  破碎
#define APP_OEXT2__KEY_LaBa                 (-1+19) //  喇叭

#define APP_OEXT2__ADC_DouGan               8       //  斗杆伸/缩       伸-FF
#define APP_OEXT2__ADC_PingTai              7       //  平台左/右旋      右
#define APP_OEXT2__ADC_DongBi               10      //  动臂升/降       降
#define APP_OEXT2__ADC_ChanDou              9       //  铲斗挖/放       放
#define APP_OEXT2__ADC_YTFuYang             14      //  云台上仰/下俯     上
#define APP_OEXT2__ADC_YTZhuan              13      //  云台左/右转      右
#define APP_OEXT2__ADC_QianHou              12      //  前进/后退       前
#define APP_OEXT2__ADC_ZuoYou               11      //  左/右转        右
#define APP_OEXT2__ADC_ZhuanSu              15      //  发动机转速

#define APP_OEXT2__LCD_PoDu_L               19      //  坡度-低字节
#define APP_OEXT2__LCD_PoDu_H               20      //  坡度-高字节

#endif
