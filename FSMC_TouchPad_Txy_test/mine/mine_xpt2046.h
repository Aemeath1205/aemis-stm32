#pragma once

#include "stm32f1xx_hal.h"
#include "stdint.h"
#include <stdbool.h>
#include "error_type.h"

#define MINE_XPT2046_CMD_X_POS 0x90
#define MINE_XPT2046_CMD_Y_POS 0xD0
#define MINE_READ_TIMES 5 //重复读取的次数                   

typedef struct
{
    //spi which used
    SPI_HandleTypeDef* hspi;

    //chose ship gpio
    GPIO_TypeDef* cs_gpio_port;
    uint16_t cs_gpio_pin;

    //data read available interrupt gpio
    GPIO_TypeDef* irq_gpio_port;
    uint16_t irq_gpio_pin;

    //check if busy gpio
    GPIO_TypeDef* bs_gpio_port;
    uint16_t bs_gpio_pin;
    bool bs_is_used;

    //if init done
    bool is_init;
}mine_xpt2046_t;

/// @brief 初始化函数
/// @param hxpt 
/// @param hspi 
/// @param cs_port 
/// @param cs_pin 
/// @param irq_port 
/// @param irq_pin 
/// @param bs_port 
/// @param bs_pin 
/// @return 
int32_t Mine_Xpt2046_Init(mine_xpt2046_t* hxpt, SPI_HandleTypeDef* hspi,
                          GPIO_TypeDef* cs_port, uint16_t cs_pin,
                          GPIO_TypeDef* irq_port, uint16_t irq_pin,
                          GPIO_TypeDef* bs_port, uint16_t bs_pin,
                          bool bs_used);

/// @brief 检测屏幕是否被触摸
/// @param hxpt 
/// @return 
bool Mine_Xpt2046_Is_Pressed(mine_xpt2046_t* hxpt);

/// @brief 读取原始ADC转化的值（待转化）
/// @param hxpt 
/// @param x 读到的x轴值
/// @param y 读到的y轴值
/// @return 
bool Mine_Xpt2046_Read_Raw_Date(mine_xpt2046_t* hxpt,
                                uint16_t* x, uint16_t* y);
