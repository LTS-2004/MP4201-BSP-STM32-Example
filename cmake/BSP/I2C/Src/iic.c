/********************************************************************************
* @author: LTS
* @date: 25-7-24 上午10:55
* @version: 1.0
* @description: 软件模拟I2C，用于STM32F1、F4等
********************************************************************************/
#include "iic.h"

#ifdef SOFTWARE_I2C
    static void IIC_SDA_Mode_OUT(void);
    static void IIC_SDA_Mode_IN(void);

    static GPIO_InitTypeDef GPIO_InitStruct;

    /**
     * @brief 配置SDA引脚为开漏输出
     */
    static void IIC_SDA_Mode_OUT(void)
    {
        GPIO_InitStruct.Pin   = SDA_GPIO_PIN;
        GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull  = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(SDA_GPIO, &GPIO_InitStruct);
    }

    /**
     * @brief 配置SDA引脚为开漏输入
     */
    static void IIC_SDA_Mode_IN(void)
    {
        GPIO_InitStruct.Pin   = SDA_GPIO_PIN;
        GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull  = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(SDA_GPIO, &GPIO_InitStruct);
    }

    /**
     * @brief I2C开始信号
     */
    void IIC_Start(void)
    {
        IIC_SDA_Mode_OUT();

        SDA_H;
        SCL_H;
        Delay_us(5);

        SDA_L;
        Delay_us(5);

        SCL_L;
        Delay_us(5);
    }

    /**
     * @brief I2C停止信号
     */
    void IIC_Stop(void)
    {
        IIC_SDA_Mode_OUT();

        SDA_L;
        SCL_L;
        Delay_us(5);

        SCL_H;
        Delay_us(5);

        SDA_H;
        Delay_us(5);
    }

    /**
     * @brief IIC发送8位数据
     * @param data 8位数据 MSB 高位先发
     */
    void IIC_Send(uint8_t data)
    {
        uint8_t temp = 0;
        IIC_SDA_Mode_OUT();
        for (temp = 0x80; temp != 0; temp >>= 1)
        {
            if ((temp & data) == 0)
            {
                SDA_L;
            }
            else
            {
                SDA_H;
            }
            Delay_us(1);
            SCL_H;
            Delay_us(5);
            SCL_L;
        }
    }

    /**
     * @brief 检测ACK状态
     * @return 返回ACK状态 0为有效
     */
    uint8_t IIC_Wait_Ack(void)
    {
        uint8_t ack = 0;
        IIC_SDA_Mode_IN();

        SCL_H;
        Delay_us(5);

        if (SDA_READ == 1)
            ack = 1;
        else
            ack = 0;

        SCL_L;

        Delay_us(5);
        return ack;
    }

    /**
     * @brief I2C接收8位数据
     * @return 返回接收的8位数据
     */
    uint8_t IIC_Read(void)
    {
        uint8_t data = 0x00;

        SDA_H;
        IIC_SDA_Mode_IN();

        for (uint8_t temp = 0x80; temp != 0; temp >>= 1)
        {
            Delay_us(1);
            SCL_H;
            if (SDA_READ == 1)
            {
                data |= temp;
            }
            else
            {
                data &= ~temp;
            }
            SCL_L;
        }

        return data;
    }

    /**
     * @brief 主机发送应答信号
     * @param ack 0为应答 1为不应答
     */
    void IIC_Ack(uint8_t ack)
    {
        //设置为输出模式
        IIC_SDA_Mode_OUT();

        SDA_L;
        SCL_L;
        Delay_us(5);

        if (ack == 1)
            SDA_H;
        else
            SDA_L;
        Delay_us(5);

        SCL_H;
        Delay_us(5);
        SCL_L;
        Delay_us(5);
    }

#endif
