#pragma once

#include "xpt2046.h"
#include "touch_rtp_calib.h"

#define XPT2046_CS_PORT   GPIOE
#define XPT2046_CS_PIN    GPIO_PIN_4
#define XPT2046_IRQ_PORT  GPIOE
#define XPT2046_IRQ_PIN   GPIO_PIN_2
#define XPT2046_BUSY_PORT NULL
#define XPT2046_BUSY_PIN  0

/// @brief 初始化
/// @param handle 句柄
bool App_Xpt2046_Tp_Init(SPI_HandleTypeDef* hspi);

/// @brief 设置板级的触摸屏初始化函数
/// @param width  屏幕宽度
/// @param height 高度
/// @param x_min  ADC读取到的x轴最小值
/// @param x_max  ...
/// @param y_min  ...
/// @param y_max  ...
void App_Xpt2046_Tp_Set_Calib_Params(uint16_t width,uint16_t height,
                                     uint16_t x_min, uint16_t x_max,
                                     uint16_t y_min, uint16_t y_max);

/// @brief 读取坐标
/// @param x 读到的x坐标
/// @param y ...
/// @return 
bool App_Xpt2046_Tp_Read(uint16_t* x, uint16_t* y);

/// @brief 是否被按下
/// @param  
/// @return 
bool App_Xpt2046_Tp_Is_Pressed(void);