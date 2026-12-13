/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "app.h"
#include "BSP_Usart_Redir.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

SRAM_HandleTypeDef hsram2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_FSMC_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief 彩条颜色查找表
 * @details 垂直/水平彩条测试用的颜色表，每个元素对应一条20像素宽的条纹。
 *          垂直彩条 240/20 = 12 条，水平彩条 320/20 = 16 条，故表长取16。
 */
static const uint16_t test_colors[16] = {
    WHITE,     /**< 白 */
    YELLOW,    /**< 黄 */
    CYAN,      /**< 青 */
    GREEN,     /**< 绿 */
    MAGENTA,   /**< 品红 */
    RED,       /**< 红 */
    BLUE,      /**< 蓝 */
    BLACK,     /**< 黑 */
    GRAY,      /**< 灰 */
    LGRAY,     /**< 浅灰 */
    DARKBLUE,  /**< 深蓝 */
    LIGHTBLUE, /**< 浅蓝 */
    BROWN,     /**< 棕 */
    BRRED,     /**< 砖红 */
    GRAYBLUE,  /**< 灰蓝 */
    LGRAYBLUE, /**< 浅灰蓝 */
};

// 灰度渐变条纹
// 从黑过渡到白色
// 20个条纹 垂直 从左到右
static void lcd_vertical_grayscale_test(void)
{
  uint16_t steps = 20;      /**< 灰阶级数 */
  uint16_t w = 240 / steps; /**< 每个灰阶条纹的宽度 */
  /// 开启绿⾊LED，提⽰测试开始
  printf("\r\nvertical grayscale test start...\r\n");
  /// 遍历每个灰阶条纹
  for (uint16_t x = 0; x < w; x++)
  {
    /// 计算RGB分量，线性插值从0到最⼤值
    uint8_t r = (x * 31) / (steps - 1); /**< 红⾊分量 (5位) */
    uint8_t g = (x * 63) / (steps - 1); /**< 绿⾊分量 (6位) */
    uint8_t b = (x * 31) / (steps - 1); /**< 蓝⾊分量 (5位) */
    /// 合成RGB565颜⾊值
    uint16_t color = (r << 11) | (g << 5) | b;
    /// 填充垂直灰阶条纹
    Ili9341_Fill(x * steps, 0, steps, 320, color);
    /// 延时以便观察绘制过程
    HAL_Delay(20);
  }
  /// 测试结束后关闭绿⾊LED
  printf("vertical grayscale test end...\r\n");
}

// 灰度渐变条纹
// 从黑过渡到白色
// 20个条纹 水平 从上到下
static void lcd_horizontal_grayscale_test(void)
{
  uint16_t steps = 20;      /**< 灰阶级数 */
  uint16_t w = 320 / steps; /**< 每个灰阶条纹的⾼度 */
  printf("\r\nhorizontal grayscale test start...\r\n");
  /// 遍历每个灰阶条纹
  for (uint16_t y = 0; y < w; y++)
  {
    /// 计算RGB分量，线性插值从0到最⼤值
    uint8_t r = (y * 31) / (steps - 1); /**< 红⾊分量 (5位) */
    uint8_t g = (y * 63) / (steps - 1); /**< 绿⾊分量 (6位) */
    uint8_t b = (y * 31) / (steps - 1); /**< 蓝⾊分量 (5位) */
    /// 合成RGB565颜⾊值
    uint16_t color = (r << 11) | (g << 5) | b;
    /// 填充⽔平灰阶条纹
    Ili9341_Fill(0, y * steps, 240, steps, color);
    /// 延时以便观察绘制过程
    HAL_Delay(20);
  }
  printf("horizontal grayscale test end...\r\n");
}

/**
 * @brief 垂直彩条测试
 * @details 在屏幕上绘制垂直分布的彩⾊条纹，⽤于检测列驱动和颜⾊显⽰。
 * @param None
 * @retval None
 */
static void lcd_vertical_bars_test(void)
{
  printf("\r\nvertical bars test start...\r\n");
  /// 遍历屏幕宽度，步⻓为20像素
  for (uint16_t x = 0; x < 240; x += 20)
  {
    /// 使⽤颜⾊查找表中的颜⾊填充垂直条纹
    Ili9341_Fill(x, 0, 20, 320, test_colors[x / 20]);
    HAL_Delay(20);
  }
  printf("vertical bars test end...\r\n");
}

/**
 * @brief ⽔平彩条测试
 * @details 在屏幕上绘制⽔平分布的彩⾊条纹，⽤于检测⾏驱动和颜⾊显⽰。
 * @param None
 * @retval None
 */
static void lcd_horizontal_bars_test(void)
{
  printf("\r\nhorizontal bars test start...\r\n");
  /// 遍历屏幕⾼度，步⻓为20像素
  for (uint16_t y = 0; y < 320; y += 20)
  {
    /// 使⽤颜⾊查找表中的颜⾊填充⽔平条纹
    Ili9341_Fill(0, y, 240, 20, test_colors[y / 20]);
    /// 延时以便观察绘制过程
    HAL_Delay(20);
  }
  printf("horizontal bars test end...\r\n");
}
// / 延时以便观察绘制过程

/**
 * @brief 棋盘格测试
 * @details 绘制⿊⽩交替的棋盘格图案，⽤于测试屏幕的对⽐度和⼏何显⽰能⼒。
 * @param grid 棋盘格的宽度和⾼度（像素）
 * @param delay_ms 绘制每⼀⾏后的延时时间（毫秒）
 * @retval None
 */
