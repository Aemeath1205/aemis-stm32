# STM32F103 外设实验合集

基于 STM32F103ZET6（灵犀板）、STM32 HAL 库、Keil MDK 的外设实验工程集。

共 **48 个目录**：46 个独立实验工程 + 2 个可复用驱动库。每个实验都是 CubeMX 生成 + 手写业务代码，一个外设一个工程，便于单独编译验证。

## 实验工程分类

### GPIO / 基础

| 工程 | 内容 |
|---|---|
| `LED_test` | GPIO 输出，点亮 LED |
| `KEY_LED_TEST` | GPIO 输入 + 消抖，按键控制 LED |
| `SC_LED_test` | 按键（PG6/PG10）阻塞等待检测，按键控制 LED |
| `RCC_test` | 时钟树配置与切换 |
| `InternalFlash_test` | 内部 Flash 读写与擦除 |

### 中断

| 工程 | 内容 |
|---|---|
| `INTTERUPT_GPIO_test` | EXTI 外部中断 |
| `INTTERUPT_USART_test` | 串口接收中断 |
| `INTTERUPT_I2C_test` | I2C 中断方式读写 |
| `INTTERUPT_SPI_test` | SPI 中断方式收发 |

### 定时器 TIM

| 工程 | 内容 |
|---|---|
| `BASIC_TIM_test` | 基本定时器，更新中断 |
| `BASIC_TIM_1ms_test` | 基本定时器产生 1 ms 时基 |
| `TIM_GENERAL_test` | 通用定时器基础用法 |
| `TIM_Breathing_Light_test` | PWM 占空比渐变，呼吸灯 |
| `TIM3_Breathing_LED_test` | TIM3 通道输出 PWM 呼吸灯 |
| `TIM3_4PWM_LED_test` | TIM3 / TIM4 多路 PWM 同时输出 |
| `TIM_FULL_ColorLED_test` | PWM 驱动全彩 LED（WS2812 时序） |
| `TIM_IC_HC_SR04_test` | 输入捕获测量 HC-SR04 回响高电平时间 |

### 串口 USART

| 工程 | 内容 |
|---|---|
| `Usart1_test` | 轮询方式收发 |
| `Usart1_Echo_test` | 回显（收到什么发什么） |
| `Usart_Redir_test` | `printf` 重定向到串口 |
| `Usart1_DMA_Send_test` | DMA 发送，CPU 不参与搬运 |
| `Usart1_ADC_Print_test` | ADC 采样值经串口打印 |
| `DMA_USART_test` | DMA 双向收发 |

### ADC

| 工程 | 内容 |
|---|---|
| `ADC_SingleCH_Read_test` | 单通道轮询采集 |
| `ADC_RegularGroup_MultipleChannel_test` | 规则组多通道扫描 + DMA 搬运 |
| `ADC_Regular_HardwareTriggle_test` | 规则组外部硬件触发 |
| `ADC_InjectedGroup_SoftTigger_test` | 注入组软件触发 |
| `ADC_InjectedGroup_HardwareTrigger_test` | 注入组硬件触发 |

### DAC

| 工程 | 内容 |
|---|---|
| `DAC_No_Trigger_test` | 无触发，直接写数据寄存器输出电压 |
| `DAC_Software_Hardware_Triggle_test` | 软件触发与硬件触发两种输出方式 |

### I2C / SPI / 存储

| 工程 | 内容 |
|---|---|
| `I2C_EEPROM_test` | 硬件 I2C 读写 AT24C02 |
| `DMA_I2C_test` | DMA 方式读写 EEPROM |
| `SPI_Flash_test` | SPI 读写 W25Q64 |
| `SPI_Flash_Demo_test` | W25Q64 综合示例（擦除/写入/读取校验） |
| `DMA_SPI_test` | DMA 方式 SPI 收发 |

### RTC / 看门狗

| 工程 | 内容 |
|---|---|
| `RTC_TIME_test` | RTC 时间配置与读取 |
| `RTC_Data_test` | 备份寄存器保存掉电不丢的数据 |
| `IWDG_test` | 独立看门狗 |
| `WWDG_test` | 窗口看门狗 |

### FSMC / LCD

| 工程 | 内容 |
|---|---|
| `FSMC_LED_test` | FSMC 地址映射点灯，验证总线读写（当前用 `Mine/` 下的自写 ILI9341 驱动） |
| `FSMC_Sram_test` | FSMC 外扩 SRAM 读写测试 |
| `FSMC_LCD_Draw_test` | ILI9341 刷屏、开窗写 GRAM、屏幕文字显示 |
| `FSMC_LCD_Image_test` | ILI9341 显示图片（字模/图像数组存 Flash） |
| `FSMC_LCD_Lvgl_test` | LVGL 9.4.0 移植验证，键盘（`lv_keyboard`）交互示例 |
| `FSMC_TouchPad_Driver_test` | XPT2046 电阻触摸屏：初始化、按下检测、读取原始坐标 |
| `FSMC_TouchPad_Txy_test` | 触摸校准后读取屏幕坐标，串口打印 `坐标为 x, y` |

