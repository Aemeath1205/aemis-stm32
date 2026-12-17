#include "app.h"

static xpt2046_handle_t htouch;

/// @brief 初始化
/// @param handle 句柄
bool App_Xpt2046_Tp_Init(SPI_HandleTypeDef* hspi)
{
    if(SUCCESS == Xpt2046_Init(&htouch, hspi, XPT2046_CS_PORT, XPT2046_CS_PIN,
                  XPT2046_IRQ_PORT, XPT2046_IRQ_PIN, 
                  XPT2046_BUSY_PORT, XPT2046_BUSY_PIN))
                  return true;

    return false;
}

/// @brief 设置板级的触摸屏初始化函数
/// @param width  屏幕宽度
/// @param height 高度
/// @param x_min  ADC读取到的x轴最小值
/// @param x_max  ...
/// @param y_min  ...
/// @param y_max  ...
void App_Xpt2046_Tp_Set_Calib_Params(uint16_t width,uint16_t height,
                                     uint16_t x_min, uint16_t x_max,
                                     uint16_t y_min, uint16_t y_max)
{
    Touch_Rtp_Calib_Set(&(htouch.cal), width, height, 
                        x_min, x_max, y_min, y_max);
}

/// @brief 读取坐标
/// @param x 读到的x坐标
/// @param y ...
/// @return 
bool App_Xpt2046_Tp_Read(uint16_t* x, uint16_t* y)
{
    uint16_t raw_x = 0;
    uint16_t raw_y = 0;
    if(false == Xpt2046_Read_Raw(&htouch, &raw_x, &raw_y))
        return false;

    Touch_Rtp_Xy_Transform(&(htouch.cal), raw_x, raw_y, x, y);
    return true;
}

/// @brief 是否被按下
/// @param  
/// @return 
bool App_Xpt2046_Tp_Is_Pressed(void)
{
    return Xpt2046_Is_Press(&htouch);
}