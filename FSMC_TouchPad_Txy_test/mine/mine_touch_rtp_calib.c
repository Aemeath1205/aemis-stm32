#include "mine_touch_rtp_calib.h"

/// @brief 设置校准参数
/// @param hcalib
/// @param width  lcd width
/// @param height lcd height
/// @param x_min  adc min x
/// @param x_max  adc max x
/// @param y_min  adc min y
/// @param y_max  adc max y
int16_t Mine_Touch_Rtp_Calib_Set(mine_touch_rtp_calib_t *hcalib,
                                 uint16_t width, uint16_t height,
                                 uint16_t x_min, uint16_t x_max,
                                 uint16_t y_min, uint16_t y_max)
{
    if (!hcalib || !width || !height || !x_max || !y_max ||
        (x_max <= x_min) || (y_max <= y_min))
        return -EINVAL;

    hcalib->lcd_width = width;
    hcalib->lcd_height = height;

    hcalib->x_offset = x_min;
    hcalib->y_offset = y_min;

    hcalib->x_scale = (float)width / (float)(x_max - x_min);
    hcalib->y_scale = (float)height / (float)(y_max - y_min);

    hcalib->is_calib = true;

    return SUCCESS;
}

/// @brief 转化数据
/// @param hcalib
/// @param raw_x 原始
/// @param raw_y ...
/// @param out_x 输出
/// @param out_y ...
/// @return
int16_t Mine_Touch_Rtp_Trans_Data(mine_touch_rtp_calib_t *hcalib,
                                  uint16_t raw_x, uint16_t raw_y,
                                  uint16_t *out_x, uint16_t *out_y)
{
    // if(!hcalib|| !hcalib->is_calib|| !out_x|| !out_y)
    // {
    //     *out_x = raw_x;
    //     *out_y = raw_y;
    //     return -EINVAL;
    // }
    if (!hcalib || !out_x || !out_y)
        return -EINVAL;
    if (!hcalib->is_calib)
    {
        *out_x = raw_x;
        *out_y = raw_y;
        return -EINVAL;
    }

    int32_t tmp_x = (raw_x - hcalib->x_offset) * hcalib->x_scale;
    int32_t tmp_y = (raw_y - hcalib->y_offset) * hcalib->y_scale;
    if (tmp_x < 0)
        tmp_x = 0;
    if (tmp_y < 0)
        tmp_y = 0;
    if (tmp_x > hcalib->lcd_width)
        tmp_x = hcalib->lcd_width;
    if (tmp_y > hcalib->lcd_height)
        tmp_y = hcalib->lcd_height;

    *out_x = tmp_x;
    *out_y = tmp_y;
    return SUCCESS;
}