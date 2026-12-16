#pragma once

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "stm32f1xx_hal.h"

/**
 * @name Level 1 Commands
 * @brief 基本控制命令（显⽰开关、寻址、读写状态等）
 * @{
 */
#define CMD_NOP 0x00               /**< 空操作 */
#define CMD_SW_RESET 0x01          /**< 软件复位 */
#define CMD_READ_ID 0x04           /**< 读ID */
#define CMD_READ_STATUS 0x09       /**< 读状态 */
#define CMD_READ_POWER_MODE 0x0A   /**< 读电源模式 */
#define CMD_READ_MADCTL 0x0B       /**< 读显⽰控制（MADCTL） */
#define CMD_READ_PIXEL_FORMAT 0x0C /**< 读像素格式 */
#define CMD_READ_IMAGE_FORMAT 0x0D /**< 读图像格式 */
#define CMD_READ_SIGNAL_MODE 0x0E  /**< 读信号模式 */
#define CMD_READ_SELF_DIAG 0x0F    /**< 读⾃诊断结果 */
#define CMD_SLEEP_IN 0x10          /**< 进⼊睡眠 */
#define CMD_SLEEP_OUT 0x11         /**< 退出睡眠 */
#define CMD_PARTIAL_ON 0x12        /**< 进⼊部分显⽰ */
#define CMD_NORMAL_DISP_ON 0x13    /**< 进⼊正常显⽰ */
#define CMD_DISP_INV_OFF 0x20      /**< 关闭反显 */
#define CMD_DISP_INV_ON 0x21       /**< 打开反显 */
#define CMD_GAMMA_SET 0x26         /**< Gamma 设置 */
#define CMD_DISP_OFF 0x28          /**< 关闭显⽰ */
#define CMD_DISP_ON 0x29           /**< 打开显⽰ */
#define CMD_COL_ADDR_SET 0x2A      /**< 列地址设置 */
#define CMD_PAGE_ADDR_SET 0x2B     /**< ⻚地址设置 */
#define CMD_MEM_WRITE 0x2C         /**< 写显存 */
#define CMD_COLOR_SET 0x2D         /**< 颜⾊设置 */
#define CMD_MEM_READ 0x2E          /**< 读显存 */
#define CMD_PARTIAL_AREA 0x30      /**< 部分区域设置 */
#define CMD_VSCROLL_DEF 0x33       /**< 垂直滚动定义 */
#define CMD_TEAR_EFF_OFF 0x34      /**< 关闭撕裂效果线 */
#define CMD_TEAR_EFF_ON 0x35       /**< 打开撕裂效果线 */
#define CMD_MEM_ACCESS_CTRL 0x36   /**< 内存访问控制（MADCTL） */
#define CMD_VSCROLL_START 0x37     /**< 垂直滚动起始地址 */
#define CMD_IDLE_OFF 0x38          /**< 关闭空闲模式 */
#define CMD_IDLE_ON 0x39           /**< 打开空闲模式 */
#define CMD_PIXEL_FORMAT 0x3A      /**< 像素格式设置 */
#define CMD_MEM_WRITE_CONT 0x3C    /**< 继续写显存 */
#define CMD_MEM_READ_CONT 0x3E     /**< 继续读显存 */
#define CMD_SET_TEAR_SCAN 0x44     /**< 设置撕裂扫描线 */
#define CMD_GET_SCANLINE 0x45      /**< 获取当前扫描线 */
#define CMD_WRITE_BRIGHTNESS 0x51  /**< 写显⽰亮度 */
#define CMD_READ_BRIGHTNESS 0x52   /**< 读显⽰亮度 */
#define CMD_WRITE_CTRL_DISP 0x53   /**< 写控制显⽰ */
#define CMD_READ_CTRL_DISP 0x54    /**< 读控制显⽰ */
#define CMD_WRITE_CABC 0x55        /**< 写 CABC */
#define CMD_READ_CABC 0x56         /**< 读 CABC */
#define CMD_WRITE_CABC_MIN 0x5E    /**< 写 CABC 最⼩亮度 */
#define CMD_READ_CABC_MIN 0x5F     /**< 读 CABC 最⼩亮度 */
#define CMD_READ_ID1 0xDA          /**< 读 ID1 */
#define CMD_READ_ID2 0xDB          /**< 读 ID2 */
#define CMD_READ_ID3 0xDC          /**< 读 ID3 */
/** @} */

