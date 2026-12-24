
#include "MIDDLE_RING.h"

#include "string.h"

static const size_t magic_value_to_validity = 0x86700808;   //  用来判定有效性的数字，只要目标数据是这个数字，就代表有效

//  初始化
bool MIDDLE_RING_Init ( MIDDLE_RING_HANDLE_typedefstruct * handle )
{
    //  已经被初始化过了，不用重新初始化
    if(handle->validity == magic_value_to_validity){
        return false;
    }
    
    //  参数表为NULL，无效
    if(handle->config == NULL){
        goto check_error;
    }
    
    //  数据存储区为NULL，无效
    if(handle->config->buffer == NULL){
        goto check_error;
    }
    
    //  元素尺寸不足，无效
    if(handle->config->size <= 0){
        goto check_error;
    }
    
    //  元素个数尺寸不足，无效，最少有两个元素
    if(handle->config->max <= 1){
        goto check_error;
    }
    
    if(0){
        check_error:
        handle->validity = !magic_value_to_validity;
        return false;
    }
    
    handle->in_point = handle->out_point;
    handle->validity = magic_value_to_validity;
    return true;
}

bool MIDDLE_RING_DeInit ( MIDDLE_RING_HANDLE_typedefstruct * handle )             //  反初始化缓冲区
{
    if(handle->validity == magic_value_to_validity){
        handle->validity = !magic_value_to_validity;
        return true;
    } 
    
    return false;
}


bool MIDDLE_RING_CheckEmpty ( MIDDLE_RING_HANDLE_typedefstruct * handle )
{
    if(handle->validity == magic_value_to_validity){
        return handle->in_point == handle->out_point;
    }
    return false;
}

bool MIDDLE_RING_CheckFull ( MIDDLE_RING_HANDLE_typedefstruct * handle )
{
    if(handle->validity == magic_value_to_validity){
        return ((handle->in_point+1)%handle->config->max) == handle->out_point;
    }
    return false;
}

bool MIDDLE_RING_In ( MIDDLE_RING_HANDLE_typedefstruct * handle , void * const data )
{
    if(handle->validity == magic_value_to_validity){
        size_t temp;
        temp = (handle->in_point+1)%handle->config->max;
        if(temp != handle->out_point){
            char (*point)[handle->config->size];    //  一个变长数组的指针，变长数组的大小等同于单个元素的尺寸大小
            point=handle->config->buffer;
            memcpy( point[temp],  data, handle->config->size);
            handle->in_point = temp;
            return true;
        }
    }
    return false;
}


bool MIDDLE_RING_Out ( MIDDLE_RING_HANDLE_typedefstruct * handle , void * data )
{
    if(handle->validity == magic_value_to_validity){
        size_t temp;
        temp = (handle->out_point+1)%handle->config->max;
        if(handle->out_point != handle->in_point){
            char (*point)[handle->config->size];    //  一个变长数组的指针，变长数组的大小等同于单个元素的尺寸大小
            point=handle->config->buffer;
            memcpy( data, point[temp],  handle->config->size);
            handle->out_point = temp;
            return true;
        }
    }

    return false;
}


size_t MIDDLE_RING_Using(MIDDLE_RING_HANDLE_typedefstruct * handle)
{
    return (handle->in_point+handle->config->max-handle->out_point)%handle->config->max;
}
bool MIDDLE_RING_Read(MIDDLE_RING_HANDLE_typedefstruct * handle, size_t offset, void * read)
{
    if( (handle->validity == magic_value_to_validity)
    &&  (offset<((handle->in_point+handle->config->max-handle->out_point)%handle->config->max))){
        char (*point)[handle->config->size];    //  一个变长数组的指针，变长数组的大小等同于单个元素的尺寸大小
        point=handle->config->buffer;
        memcpy( read, point[(handle->out_point+offset+1)%handle->config->max],  handle->config->size);
        return true;
    }
    
    return false;
}

bool MIDDLE_RING_Remove(MIDDLE_RING_HANDLE_typedefstruct * handle, size_t num)
{
    if(handle->validity == magic_value_to_validity){
        if(handle->in_point!=handle->out_point){
            if(((handle->config->max+handle->in_point-handle->out_point)%handle->config->max)<=num){
                handle->out_point=handle->in_point;
            }else{
                handle->out_point = (handle->out_point+num)%handle->config->max;
            }
        }
        return true;
    }
    
    return false;
}
