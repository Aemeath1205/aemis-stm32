#include "app.h"


void Bsp_Ili9341_Lcd_Init(void)
{
    ili9341_config_t config = 
    {
    .base = {
            .dir = DIR_XY_LRUD,
            .width = LCD_WIDTH,
            .height = LCD_HEIGHT,

            .rst_port = LCD_RST_GPIO_PORT,
            .rst_pin = LCD_RST_PIN,
            .rst_pin_used = true,

            .bl_port = LCD_BL_GPIO_PORT,
            .bl_pin = LCD_BL_PIN,
            .bl_pin_used = true,

            .bl_ctrl_mode = 1,
            .if_type = 1,

            .invert_color = true
            }
    };
    Ili9341_Init(&config);
}