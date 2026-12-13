#pragma once
#include "mine_ili9341_base.h"

typedef struct
{
    mine_ili9341_base_t base;
}mine_ili9341_8080_t;

//给LCD发命令来初始化
//返回 SUCCESS 或 失败原因的编号
int32_t Mine_Ili9341_Init(mine_ili9341_8080_t* config);

//要绘制的矩形区域
//x0 左上角横坐标 y0 左上角纵坐标
//返回 SUCCESS 或 失败编号
int32_t Mine_Ili9341_Set_Window(uint16_t x0, uint16_t y0, 
                           uint16_t width, uint16_t height);

//向gram中写16位数据
//data:写入的颜色数值
void Mine_Ili9341_Write_Gram(uint16_t data);

//设置LCD的显示方向
void Mine_Ili9341_Set_Direction(uint8_t dir);

//指定颜色来填充整个屏幕
//测试屏幕显示效果
void Mine_Ili9341_Clear(uint16_t color);

//指定颜色来填充指定区域
int32_t Mine_Ili9341_Fill(uint16_t x0, uint16_t y0, 
                  uint16_t width, uint16_t height, uint16_t color);

//开启lcd显示
void Mine_Ili9341_Display_On(void);

//关闭lcd显示
void Mine_Ili9341_Display_Off(void);

//获取当前lcd的宽度高度
uint16_t Mine_Ili9341_Get_Width(void);

uint16_t Mine_Ili9341_Get_Height(void);