
#ifndef __APP_RF_H__
#define __APP_RF_H__

#include "APP.h"
struct _APP_RF_DATA_struct {
    uint8_t buf[32];        //  
    uint8_t long_connect;   //  
    uint8_t PD;             //  
    uint8_t DZM[4];         //  
    uint32_t rx_tick;       //  
} ;
typedef struct _APP_RF_DATA_struct APP_RF_DATA_typedefstruct ;

extern APP_HANDLE_typedefstruct APP_HANDLE_RF ;

#define APP_RF__KEY_LaBa                (-1+ 1)     //  喇叭
#define APP_RF__KEY_B1                  (-1+ 2)     //  B1
#define APP_RF__KEY_BeiYong2            (-1+ 3)     //  备用2
#define APP_RF__KEY_ZhengJiShangDian    (-1+ 4)     //  整机上电
#define APP_RF__KEY_GongZuoDeng         (-1+ 5)     //  工作灯
#define APP_RF__KEY_XianDaoFa           (-1+ 6)     //  先导阀
#define APP_RF__KEY_FaDongJiQiDong      (-1+ 7)     //  发动机启动
#define APP_RF__KEY_FaDongJiTingZhi     (-1+ 8)     //  发动机停止
#define APP_RF__KEY_ZuoYeGaoSu          (-1+ 9)     //  作业高速
#define APP_RF__KEY_XingZouGaoSu        (-1+10)     //  行走高速
#define APP_RF__KEY_BeiYong1            (-1+11)     //  备用1
#define APP_RF__KEY_Zuo                 (-1+12)     //  左手柄按钮，无印字
#define APP_RF__KEY_You                 (-1+13)     //  右手柄按钮，液压镐



#define APP_RF__ADC_DouGanShenSuo           ( 8)    //  斗杆伸/缩           伸-FF
#define APP_RF__ADC_ZuoYouHuiZhuan          ( 7)    //  左/右回转           右-FF
#define APP_RF__ADC_ZuoLvDaiQianJinHouTui   (11)    //  左履带前进/后退        前-ff
#define APP_RF__ADC_YouLvDaiQianJinHouTui   (12)    //  右履带前进/后退        前-ff
#define APP_RF__ADC_DongBiShengJiang        (10)    //  动臂升/降           降-ff
#define APP_RF__ADC_ChanDouWaXie            ( 9)    //  铲斗挖/卸           卸-ff
#define APP_RF__ADC_YouMen                  (13)    //  油门              电位器

bool APP_RF_to_key(APP_RF_DATA_typedefstruct * in, uint32_t key);
#endif
