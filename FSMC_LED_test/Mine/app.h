#pragma once
#include "ili9341_8080.h"
#define LCD_WIDTH 240
#define LCD_HEIGHT 320

#define LCD_RST_GPIO_PORT GPIOB
#define LCD_RST_PIN GPIO_PIN_6

#define LCD_BL_GPIO_PORT GPIOB
#define LCD_BL_PIN GPIO_PIN_8

void Bsp_Ili9341_Lcd_Init(void);