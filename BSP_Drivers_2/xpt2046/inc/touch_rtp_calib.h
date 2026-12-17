#pragma once
#include "stdint.h"
#include "stm32f1xx_hal.h"

#define RTP_CALIB_FLAG 0x5AA5

typedef struct
{
    uint16_t width;
    uint16_t height;

    int16_t x_offset;
    int16_t y_offset;
    
    float x_scale;
    float y_scale;

    //校准状态
    uint32_t flag;
}rtp_calibration_t;

/// @brief 设置触摸屏的校准参数（屏幕坐标的转换）
/// @param cal 
/// @param width  屏幕宽度
/// @param height 屏幕高度
/// @param x_min  ADC读取的x方向最小读数
/// @param x_max  ADC读取的x方向最大读数
/// @param y_min  ...
/// @param y_max  ...
void Touch_Rtp_Calib_Set(rtp_calibration_t* pcal,
                        uint16_t width, uint16_t height,
                        uint16_t x_min, uint16_t x_max,
                        uint16_t y_min, uint16_t y_max);

/// @brief 转换屏幕坐标
/// @param pcal 
/// @param raw_x 原始ADC度数
/// @param raw_y ...
/// @param out_x 输出实际坐标
/// @param out_y ...
void Touch_Rtp_Xy_Transform(rtp_calibration_t* pcal,
                           uint16_t raw_x, uint16_t raw_y,
                           uint16_t* out_x, uint16_t* out_y);