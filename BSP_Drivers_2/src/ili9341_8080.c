#include "ili9341_8080.h"
#include "error_type.h"

#define FSMC_BANK_BASE_ADDR ((uint32_t)0x64000000)
#define LCD_CMD_ADDR (FSMC_BANK_BASE_ADDR)
#define LCD_DATA_ADDR (FSMC_BANK_BASE_ADDR + 0x100000)

#define LCD_CMD (*(__IO uint16_t *)LCD_CMD_ADDR)
#define LCD_DATA (*(__IO uint16_t *)LCD_DATA_ADDR)

/////////////////////////////////////////////////////////
static bool is_init = false;
static ili9341_config_t drv_config;
static uint16_t lcd_dir = DIR_XY_LRUD;
static uint16_t lcd_width = 320;
static uint16_t lcd_height = 240;

/////////////////////////////////////////////////////////

static inline void ili9341_write_cmd(uint16_t cmd)
{
    LCD_CMD = cmd;
}

static inline void ili9341_write_data(uint16_t data)
{
    LCD_DATA = data;
}

static inline uint16_t ili9341_read_data(void)
{
    return LCD_DATA;
}

// 硬件复位
static void ili9341_reset(void)
{
    if (!is_init)
        return;
    if (!drv_config.base.rst_pin_used)
        return;

    HAL_GPIO_WritePin(drv_config.base.rst_port, drv_config.base.rst_pin, GPIO_PIN_RESET);
    HAL_Delay(500);
    HAL_GPIO_WritePin(drv_config.base.rst_port, drv_config.base.rst_pin, GPIO_PIN_SET);
    HAL_Delay(500);
}

/////////////////////////////////////////////////////////
// 向gram中写16位数据
// data:写入的颜色数值
void Ili9341_Write_Gram(uint16_t data)
{
    ili9341_write_data(data);
}

