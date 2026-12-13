#include "mine_ili9341_8080.h"

#define MINE_FSMC_BANK_BASE_ADDR ((uint32_t)0x64000000)
#define MINE_LCD_CMD_ADDR (MINE_FSMC_BANK_BASE_ADDR)
#define MINE_LCD_DATA_ADDR (MINE_FSMC_BANK_BASE_ADDR + 0x100000)

#define MINE_LCD_CMD (*(volatile uint16_t*) MINE_LCD_CMD_ADDR)
#define MINE_LCD_DATA (*(volatile uint16_t*) MINE_LCD_DATA_ADDR)

static bool is_init = false;
static uint32_t g_width = 0;
static uint32_t g_height = 0;
static uint32_t g_dir = DIR_YX_LRUD;
static mine_ili9341_8080_t g_config;

static inline void mine_ili9341_wirte_cmd(uint16_t cmd)
{
    MINE_LCD_CMD = cmd;
}

static inline void mine_ili9341_write_data(uint16_t data)
{
    MINE_LCD_DATA = data;
}

static inline uint16_t mine_ili9341_read_data(void)
{
    return MINE_LCD_DATA;
}

static void mine_ili9341_reset(void)
{
    if(is_init == false || g_config.base.is_res_used == false) return;
    else
    {
        HAL_GPIO_WritePin(g_config.base.res_gpio_port, 
                        g_config.base.res_gpio_pin, GPIO_PIN_RESET);
        HAL_Delay(500);
        HAL_GPIO_WritePin(g_config.base.res_gpio_port, 
                        g_config.base.res_gpio_pin, GPIO_PIN_SET);
        HAL_Delay(500);
    }
}