static void lcd_chessboard_test(uint16_t grid, uint32_t delay_ms)
{
  uint16_t grid_w = grid;              /**< 棋盘格宽度 */
  uint16_t grid_h = grid;              /**< 棋盘格⾼度 */
  uint16_t colors[2] = {WHITE, BLACK}; /**< 交替颜⾊数组 */
  printf("\r\nchessboard(%dx%d) test start...\r\n", grid, grid);
  /// 遍历屏幕⾼度，按⽹格⾼度步进
  for (uint16_t y = 0; y < 320; y += grid_h)
  {
    /// 遍历屏幕宽度，按⽹格宽度步进
    for (uint16_t x = 0; x < 240; x += grid_w)
    {
      /// 根据⾏列索引计算颜⾊索引：(⾏号 + 列号) % 2 实现交替效果
      uint16_t color_idx = ((x / grid_w) + (y / grid_h)) % 2;
      /// 填充单个棋盘格
      Ili9341_Fill(x, y, grid_w, grid_h, colors[color_idx]);
    }
    /// 绘制完⼀⾏后延时
    HAL_Delay(delay_ms);
  }
  printf("chessboard(%dx%d) test end...\r\n", grid, grid);
}

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_FSMC_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  BSP_Usart_Init(&huart1);
  Bsp_Ili9341_Lcd_Init();
  Ili9341_Clear(BLUE);
  HAL_Delay(1000);
  printf("lcd初始化完成\n");
  // lcd_vertical_grayscale_test();
  // lcd_horizontal_grayscale_test();
  // lcd_chessboard_test();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    lcd_vertical_grayscale_test();
    HAL_Delay(1000);
    lcd_horizontal_grayscale_test();
    HAL_Delay(1000);
    lcd_vertical_bars_test();
    HAL_Delay(1000);
    lcd_horizontal_bars_test();
    HAL_Delay(1000);
    lcd_chessboard_test(10, 5);
    HAL_Delay(1000);
    lcd_chessboard_test(20, 20);
    HAL_Delay(1000);
    lcd_chessboard_test(40, 50);
    HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
 * @brief USART1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_9B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_ODD;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LCD_RST_Pin | LCD_BL_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : LCD_RST_Pin LCD_BL_Pin */
  GPIO_InitStruct.Pin = LCD_RST_Pin | LCD_BL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* FSMC initialization function */
static void MX_FSMC_Init(void)
{

  /* USER CODE BEGIN FSMC_Init 0 */

  /* USER CODE END FSMC_Init 0 */

  FSMC_NORSRAM_TimingTypeDef Timing = {0};
  FSMC_NORSRAM_TimingTypeDef ExtTiming = {0};

  /* USER CODE BEGIN FSMC_Init 1 */

  /* USER CODE END FSMC_Init 1 */

  /** Perform the SRAM2 memory initialization sequence
   */
  hsram2.Instance = FSMC_NORSRAM_DEVICE;
  hsram2.Extended = FSMC_NORSRAM_EXTENDED_DEVICE;
  /* hsram2.Init */
  hsram2.Init.NSBank = FSMC_NORSRAM_BANK2;
  hsram2.Init.DataAddressMux = FSMC_DATA_ADDRESS_MUX_DISABLE;
  hsram2.Init.MemoryType = FSMC_MEMORY_TYPE_SRAM;
  hsram2.Init.MemoryDataWidth = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  hsram2.Init.BurstAccessMode = FSMC_BURST_ACCESS_MODE_DISABLE;
  hsram2.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  hsram2.Init.WrapMode = FSMC_WRAP_MODE_DISABLE;
  hsram2.Init.WaitSignalActive = FSMC_WAIT_TIMING_BEFORE_WS;
  hsram2.Init.WriteOperation = FSMC_WRITE_OPERATION_ENABLE;
  hsram2.Init.WaitSignal = FSMC_WAIT_SIGNAL_DISABLE;
  hsram2.Init.ExtendedMode = FSMC_EXTENDED_MODE_ENABLE;
  hsram2.Init.AsynchronousWait = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  hsram2.Init.WriteBurst = FSMC_WRITE_BURST_DISABLE;
  /* Timing */
  Timing.AddressSetupTime = 0;
  Timing.AddressHoldTime = 15;
  Timing.DataSetupTime = 60;
  Timing.BusTurnAroundDuration = 0;
  Timing.CLKDivision = 16;
  Timing.DataLatency = 17;
  Timing.AccessMode = FSMC_ACCESS_MODE_A;
  /* ExtTiming */
  ExtTiming.AddressSetupTime = 0;
  ExtTiming.AddressHoldTime = 15;
  ExtTiming.DataSetupTime = 1;
  ExtTiming.BusTurnAroundDuration = 0;
  ExtTiming.CLKDivision = 16;
  ExtTiming.DataLatency = 17;
  ExtTiming.AccessMode = FSMC_ACCESS_MODE_A;

  if (HAL_SRAM_Init(&hsram2, &Timing, &ExtTiming) != HAL_OK)
  {
    Error_Handler();
  }

  /** Disconnect NADV
   */

  __HAL_AFIO_FSMCNADV_DISCONNECTED();

  /* USER CODE BEGIN FSMC_Init 2 */

  /* USER CODE END FSMC_Init 2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
