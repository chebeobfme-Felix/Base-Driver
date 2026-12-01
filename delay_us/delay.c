#include "delay.h"
#include "stm32f1xx_hal.h"
#include <stdint.h>

void DWT_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;              //使能DWT
    DWT->CYCCNT = 0;                                            //计数器清零
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;                        //使能计数器
}

static uint32_t DWT_TickCount(void)
{
    return DWT->CYCCNT;
}

//通过DWT定时器实现us级延时
void delay_us(uint32_t us)
{
    uint32_t starttick = DWT_TickCount();                                      
    uint32_t delayticks = us * (HAL_RCC_GetHCLKFreq() / 1000000U);
    while ((DWT_TickCount() - starttick) < delayticks);
}