/**
 * @name Level 2 Commands
 * @brief 进阶控制命令（帧率、时序、背光、Gamma、接⼝等）
 * @{
 */
#define CMD_RGB_IF_CTRL 0xB0       /**< RGB 接⼝信号控制 */
#define CMD_FR_CTRL_NORMAL 0xB1    /**< 帧率控制（正常模式） */
#define CMD_FR_CTRL_IDLE 0xB2      /**< 帧率控制（空闲模式） */
#define CMD_FR_CTRL_PARTIAL 0xB3   /**< 帧率控制（部分模式） */
#define CMD_DISP_INV_CTRL 0xB4     /**< 显⽰反转控制 */
#define CMD_BLANK_PORCH_CTRL 0xB5  /**< 消隐期控制 */
#define CMD_DISP_FUNC_CTRL 0xB6    /**< 显⽰功能控制 */
#define CMD_ENTRY_MODE 0xB7        /**< 进⼊模式设置 */
#define CMD_BL_CTRL_1 0xB8         /**< 背光控制 1 */
#define CMD_BL_CTRL_2 0xB9         /**< 背光控制 2 */
#define CMD_BL_CTRL_3 0xBA         /**< 背光控制 3 */
#define CMD_BL_CTRL_4 0xBB         /**< 背光控制 4 */
#define CMD_BL_CTRL_5 0xBC         /**< 背光控制 5 */
#define CMD_BL_CTRL_7 0xBE         /**< 背光控制 7 */
#define CMD_BL_CTRL_8 0xBF         /**< 背光控制 8 */
#define CMD_POWER_CTRL_1 0xC0      /**< 电源控制 1 */
#define CMD_POWER_CTRL_2 0xC1      /**< 电源控制 2 */
#define CMD_VCOM_CTRL_1 0xC5       /**< VCOM 控制 1 */
#define CMD_VCOM_CTRL_2 0xC7       /**< VCOM 控制 2 */
#define CMD_NVM_WRITE 0xD0         /**< NVMEM 写 */
#define CMD_NVM_PROT_KEY 0xD1      /**< NVMEM 保护密钥 */
#define CMD_NVM_STATUS_READ 0xD2   /**< 读 NVMEM 状态 */
#define CMD_READ_ID4 0xD3          /**< 读 ID4 */
#define CMD_POS_GAMMA 0xE0         /**< 正向 Gamma 校正 */
#define CMD_NEG_GAMMA 0xE1         /**< 负向 Gamma 校正 */
#define CMD_DIG_GAMMA_CTRL_1 0xE2  /**< 数字 Gamma 控制 1 */
#define CMD_DIG_GAMMA_CTRL_2 0xE3  /**< 数字 Gamma 控制 2 */
#define CMD_DRV_TIMING_CTRL_A 0xE8 /**< 驱动时序控制 A */
#define CMD_DRV_TIMING_CTRL_B 0xEA /**< 驱动时序控制 B */
#define CMD_POWER_ON_SEQ_CTRL 0xED /**< 上电时序控制 */
#define CMD_ENABLE_3G 0xF2         /**< 3G 使能 */
#define CMD_IF_CTRL 0xF6           /**< 接⼝控制 */
#define CMD_PUMP_RATIO_CTRL 0xF7   /**< 电荷泵⽐率控制 */
/** @} */

/**
 * @name Extended Commands
 * @brief 扩展命令（⼚商扩展电源控制）
 * @{
 */
#define CMD_POWER_CTRL_A 0xCB /**< 电源控制 A */
#define CMD_POWER_CTRL_B 0xCF /**< 电源控制 B */
/** @} */

/**
 * @name Memory Access Control Bits
 * @brief 内存访问控制（MADCTL）位定义
 * @{
 */