// 给LCD发命令来初始化
// 返回 SUCCESS 或 失败原因的编号
int32_t Ili9341_Init(ili9341_config_t *config)
{
    if (config == NULL)
        return -EINVAL;
    memcpy(&drv_config, config, sizeof(ili9341_config_t));

    lcd_dir = config->base.dir;
    lcd_width = config->base.width;
    lcd_height = config->base.height;
    is_init = true;

    /// 硬件复位：将控制器恢复到已知初始状态
    ili9341_reset();

    /// lcd初始化命令序列
    {
        /// [固定逻辑] 初始化序列开始
        ili9341_write_cmd(CMD_POWER_CTRL_B);        ///< 电源控制B
        ili9341_write_data(0x00);                   ///< 总是0x00
        ili9341_write_data(0xC1);                   ///< PC=C1
        ili9341_write_data(0x30);                   ///< DC=30
        ili9341_write_cmd(CMD_POWER_ON_SEQ_CTRL);   ///< 上电序列控制
        ili9341_write_data(0x64);                   ///< CP1=64
        ili9341_write_data(0x03);                   ///< CP23=03
        ili9341_write_data(0x12);                   ///< VCL=12
        ili9341_write_data(0x81);                   ///< DDVDH=81
        ili9341_write_cmd(CMD_DRV_TIMING_CTRL_A);   ///< 驱动时序控制A
        ili9341_write_data(0x85);                   ///< CR=85
        ili9341_write_data(0x00);                   ///< EQ=00
        ili9341_write_data(0x78);                   ///< PC=78
        ili9341_write_cmd(CMD_POWER_CTRL_A);        ///< 电源控制A
        ili9341_write_data(0x39);                   ///< VRH=39
        ili9341_write_data(0x2C);                   ///< VCM=2C
        ili9341_write_data(0x00);                   ///< AVDD=00
        ili9341_write_data(0x34);                   ///< AP=34
        ili9341_write_data(0x02);                   ///< SAP=02
        ili9341_write_cmd(CMD_PUMP_RATIO_CTRL);     ///< 泵⽐控制
        ili9341_write_data(0x20);                   ///< DDVDH=2xVCI
        ili9341_write_cmd(CMD_DRV_TIMING_CTRL_B);   ///< 驱动时序控制B
        ili9341_write_data(0x00);                   ///< Gate driver timing
        ili9341_write_data(0x00);                   ///< Pre-charge timing
        ili9341_write_cmd(CMD_POWER_CTRL_1);        ///< 电源控制1
        ili9341_write_data(0x23);                   ///< VRH[5:0] (GVDD) = 4.6V
        ili9341_write_cmd(CMD_POWER_CTRL_2);        ///< 电源控制2
        ili9341_write_data(0x10);                   ///< SAP[2:0];BT[3:0] (VGH,VGL)
        ili9341_write_cmd(CMD_VCOM_CTRL_1);         ///< VCOM 控制 1
        ili9341_write_data(0x3e);                   ///< VMH
        ili9341_write_data(0x28);                   ///< VML
        ili9341_write_cmd(CMD_VCOM_CTRL_2);         ///< VCOM 控制 2
        ili9341_write_data(0x86);                   ///< VCOMH=VMH-58, VCOML=VML-58
        ili9341_write_cmd(CMD_MEM_ACCESS_CTRL);     ///< 存储器访问控制
        ili9341_write_data(MADCTL_MX | MADCTL_BGR); ///< 设置扫描⽅向和颜⾊格式(BGR)
        ili9341_write_cmd(CMD_PIXEL_FORMAT);        ///< 像素格式设置
        ili9341_write_data(0x55);                   ///< 设置为 16bpp (RGB565)
        ili9341_write_cmd(CMD_FR_CTRL_NORMAL);      ///< 正常模式下的帧率控制
        ili9341_write_data(0x00);                   ///< Division ratio
        ili9341_write_data(0x18);                   ///< 帧率 79Hz
        ili9341_write_cmd(CMD_DISP_FUNC_CTRL);      ///< 显⽰功能控制
        ili9341_write_data(0x08);                   ///< 扫描周期
        ili9341_write_data(0x82);                   ///< ⾏扫描起始
        ili9341_write_data(0x27);                   ///< 显⽰⾏数
        ili9341_write_cmd(CMD_ENABLE_3G);           ///< 使能 3G
        ili9341_write_data(0x00);                   ///< 禁⽤ 3G 功能
        ili9341_write_cmd(CMD_GAMMA_SET);           ///< Gamma 设置
        ili9341_write_data(0x01);                   ///< 选择 Gamma 曲线 1
        ///< 正 Gamma 校正
        ili9341_write_cmd(CMD_POS_GAMMA); ///< 设置正 Gamma
        ili9341_write_data(0x0F);         ///< PGC 1
        ili9341_write_data(0x31);         ///< PGC 2
        ili9341_write_data(0x2B);         ///< PGC 3
        ili9341_write_data(0x0C);         ///< PGC 4
        ili9341_write_data(0x0E);         ///< PGC 5
        ili9341_write_data(0x08);         ///< PGC 6
        ili9341_write_data(0x4E);         ///< PGC 7
        ili9341_write_data(0xF1);         ///< PGC 8
        ili9341_write_data(0x37);         ///< PGC 9
        ili9341_write_data(0x07);         ///< PGC 10
        ili9341_write_data(0x10);         ///< PGC 11
        ili9341_write_data(0x03);         ///< PGC 12
        ili9341_write_data(0x0E);         ///< PGC 13
        ili9341_write_data(0x09);         ///< PGC 14
        ili9341_write_data(0x00);         ///< PGC 15
        ///< 负 Gamma 校正
        ili9341_write_cmd(CMD_NEG_GAMMA); ///< 设置负 Gamma
        ili9341_write_data(0x00);         ///< NGC 1
        ili9341_write_data(0x0E);         ///< NGC 2
        ili9341_write_data(0x14);         ///< NGC 3
        ili9341_write_data(0x03);         ///< NGC 4
        ili9341_write_data(0x11);         ///< NGC 5
        ili9341_write_data(0x07);         ///< NGC 6
        ili9341_write_data(0x31);         ///< NGC 7
        ili9341_write_data(0xC1);         ///< NGC 8
        ili9341_write_data(0x48);         ///< NGC 9
        ili9341_write_data(0x08);         ///< NGC 10
        ili9341_write_data(0x0F);         ///< NGC 11
        ili9341_write_data(0x0C);         ///< NGC 12
        ili9341_write_data(0x31);         ///< NGC 13
        ili9341_write_data(0x36);         ///< NGC 14
        ili9341_write_data(0x0F);         ///< NGC 15
    }

    /// [微调代码] 根据配置设置颜⾊反转模式
    if (drv_config.base.invert_color)
    {
        ili9341_write_cmd(CMD_DISP_INV_ON);
    }
    else
    {
        ili9341_write_cmd(CMD_DISP_INV_OFF);
    }

    /// 退出睡眠模式并等待稳定
    ili9341_write_cmd(CMD_SLEEP_OUT);
    HAL_Delay(120); // 等待控制器内部电源、时钟与驱动稳定

    /// 打开显⽰
    ili9341_write_cmd(CMD_DISP_ON);

    /// 如果配置了背光引脚，则打开背光
    if (drv_config.base.bl_pin_used)
    {
        HAL_GPIO_WritePin(drv_config.base.bl_port, drv_config.base.bl_pin,
                          GPIO_PIN_SET);
    }
    // [固定逻辑结束]

    /// 设置默认⽅向并清屏
    Ili9341_Set_Direction(lcd_dir);
    Ili9341_Clear(BLACK);
    return SUCCESS;
}

