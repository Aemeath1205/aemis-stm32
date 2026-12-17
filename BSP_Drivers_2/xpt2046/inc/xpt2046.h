#pragma once

#include "stm32f1xx_hal.h"
#include <stdbool.h>
#include "error_type.h"
#include "touch_rtp_calib.h"

#define XPT2046_CMD_X_POS 0x90
#define XPT2046_CMD_Y_POS 0xD0
#define READ_TIMES 5 //重复读取的次数                   


//xpt2046 配置结构体
typedef struct
{
    SPI_HandleTypeDef* spi_flash;

    //片选
    GPIO_TypeDef* cs_port;
    uint16_t      cs_pin;

    //触摸事件检测
    GPIO_TypeDef* irq_port;
    uint16_t      irq_pin;

    //busy引脚
    GPIO_TypeDef* busy_port;
    uint16_t      busy_pin;

    //触摸屏校准参数
    //todo
    rtp_calibration_t cal;

}xpt2046_handle_t;

int32_t Xpt2046_Init(xpt2046_handle_t* handle, 
                     SPI_HandleTypeDef* spi_flash,
                     GPIO_TypeDef* cs_port,
                     uint16_t cs_pin,
                     GPIO_TypeDef* irq_port,
                     uint16_t irq_pin,
                     GPIO_TypeDef* busy_port,
                     uint16_t busy_pin
                    );

//获取原始坐标值（需转化） 0-4095
bool Xpt2046_Read_Raw(xpt2046_handle_t* handle, uint16_t* x, uint16_t* y);

//检测屏幕是否被触摸
bool Xpt2046_Is_Press(xpt2046_handle_t* handle);

