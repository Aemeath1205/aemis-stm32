#pragma once

#include "xpt2046.h"

#define XPT2046_CS_PORT   GPIOE
#define XPT2046_CS_PIN    GPIO_PIN_4
#define XPT2046_IRQ_PORT  GPIOE
#define XPT2046_IRQ_PIN   GPIO_PIN_2
#define XPT2046_BUSY_PORT NULL
#define XPT2046_BUSY_PIN  0

/// @brief 初始化
/// @param handle 句柄
bool App_Xpt2046_Tp_Init(xpt2046_handle_t* handle, 
                        SPI_HandleTypeDef* hspi);
