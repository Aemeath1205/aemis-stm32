#include "app.h"

/// @brief 初始化
/// @param handle 句柄
bool App_Xpt2046_Tp_Init(xpt2046_handle_t* handle, 
                        SPI_HandleTypeDef* hspi)
{
    if(SUCCESS == Xpt2046_Init(handle, hspi, XPT2046_CS_PORT, XPT2046_CS_PIN,
                  XPT2046_IRQ_PORT, XPT2046_IRQ_PIN, 
                  XPT2046_BUSY_PORT, XPT2046_BUSY_PIN))
                  return true;

    return false;
}