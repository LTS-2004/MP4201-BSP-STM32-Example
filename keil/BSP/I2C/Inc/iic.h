/********************************************************************************
* @author: LTS
* @date: 25-7-24 上午10:55
* @version: 1.0
* @description: 
********************************************************************************/
#ifndef IIC_H
#define IIC_H

#include "gpio.h"
#include "Delay.h"

/*配置I2C的通信模式*/
#define HARDWARE_I2C
// #define SOFTWARE_I2C

#ifdef SOFTWARE_I2C
    #define SDA_GPIO GPIOB
    #define SCL_GPIO GPIOB
    #define SDA_GPIO_PIN GPIO_PIN_7
    #define SCL_GPIO_PIN GPIO_PIN_8

    #define SDA_H HAL_GPIO_WritePin(SDA_GPIO, SDA_GPIO_PIN, GPIO_PIN_SET)
    #define SDA_L HAL_GPIO_WritePin(SDA_GPIO, SDA_GPIO_PIN, GPIO_PIN_RESET)
    #define SCL_H HAL_GPIO_WritePin(SCL_GPIO, SCL_GPIO_PIN, GPIO_PIN_SET)
    #define SCL_L HAL_GPIO_WritePin(SCL_GPIO, SCL_GPIO_PIN, GPIO_PIN_RESET)
    #define SDA_READ HAL_GPIO_ReadPin(SDA_GPIO, SDA_GPIO_PIN)

    void IIC_Start(void);
    void IIC_Stop(void);
    void IIC_Send(uint8_t data);
    void IIC_Ack(uint8_t ack);
    uint8_t IIC_Wait_Ack(void);
    uint8_t IIC_Read(void);
#endif


#endif //IIC_H
