#include "mine_xpt2046.h"
/*static begin***********************************************************************/

/// @brief 读取最原始的ADC数据
/// @param hxpt 
/// @param spi_cmd 区分是x还是y轴的读取
/// @return 
static uint16_t mine_xpt2046_spi_read(mine_xpt2046_t* hxpt, uint8_t spi_cmd)
{
    if(!hxpt || !hxpt->is_init) return 0;

    //1.cs reset
    HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_RESET);

    //2.transmit read cmd
    if(HAL_OK != HAL_SPI_Transmit(hxpt->hspi, &spi_cmd, 1, 10))
    {
        HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_SET);
        return 0;
    }

    //3.wait for busy if required
    if(hxpt->bs_is_used)
    {
        uint32_t begin_time = 0;
        while(HAL_GPIO_ReadPin(hxpt->bs_gpio_port, hxpt->bs_gpio_pin) == GPIO_PIN_SET)
        {
            begin_time++;
            if(begin_time > 100) //暂定值
                break;
        }
    }

    //4.read data from spi
    uint8_t tmp_data[2] = {0};
    if(HAL_OK != HAL_SPI_Receive(hxpt->hspi, tmp_data, 2, 10))
    {
        HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_SET);
        return 0;       
    }

    //5.handle the data
    uint16_t tmpdata = (tmp_data[0] << 8) | tmp_data[1];
    
    if(hxpt->bs_is_used)
    {
        HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_SET);
        return (tmpdata >> 4) & 0x0FFF;
    }
    else
    {
        HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_SET);
        return (tmpdata >> 3) & 0x0FFF;   
    }
}

/// @brief 获得array的中位值（冒泡排序）
/// @param hxpt 
/// @param arr 
/// @param arr_lenth 
/// @return 
static uint16_t mine_xpt2046_get_average_data(mine_xpt2046_t* hxpt, 
                                             uint16_t* arr, uint8_t arr_lenth)
{
    if(!hxpt || !hxpt->is_init || !arr || !arr_lenth) return 0;

    for(uint8_t i = 0; i < arr_lenth - 1; i++)
    {
        for(uint8_t j = 0; j < arr_lenth - i - 1; j++)
        {
            if(arr[j] > arr[j+1])
            {
                uint16_t tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
            }
        }
    }
    return arr[arr_lenth / 2];
}

/*static end*************************************************************************/


/*public begin***********************************************************************/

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
                          bool bs_used)
{
    if(!hxpt|| !hspi|| !cs_port|| !irq_port|| !cs_pin|| !irq_pin)
        return -EINVAL;
    if(bs_used) if(!bs_port|| !bs_pin) return -EINVAL;

    hxpt->hspi          = hspi;
    hxpt->cs_gpio_port  = cs_port;
    hxpt->cs_gpio_pin   = cs_pin;
    hxpt->irq_gpio_port = irq_port;
    hxpt->irq_gpio_pin  = irq_pin;
    hxpt->bs_gpio_port  = bs_port;  
    hxpt->bs_gpio_pin   = bs_pin;
    hxpt->bs_is_used    = bs_used;

    HAL_GPIO_WritePin(hxpt->cs_gpio_port, hxpt->cs_gpio_pin, GPIO_PIN_SET);
    
    hxpt->is_init = true;
    return SUCCESS;
}

/// @brief 检测屏幕是否被触摸
/// @param hxpt 
/// @return 
bool Mine_Xpt2046_Is_Pressed(mine_xpt2046_t* hxpt)
{
    if(!hxpt || !hxpt ->is_init) return false;

    if(HAL_GPIO_ReadPin(hxpt->irq_gpio_port, hxpt->irq_gpio_pin) == GPIO_PIN_RESET)
        return true;
    return false;
}

/// @brief 读取原始ADC转化的值（待转化）
/// @param hxpt 
/// @param x 读到的x轴值
/// @param y 读到的y轴值
/// @return 
bool Mine_Xpt2046_Read_Raw_Date(mine_xpt2046_t* hxpt,
                                uint16_t* x, uint16_t* y)
{
    if(!hxpt || !hxpt->is_init || !x || !y) return false;
    
    uint16_t m_x[MINE_READ_TIMES] = {0};
    uint16_t m_y[MINE_READ_TIMES] = {0};

    for(uint8_t i = 0; i < MINE_READ_TIMES; i++)
    {
        m_x[i] = mine_xpt2046_spi_read(hxpt, MINE_XPT2046_CMD_Y_POS);
        m_y[i] = mine_xpt2046_spi_read(hxpt, MINE_XPT2046_CMD_X_POS);
    }
    uint16_t tmp_x = mine_xpt2046_get_average_data(hxpt, m_x, MINE_READ_TIMES);
    uint16_t tmp_y = mine_xpt2046_get_average_data(hxpt, m_y, MINE_READ_TIMES);

    if(tmp_x > 4095) return false;
    if(tmp_y > 4095) return false;

    *x = tmp_x;
    *y = tmp_y;
    return true;
}


/*public end*************************************************************************/
