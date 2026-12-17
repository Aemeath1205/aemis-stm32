#include "touch_rtp_calib.h"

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
                        uint16_t y_min, uint16_t y_max)
{
    if(pcal == NULL) return;

    pcal->width   = width;
    pcal->height  = height;
    
    if(x_max == x_min) x_max++;
    if(y_max == y_min) y_max++;
    pcal->x_scale = (float)width  / (float)(x_max - x_min);
    pcal->y_scale = (float)height / (float)(y_max - y_min);

    pcal->x_offset = x_min;
    pcal->y_offset = y_min;

    pcal->flag = RTP_CALIB_FLAG;
}

/// @brief 转换屏幕坐标
/// @param pcal 
/// @param raw_x 原始ADC度数
/// @param raw_y ...
/// @param out_x 输出实际坐标
/// @param out_y ...
void Touch_Rtp_Xy_Transform(rtp_calibration_t* pcal,
                           uint16_t raw_x, uint16_t raw_y,
                           uint16_t* out_x, uint16_t* out_y)
{
    if(pcal == NULL || pcal->flag != RTP_CALIB_FLAG)
    {
        *out_x = raw_x;
        *out_y = raw_y;
        return;
    }

    int32_t x = (int32_t)(raw_x - pcal->x_offset) * pcal->x_scale;
    int32_t y = (int32_t)(raw_y - pcal->y_offset) * pcal->y_scale;
    if(x < 0) x = 0;
    if(x > pcal->width) x = pcal->width;
    if(y < 0) y = 0;
    if(y > pcal->height) y = pcal->height;

    *out_x = x;
    *out_y = y;
}