#define MADCTL_MY 0x80  /**< ⾏地址顺序（Row address order） */
#define MADCTL_MX 0x40  /**< 列地址顺序（Column address order） */
#define MADCTL_MV 0x20  /**< ⾏列交换（Row/Column exchange） */
#define MADCTL_ML 0x10  /**< 垂直刷新顺序（Vertical refresh order） */
#define MADCTL_BGR 0x08 /**< 颜⾊顺序 BGR/RGB 选择 */
#define MADCTL_MH 0x04  /**< ⽔平刷新顺序（Horizontal refresh order） */
/** @} */

/**
 * @name 常⽤颜⾊ (RGB565)
 * @brief 预设的 16-bit RGB565 颜⾊常量，便于快速绘制
 * @{
 */
#define WHITE 0xFFFF      /**< ⽩⾊ */
#define BLACK 0x0000      /**< ⿊⾊ */
#define BLUE 0x001F       /**< 纯蓝 */
#define BRED 0xF81F       /**< 蓝红（混合） */
#define GRED 0xFFE0       /**< 绿红（混合/⻩偏） */
#define GBLUE 0x07FF      /**< 绿蓝（⻘⾊系） */
#define RED 0xF800        /**< 纯红 */
#define MAGENTA 0xF81F    /**< 品红（洋红） */
#define GREEN 0x07E0      /**< 纯绿 */
#define CYAN 0x7FFF       /**< ⻘⾊ */
#define YELLOW 0xFFE0     /**< ⻩⾊ */
#define BROWN 0xBC40      /**< 棕⾊ */
#define BRRED 0xFC07      /**< 砖红 */
#define GRAY 0x8430       /**< 灰⾊ */
#define DARKBLUE 0x01CF   /**< 深蓝 */
#define LIGHTBLUE 0x7D7C  /**< 浅蓝 */
#define GRAYBLUE 0x5458   /**< 灰蓝 */
#define LIGHTGREEN 0x841F /**< 浅绿 */
#define LGRAY 0xC618      /**< 浅灰 */
#define LGRAYBLUE 0xA651  /**< 浅灰蓝 */
#define LBBLUE 0x2B12     /**< 浅棕蓝 */

/**
 * @name LCD 扫描⽅向
 * @brief 预设的屏幕⽅向编码（⽤于 MADCTL 与坐标换算）
 * @{
 */
#define DIR_XY_RLDU 0 /**< 从右到左, 从下到上 */
#define DIR_XY_LRDU 1 /**< 从左到右, 从下到上 */
#define DIR_XY_RLUD 2 /**< 从右到左, 从上到下 */
#define DIR_XY_LRUD 3 /**< 从左到右, 从上到下 (默认标准竖屏) */
#define DIR_YX_RLDU 4 /**< 从下到上, 从右到左 */
#define DIR_YX_LRDU 5 /**< 从下到上, 从左到右 */
#define DIR_YX_RLUD 6 /**< 从上到下, 从右到左 */
#define DIR_YX_LRUD 7 /**< 从上到下, 从左到右 (标准横屏) */
/** @} */

/**
 * @brief ILI9341 基础配置结构体
 * @details 描述默认⽅向与分辨率信息；`port/pin` 字段可⽤于复⽤控制引脚的占位。
 */
typedef struct
{
    uint32_t dir;           /**< 显⽰⽅向编码，参⻅ DIR_* 常量 */
    uint32_t width;         /**< 逻辑宽度（像素） */
    uint32_t height;        /**< 逻辑⾼度（像素） */

    GPIO_TypeDef *rst_port; /**< 复位引脚端⼝ */
    uint16_t rst_pin;       /**< 复位引脚编号 */
    bool rst_pin_used;      /**< 是否使⽤复位引脚 */

    GPIO_TypeDef *bl_port;  /**< 背光引脚端⼝ */
    uint16_t bl_pin;        /**< 背光引脚编号 */
    bool bl_pin_used;       /**< 是否使⽤背光引脚 */

    uint32_t bl_ctrl_mode;  /**< 背光控制模式，`1` 为⾼电平激活，`0` 为低电平激活，'0xFF' 为 PWM 控制模式 */
    uint32_t if_type;       /**< 接⼝类型，`1` 为并⾏接⼝, `2` 为 SPI 接⼝, `3` 为RGB 接⼝ */

    bool invert_color;      /**< 颜⾊反转模式，`true` 为反转颜⾊ (IPS)，`false` 为正常颜⾊ */
} ili9341_base_t;

