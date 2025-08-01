/********************************************************************************
* @author: LTS
* @date: 25-7-24 上午11:09
* @version: 1.0
* @description: 
********************************************************************************/
#ifndef DELAY_H
#define DELAY_H

#include "stdint.h"
#include "stm32g0xx_hal.h"

#define CPU_FREQ 64 // MHz

void Delay_us(uint32_t us);

#endif //DELAY_H
