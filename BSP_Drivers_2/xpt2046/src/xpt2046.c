#include "xpt2046.h"
//////////////////////////////////////////////////////////
///下面函数是内部使用的辅助函数

/// @brief 该函数封装了使用spi函数读取xpt2046芯片的过程
/// @param handle 
/// @param cmd 发给芯片的 控制字节
/// @return 读到的12位数据
static uint16_t xpt_spi_read(xpt2046_handle_t* handle, uint8_t cmd)
{
    //选中该设备
    HAL_GPIO_WritePin(handle->cs_port, handle->cs_pin, GPIO_PIN_RESET);

    //发命令
    if(HAL_OK != HAL_SPI_Transmit(handle->spi_flash, &cmd, 1, 10))
    {
        HAL_GPIO_WritePin(handle->cs_port, handle->cs_pin, GPIO_PIN_SET);
        return 0;
    }

    //等待busy位
    if(NULL != handle->busy_port)
    {
        uint32_t timeout = 0;
        while(HAL_GPIO_ReadPin(handle->busy_port, handle->busy_pin) == GPIO_PIN_SET)
        {
            timeout++;
            if(timeout > 0xFFFF) break;
        }
    }

    //读取数据并解析（12位数据）
    uint8_t rx_data[2] = {0};
    if(HAL_OK != HAL_SPI_Receive(handle->spi_flash, rx_data, 2, 10))
    {
        HAL_GPIO_WritePin(handle->cs_port, handle->cs_pin, GPIO_PIN_SET);
        return 0;
    }
    uint16_t result = (rx_data[0] << 8) | rx_data[1];
    if(handle->busy_port == NULL)
    {
        result = (result >> 3) & 0x0FFF; 
    }
    else
    {
        result = (result >> 4) & 0x0FFF;
    }

    //恢复CS拉高
    HAL_GPIO_WritePin(handle->cs_port, handle->cs_pin, GPIO_PIN_SET);
    return result;
}

/// @brief 基于中位数的过滤函数实现
/// @param buf 待处理数组
/// @param count 待处理数组中的数据个数
/// @return 中位数结果
static uint16_t xpt_filter(uint16_t* buf, uint16_t count)
{
    if(buf == NULL || count == 0) return -EINVAL;

    for(uint8_t i = 0; i < count - 1; i++)
    {
        for(uint8_t j = 0; j < count - i - 1; j++)
        {
            if(buf[j] > buf[j+1])
            {
                uint16_t tmp = buf[j];
                buf[j] = buf[j+1];
                buf[j+1] = tmp;
            }
        }
    }
    return buf[count / 2];
}

//////////////////////////////////////////////////////////
///下面函数是对外提供的驱动函数实现
int32_t Xpt2046_Init(xpt2046_handle_t* handle, 
                     SPI_HandleTypeDef* spi_flash,
                     GPIO_TypeDef* cs_port,
                     uint16_t cs_pin,
                     GPIO_TypeDef* irq_port,
                     uint16_t irq_pin,
                     GPIO_TypeDef* busy_port,
                     uint16_t busy_pin
                    )
{
    if(handle    == NULL ||
       spi_flash == NULL ||
       cs_port   == NULL || 
       cs_pin    == 0    ||
       irq_port  == NULL ||
       irq_pin   == 0
       )  return -EINVAL;

    handle->spi_flash = spi_flash;
    handle->cs_port   = cs_port;
    handle->cs_pin    = cs_pin;
    handle->irq_port  = irq_port;
    handle->irq_pin   = irq_pin;
    // handle->busy_port = busy_port;
    // handle->busy_pin  = busy_pin;

    //CS拉高，默认不选中
    HAL_GPIO_WritePin(handle->cs_port, handle->cs_pin, GPIO_PIN_SET);

    return SUCCESS;
}

//获取原始坐标值（需转化） 0-4095
//需要考虑多次读取 降低误差
bool Xpt2046_Read_Raw(xpt2046_handle_t* handle, uint16_t* x, uint16_t* y)
{
    uint16_t x_buf[READ_TIMES] = {0};
    uint16_t y_buf[READ_TIMES] = {0};
    for(uint8_t i = 0; i < READ_TIMES; i++)
    {
        y_buf[i] = xpt_spi_read(handle, XPT2046_CMD_X_POS);
        x_buf[i] = xpt_spi_read(handle, XPT2046_CMD_Y_POS);
    }

    *x = xpt_filter(x_buf, READ_TIMES);
    *y = xpt_filter(y_buf, READ_TIMES);

    if(*x > 4095 || *y > 4095) return false;
    
    return true;
}

//检测屏幕是否被触摸
bool Xpt2046_Is_Press(xpt2046_handle_t* handle)
{
    if(handle == NULL) return false;

    if(GPIO_PIN_RESET == HAL_GPIO_ReadPin(handle->irq_port, handle->irq_pin))
    return true;

    return false;
}