// 要绘制的矩形区域
// x0 左上角横坐标 y0 左上角纵坐标
// 返回 SUCCESS 或 失败编号
int32_t Ili9341_Set_Window(uint16_t x0, uint16_t y0,
                           uint16_t width, uint16_t height)
{
    if (!is_init)
        return -ENODEV;

    uint16_t x1 = x0 + width - 1;
    uint16_t y1 = y0 + height - 1;
    if (x0 >= lcd_width || y0 >= lcd_height || x1 >= lcd_width || y1 >= lcd_height)
    {
        return -EINVAL;
    }
    // 列
    ili9341_write_cmd(CMD_COL_ADDR_SET);
    ili9341_write_data(x0 >> 8);
    ili9341_write_data(x0 & 0xFF);
    ili9341_write_data(x1 >> 8);
    ili9341_write_data(x1 & 0xFF);
    // 行
    ili9341_write_cmd(CMD_PAGE_ADDR_SET);
    ili9341_write_data(y0 >> 8);
    ili9341_write_data(y0 & 0xFF);
    ili9341_write_data(y1 >> 8);
    ili9341_write_data(y1 & 0xFF);

    ili9341_write_cmd(CMD_MEM_WRITE);
    return SUCCESS;
}

// 指定颜色来填充整个屏幕
// 测试屏幕显示效果
void Ili9341_Clear(uint16_t color)
{
    uint32_t pixel_count = (uint32_t)lcd_width * (uint32_t)lcd_height;
    Ili9341_Set_Window(0, 0, lcd_width, lcd_height);
    for (uint32_t i = 0; i < pixel_count; i++)
    {
        ili9341_write_data(color);
    }
}

// 指定颜色来填充指定区域
int32_t Ili9341_Fill(uint16_t x0, uint16_t y0,
                     uint16_t width, uint16_t height, uint16_t color)
{
    uint16_t x1 = x0 + width - 1;
    uint16_t y1 = y0 + height - 1;
    if (x0 >= lcd_width || y0 >= lcd_height || x1 >= lcd_width || y1 >= lcd_height)
    {
        return -EINVAL;
    }

    uint32_t pixel_count = (uint32_t)width * (uint32_t)height;
    Ili9341_Set_Window(x0, y0, width, height);
    for (uint32_t i = 0; i < pixel_count; i++)
    {
        ili9341_write_data(color);
    }
    return SUCCESS;
}

// 设置LCD的显示方向
void Ili9341_Set_Direction(uint8_t dir)
{
    lcd_dir = dir;
    ili9341_write_cmd(CMD_MEM_ACCESS_CTRL);

    switch (dir)
    {
    case DIR_XY_LRUD: // 从左到右, 从上到下
        ili9341_write_data(MADCTL_MX | MADCTL_BGR);
        lcd_width = drv_config.base.width;
        lcd_height = drv_config.base.height;
        break;
    case DIR_XY_RLUD: // 从右到左, 从上到下
        ili9341_write_data(MADCTL_MY | MADCTL_BGR);
        lcd_width = drv_config.base.width;
        lcd_height = drv_config.base.height;
        break;
    case DIR_XY_LRDU: // 从左到右, 从下到上
        ili9341_write_data(MADCTL_BGR);
        lcd_width = drv_config.base.width;
        lcd_height = drv_config.base.height;
        break;
    case DIR_XY_RLDU: // 从右到左, 从下到上
        ili9341_write_data(MADCTL_MX | MADCTL_MY | MADCTL_BGR);
        lcd_width = drv_config.base.width;
        lcd_height = drv_config.base.height;
        break;

    case DIR_YX_LRUD: // 从上到下, 从左到右 (旋转90度)
        ili9341_write_data(MADCTL_MV | MADCTL_BGR);
        lcd_width = drv_config.base.height; // 交换宽⾼
        lcd_height = drv_config.base.width;
        break;
    case DIR_YX_RLUD: // 从上到下, 从右到左 (旋转90度)
        ili9341_write_data(MADCTL_MY | MADCTL_MV | MADCTL_BGR);
        lcd_width = drv_config.base.height; // 交换宽⾼
        lcd_height = drv_config.base.width;
        break;
    case DIR_YX_LRDU: // 从下到上, 从左到右 (旋转90度)
        ili9341_write_data(MADCTL_MX | MADCTL_MV | MADCTL_BGR);
        lcd_width = drv_config.base.height; // 交换宽⾼
        lcd_height = drv_config.base.width;
        break;
    case DIR_YX_RLDU: // 从下到上, 从右到左 (旋转90度)
        ili9341_write_data(MADCTL_MX | MADCTL_MY | MADCTL_MV | MADCTL_BGR);
        lcd_width = drv_config.base.height; // 交换宽⾼
        lcd_height = drv_config.base.width;
        break;
    default:
        break;
    }
}


//开启lcd显示
void Ili9341_Display_On(void)
{
    ili9341_write_cmd(CMD_DISP_ON);
}

//关闭lcd显示
void Ili9341_Display_Off(void)
{
    ili9341_write_cmd(CMD_DISP_OFF);
}

//获取当前lcd的宽度高度
uint16_t Ili9341_Get_Width(void)
{
    return lcd_width;
}

uint16_t Ili9341_Get_Height(void)
{
    return lcd_height;
}
