/********************************************************************************
* @author: LTS
* @date: 25-7-24 上午11:09
* @version: 1.0
* @description: 
********************************************************************************/
#include "Delay.h"

void Delay_us(uint32_t us)
{
    uint32_t startval, tickn, delays, wait;

    startval = SysTick->VAL;
    tickn    = HAL_GetTick();
    delays   = us * CPU_FREQ;

    if (delays > startval)
    {
        while (HAL_GetTick() == tickn)
        {
        }
        wait = CPU_FREQ * 1000 + startval - delays;
        while (wait < SysTick->VAL)
        {
        }
    }
    else
    {
        wait = startval - delays;
        while (wait < SysTick->VAL && HAL_GetTick() == tickn)
        {
        }
    }
}
