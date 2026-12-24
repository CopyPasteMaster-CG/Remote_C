
#ifndef __MIDDLE_RING_H__
#define __MIDDLE_RING_H__

#include "stdint.h"
#include "stdbool.h"
#include "stdio.h"


typedef struct{
    //  需要自行初始化，创建时需要立即初始化，禁止二次修改
    void * const buffer ;   //  数据存放地址，数据在存取时，总是先操作完数据后再改变标志
    size_t const size ;     //  单个元素的尺寸大小
    size_t const max ;      //  元素的最大数量，最少是两个，有一个在这个模型中作为缓存
}MIDDLE_RING_CONFIG_typedefstruct;

//  应用的句柄
typedef struct {
    MIDDLE_RING_CONFIG_typedefstruct const * const config ; //  运行前指定参数，必须一开始就全部完成初始化
    
    size_t validity;
    size_t in_point;
    size_t out_point;
}MIDDLE_RING_HANDLE_typedefstruct;

bool MIDDLE_RING_Init ( MIDDLE_RING_HANDLE_typedefstruct * handle ) ;                   //  初始化缓冲区
bool MIDDLE_RING_DeInit ( MIDDLE_RING_HANDLE_typedefstruct * handle ) ;                 //  反初始化缓冲区
bool MIDDLE_RING_CheckEmpty ( MIDDLE_RING_HANDLE_typedefstruct * handle ) ;             //  判断是否为空
bool MIDDLE_RING_CheckFull ( MIDDLE_RING_HANDLE_typedefstruct * handle ) ;              //  判断是否满
bool MIDDLE_RING_In ( MIDDLE_RING_HANDLE_typedefstruct * handle , void * const data ) ; //  一组数据加入缓冲区
bool MIDDLE_RING_Out ( MIDDLE_RING_HANDLE_typedefstruct * handle , void * data ) ;      //  从缓冲区读取一组数据

size_t MIDDLE_RING_Using(MIDDLE_RING_HANDLE_typedefstruct * handle);                            //  元素使用量
bool MIDDLE_RING_Read(MIDDLE_RING_HANDLE_typedefstruct * handle, size_t offset, void * read);   //  读取元素的数据，offset是相对于out_point指针来说的
bool MIDDLE_RING_Remove(MIDDLE_RING_HANDLE_typedefstruct * handle, size_t num);                 //  从环形缓冲区中移除元素



#endif
