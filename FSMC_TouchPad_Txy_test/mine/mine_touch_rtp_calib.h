#pragma once

#include <stdint.h>
#include "stm32f1xx_hal.h"
#include <stdbool.h>
#include "error_type.h"

typedef struct
{
    uint16_t lcd_width;
    uint16_t lcd_height;

    uint16_t x_offset;
    uint16_t y_offset;

    float x_scale;
    float y_scale;

    bool is_calib;
}mine_touch_rtp_calib_t;

/// @brief 设置校准参数
/// @param hcalib 
/// @param width  lcd width
/// @param height lcd height
/// @param x_min  adc min x
/// @param x_max  adc max x
/// @param y_min  adc min y
/// @param y_max  adc max y
int16_t Mine_Touch_Rtp_Calib_Set(mine_touch_rtp_calib_t* hcalib, 
                                uint16_t width, uint16_t height,
                                uint16_t x_min, uint16_t x_max,
                                uint16_t y_min, uint16_t y_max);

/// @brief 转化数据
/// @param hcalib 
/// @param raw_x 原始
/// @param raw_y ...
/// @param out_x 输出
/// @param out_y ...
/// @return 
int16_t Mine_Touch_Rtp_Trans_Data(mine_touch_rtp_calib_t* hcalib,
                              uint16_t raw_x, uint16_t raw_y,
                              uint16_t* out_x, uint16_t* out_y);