int32_t Mine_Ili9341_Init(mine_ili9341_8080_t* config)
{
    if(config == NULL) return -1;
    memcpy(&g_config, config, sizeof(mine_ili9341_8080_t));
    g_width = config->base.led_width;
    g_height = config->base.led_height;
    g_dir = config->base.dir;
    is_init = true;

    mine_ili9341_reset();

    // {
    //     /// [固定逻辑] 初始化序列开始
    //     ili9341_write_cmd(CMD_POWER_CTRL_B);        ///< 电源控制B
    //     ili9341_write_data(0x00);                   ///< 总是0x00
    //     ili9341_write_data(0xC1);                   ///< PC=C1
    //     ili9341_write_data(0x30);                   ///< DC=30
    //     ili9341_write_cmd(CMD_POWER_ON_SEQ_CTRL);   ///< 上电序列控制
    //     ili9341_write_data(0x64);                   ///< CP1=64
    //     ili9341_write_data(0x03);                   ///< CP23=03
    //     ili9341_write_data(0x12);                   ///< VCL=12
    //     ili9341_write_data(0x81);                   ///< DDVDH=81
    //     ili9341_write_cmd(CMD_DRV_TIMING_CTRL_A);   ///< 驱动时序控制A
    //     ili9341_write_data(0x85);                   ///< CR=85
    //     ili9341_write_data(0x00);                   ///< EQ=00
    //     ili9341_write_data(0x78);                   ///< PC=78
    //     ili9341_write_cmd(CMD_POWER_CTRL_A);        ///< 电源控制A
    //     ili9341_write_data(0x39);                   ///< VRH=39
    //     ili9341_write_data(0x2C);                   ///< VCM=2C
    //     ili9341_write_data(0x00);                   ///< AVDD=00
    //     ili9341_write_data(0x34);                   ///< AP=34
    //     ili9341_write_data(0x02);                   ///< SAP=02
    //     ili9341_write_cmd(CMD_PUMP_RATIO_CTRL);     ///< 泵⽐控制
    //     ili9341_write_data(0x20);                   ///< DDVDH=2xVCI
    //     ili9341_write_cmd(CMD_DRV_TIMING_CTRL_B);   ///< 驱动时序控制B
    //     ili9341_write_data(0x00);                   ///< Gate driver timing
    //     ili9341_write_data(0x00);                   ///< Pre-charge timing
    //     ili9341_write_cmd(CMD_POWER_CTRL_1);        ///< 电源控制1
    //     ili9341_write_data(0x23);                   ///< VRH[5:0] (GVDD) = 4.6V
    //     ili9341_write_cmd(CMD_POWER_CTRL_2);        ///< 电源控制2
    //     ili9341_write_data(0x10);                   ///< SAP[2:0];BT[3:0] (VGH,VGL)
    //     ili9341_write_cmd(CMD_VCOM_CTRL_1);         ///< VCOM 控制 1
    //     ili9341_write_data(0x3e);                   ///< VMH
    //     ili9341_write_data(0x28);                   ///< VML
    //     ili9341_write_cmd(CMD_VCOM_CTRL_2);         ///< VCOM 控制 2
    //     ili9341_write_data(0x86);                   ///< VCOMH=VMH-58, VCOML=VML-58
    //     ili9341_write_cmd(CMD_MEM_ACCESS_CTRL);     ///< 存储器访问控制
    //     ili9341_write_data(MADCTL_MX | MADCTL_BGR); ///< 设置扫描⽅向和颜⾊格式(BGR)
    //     ili9341_write_cmd(CMD_PIXEL_FORMAT);        ///< 像素格式设置
    //     ili9341_write_data(0x55);                   ///< 设置为 16bpp (RGB565)
    //     ili9341_write_cmd(CMD_FR_CTRL_NORMAL);      ///< 正常模式下的帧率控制
    //     ili9341_write_data(0x00);                   ///< Division ratio
    //     ili9341_write_data(0x18);                   ///< 帧率 79Hz
    //     ili9341_write_cmd(CMD_DISP_FUNC_CTRL);      ///< 显⽰功能控制
    //     ili9341_write_data(0x08);                   ///< 扫描周期
    //     ili9341_write_data(0x82);                   ///< ⾏扫描起始
    //     ili9341_write_data(0x27);                   ///< 显⽰⾏数
    //     ili9341_write_cmd(CMD_ENABLE_3G);           ///< 使能 3G
    //     ili9341_write_data(0x00);                   ///< 禁⽤ 3G 功能
    //     ili9341_write_cmd(CMD_GAMMA_SET);           ///< Gamma 设置
    //     ili9341_write_data(0x01);                   ///< 选择 Gamma 曲线 1
    //     ///< 正 Gamma 校正
    //     ili9341_write_cmd(CMD_POS_GAMMA); ///< 设置正 Gamma
    //     ili9341_write_data(0x0F);         ///< PGC 1
    //     ili9341_write_data(0x31);         ///< PGC 2
    //     ili9341_write_data(0x2B);         ///< PGC 3
    //     ili9341_write_data(0x0C);         ///< PGC 4
    //     ili9341_write_data(0x0E);         ///< PGC 5
    //     ili9341_write_data(0x08);         ///< PGC 6
    //     ili9341_write_data(0x4E);         ///< PGC 7
    //     ili9341_write_data(0xF1);         ///< PGC 8
    //     ili9341_write_data(0x37);         ///< PGC 9
    //     ili9341_write_data(0x07);         ///< PGC 10
    //     ili9341_write_data(0x10);         ///< PGC 11
    //     ili9341_write_data(0x03);         ///< PGC 12
    //     ili9341_write_data(0x0E);         ///< PGC 13
    //     ili9341_write_data(0x09);         ///< PGC 14
    //     ili9341_write_data(0x00);         ///< PGC 15
    //     ///< 负 Gamma 校正
    //     ili9341_write_cmd(CMD_NEG_GAMMA); ///< 设置负 Gamma
    //     ili9341_write_data(0x00);         ///< NGC 1
    //     ili9341_write_data(0x0E);         ///< NGC 2
    //     ili9341_write_data(0x14);         ///< NGC 3
    //     ili9341_write_data(0x03);         ///< NGC 4
    //     ili9341_write_data(0x11);         ///< NGC 5
    //     ili9341_write_data(0x07);         ///< NGC 6
    //     ili9341_write_data(0x31);         ///< NGC 7
    //     ili9341_write_data(0xC1);         ///< NGC 8
    //     ili9341_write_data(0x48);         ///< NGC 9
    //     ili9341_write_data(0x08);         ///< NGC 10
    //     ili9341_write_data(0x0F);         ///< NGC 11
    //     ili9341_write_data(0x0C);         ///< NGC 12
    //     ili9341_write_data(0x31);         ///< NGC 13
    //     ili9341_write_data(0x36);         ///< NGC 14
    //     ili9341_write_data(0x0F);         ///< NGC 15
    // }
    
    if(g_config.base.invert_color == true)
        mine_ili9341_wirte_cmd(CMD_DISP_INV_ON);
        else mine_ili9341_wirte_cmd(CMD_DISP_INV_OFF);

    mine_ili9341_wirte_cmd(CMD_SLEEP_OUT);
    HAL_Delay(120);

    if(g_config.base.is_bl_used == true)
        HAL_GPIO_WritePin(g_config.base.bl_gpio_port, 
                        g_config.base.bl_gpio_pin, GPIO_PIN_SET);
    
    Mine_Ili9341_Set_Direction(g_dir);
    Mine_Ili9341_Clear(BLACK);
    return 0;
}