## 驱动库

### `BSP_Drivers`（第一代，寄存器/中断/DMA 三种写法并列）

| 模块 | 文件 |
|---|---|
| LED | `BSP_LED.c/h` |
| 按键 | `BSP_Key.c/h`、`MYBSP_Key.c/h` |
| 串口重定向 | `BSP_Usart_Redir.c/h`、`BSP_Usart_Redir_V2.c/h` |
| AT24C02（EEPROM） | `BSP_AT24C02.c/h`（轮询）、`_IT`（中断）、`_DMA`（DMA） |
| W25Q64（SPI Flash） | `BSP_W25Q64.c/h` |
| WS2812B | `BSP_WS2812B.c/h`（PWM + DMA） |
| 内部 Flash | `Inernal_Flash.c/h` |

### `BSP_Drivers_2`（第二代，面向对象风格）

| 模块 | 文件 | 说明 |
|---|---|---|
| 错误码 | `ili9341_8080/inc/error_type.h` | 统一返回值定义 |
| ILI9341 抽象层 | `ili9341_8080/inc/ili9341_base.h`、`src/ili9341_base.c` | 颜色、方向、坐标结构体定义 |
| ILI9341 并口驱动 | `ili9341_8080/inc/ili9341_8080.h`、`src/ili9341_8080.c` | FSMC 8080 并口：复位、初始化、开窗、写 GRAM、填色、开关显示、取宽高 |
| XPT2046 触摸驱动 | `xpt2046/inc/xpt2046.h`、`src/xpt2046.c` | SPI 接口：按下检测、原始坐标读取 |
| 触摸坐标校准 | `xpt2046/inc/touch_rtp_calib.h`、`src/touch_rtp_calib.c` | 原始 ADC 值 → 屏幕像素坐标的线性映射 |
| XPT2046 应用层 | `xpt2046/inc/app.h`、`src/app.c` | `App_Xpt2046_Tp_Init` / `_Set_Calib_Params` / `_Read` / `_Is_Pressed` |
| LVGL 图形库 | `lvgl-9.4.0/` | LVGL 9.4.0 源码（约 25 MB，含内置字体与 demos），配置见 `lvgl-9.4.0/lv_conf.h` |

两代驱动并存，新工程优先用 `BSP_Drivers_2`。`BSP_Drivers` 里的 AT24C02 三套实现（轮询/中断/DMA）是刻意保留的对照写法。

## 关于 Drivers 目录

本仓库**不包含** `Drivers/`（HAL 库与 CMSIS）。原因：

- 每个工程都自带一份完整 HAL + CMSIS，单个约 **68 MB**，46 个工程合计约 **3.1 GB**（68 MB × 46 = 3128 MB）
- Gitee 单仓库上限 500 MB，无法直接提交

克隆后编译步骤：

1. 安装 STM32CubeMX，在 `Help -> Manage embedded software packages` 里安装 **STM32Cube MCU Package for STM32F1**
2. 用 CubeMX 打开目标工程目录下的 `工程名.ioc`
3. 在 `Project Manager` 页确认 Toolchain/IDE 为 **MDK-ARM V5**，点击 `GENERATE CODE`
4. 用 Keil 打开 `MDK-ARM/工程名.uvprojx`，编译下载

> CubeMX 重新生成会覆盖 `Drivers/`。不要改 HAL 源码本身，自己的代码放 `BSP_Drivers*` 或工程内的 `Mine/`。

## 目录结构

实验工程结构一致：

```
工程名/
├── Core/
│   ├── Inc/                头文件
│   └── Src/                源文件（main.c、中断、MSP）
├── MDK-ARM/                Keil 工程文件
│   ├── 工程名.uvprojx
│   ├── 工程名.uvoptx
│   └── startup_stm32f103xe.s
├── Drivers/                （被 .gitignore 排除，需 CubeMX 重新生成）
└── 工程名.ioc              CubeMX 配置文件
```

驱动库结构：

```
BSP_Drivers_2/
├── ili9341_8080/
│   ├── inc/                对外头文件
│   └── src/                实现
├── xpt2046/
│   ├── inc/
│   └── src/
└── lvgl-9.4.0/             第三方图形库
```

编译产物（`Objects/`、`Listings/`、`*.hex`、`*.axf`、`*.map`）与 IDE 本地配置（`.vscode/`、`*.uvguix.*`）均已被 `.gitignore` 排除。