int32_t Mine_Ili9341_Set_Window(uint16_t x0, uint16_t y0, 
                           uint16_t width, uint16_t height)
{
    if(is_init == false) return -1;

    uint16_t x1 = x0 + width - 1;
    uint16_t y1 = y0 + height - 1;
    if(x1 >= g_width || y1 >= g_height) return -1;

    mine_ili9341_wirte_cmd(CMD_COL_ADDR_SET);
    mine_ili9341_write_data(x0 >> 8);
    mine_ili9341_write_data(x0 & 0xFF);
    mine_ili9341_write_data(x1 >> 8);
    mine_ili9341_write_data(x1 & 0xFF);

    mine_ili9341_wirte_cmd(CMD_PAGE_ADDR_SET);
    mine_ili9341_write_data(y0 >> 8);
    mine_ili9341_write_data(y0 & 0xFF);
    mine_ili9341_write_data(y1 >> 8);
    mine_ili9341_write_data(y1 & 0xFF);

    mine_ili9341_wirte_cmd(CMD_MEM_WRITE);
    return 0;
}

void Mine_Ili9341_Write_Gram(uint16_t data)
{
    mine_ili9341_write_data(data);
}


void Mine_Ili9341_Set_Direction(uint8_t dir)
{
    
    // lcd_dir = dir;
    // ili9341_write_cmd(CMD_MEM_ACCESS_CTRL);

    // switch (dir)
    // {
    // case DIR_XY_LRUD: // 从左到右, 从上到下
    //     ili9341_write_data(MADCTL_MX | MADCTL_BGR);
    //     lcd_width = drv_config.base.width;
    //     lcd_height = drv_config.base.height;
    //     break;
    // case DIR_XY_RLUD: // 从右到左, 从上到下
    //     ili9341_write_data(MADCTL_MY | MADCTL_BGR);
    //     lcd_width = drv_config.base.width;
    //     lcd_height = drv_config.base.height;
    //     break;
    // case DIR_XY_LRDU: // 从左到右, 从下到上
    //     ili9341_write_data(MADCTL_BGR);
    //     lcd_width = drv_config.base.width;
    //     lcd_height = drv_config.base.height;
    //     break;
    // case DIR_XY_RLDU: // 从右到左, 从下到上
    //     ili9341_write_data(MADCTL_MX | MADCTL_MY | MADCTL_BGR);
    //     lcd_width = drv_config.base.width;
    //     lcd_height = drv_config.base.height;
    //     break;

    // case DIR_YX_LRUD: // 从上到下, 从左到右 (旋转90度)
    //     ili9341_write_data(MADCTL_MV | MADCTL_BGR);
    //     lcd_width = drv_config.base.height; // 交换宽⾼
    //     lcd_height = drv_config.base.width;
    //     break;
    // case DIR_YX_RLUD: // 从上到下, 从右到左 (旋转90度)
    //     ili9341_write_data(MADCTL_MY | MADCTL_MV | MADCTL_BGR);
    //     lcd_width = drv_config.base.height; // 交换宽⾼
    //     lcd_height = drv_config.base.width;
    //     break;
    // case DIR_YX_LRDU: // 从下到上, 从左到右 (旋转90度)
    //     ili9341_write_data(MADCTL_MX | MADCTL_MV | MADCTL_BGR);
    //     lcd_width = drv_config.base.height; // 交换宽⾼
    //     lcd_height = drv_config.base.width;
    //     break;
    // case DIR_YX_RLDU: // 从下到上, 从右到左 (旋转90度)
    //     ili9341_write_data(MADCTL_MX | MADCTL_MY | MADCTL_MV | MADCTL_BGR);
    //     lcd_width = drv_config.base.height; // 交换宽⾼
    //     lcd_height = drv_config.base.width;
    //     break;
    // default:
    //     break;
    // }
}


void Mine_Ili9341_Clear(uint16_t color)
{
    uint32_t total = g_height * g_width;
    Mine_Ili9341_Set_Window(0, 0, g_width, g_height);
    for(uint32_t i = 0; i < total; i++)
        mine_ili9341_read_data(color);
}

int32_t Mine_Ili9341_Fill(uint16_t x0, uint16_t y0, 
                  uint16_t width, uint16_t height, uint16_t color)
{
    uint32_t total = width * height;
    Mine_Ili9341_Set_Window(x0, y0, width, height);
    for(uint32_t i = 0; i < total; i++)
        mine_ili9341_read_data(color);
    return 0;
}

void Mine_Ili9341_Display_On(void);

void Mine_Ili9341_Display_Off(void);

uint16_t Mine_Ili9341_Get_Width(void);

uint16_t Mine_Ili9341_Get_Height(void);