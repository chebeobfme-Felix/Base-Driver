#include "iic.h"
#include "stm32f1xx_hal.h"
#include "delay.h"
#include <stdint.h>

#define SCL_PIN GPIO_PIN_8
#define SDA_PIN GPIO_PIN_9


void I2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = SCL_PIN | SDA_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static void I2C_SCL(uint8_t state)
{
    if(state)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET);
    }
}

static void I2C_SDA(uint8_t state)
{
    if(state)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET);
    }
}

void I2C_Start(void)
{
    I2C_SDA(1);
    I2C_SCL(1);
    delay_us(5);
    I2C_SDA(0);
    delay_us(5);
    I2C_SCL(0);
    delay_us(5);
}


void I2C_Stop(void)
{
    I2C_SCL(0);
    I2C_SDA(0);
    delay_us(5);
    I2C_SCL(1);
    delay_us(5);
    I2C_SDA(1);
    delay_us(5);
}

void I2C_SendByte(uint8_t Byte)
{
    uint8_t i = 0;
    for(i = 0; i<8; i++)
    {
        I2C_SCL(0);
        if(Byte & (0x80 >> i))
        {
            I2C_SDA(1);
        }
        else
        {
            I2C_SDA(0);
        }
        I2C_SCL(1);
        delay_us(5);
    }
}

uint8_t I2C_ReceiveByte(void)
{
	uint8_t i = 0;
	uint8_t byte = 0x00;
	I2C_SCL(0);
    I2C_SDA(1);
	delay_us(5);
	for(i = 0; i < 8; i++)
	{
		I2C_SCL(1);
		if(HAL_GPIO_ReadPin(GPIOB, SDA_PIN))
		{
			byte |= (0x80 >> i);
		}
		I2C_SCL(0);
		delay_us(5);
	}
	return byte;
}

uint8_t I2C_Wait_ACK(void)
{
    uint8_t ack_out_of_time = 0;                //应答超时
    I2C_SCL(0);
    I2C_SDA(1);
    delay_us(5);
	I2C_SCL(1);
    while(HAL_GPIO_ReadPin(GPIOB, SDA_PIN) == GPIO_PIN_SET)
    {
        ack_out_of_time++;
        if(ack_out_of_time > 100)
        {
            I2C_Stop();
            return 1;
        }
    }
    I2C_SCL(0);
    delay_us(5);
    return 0;
}

void I2C_Send_ACK(uint8_t ack)
{
    I2C_SDA(1);
    I2C_SCL(0);
    delay_us(5);
    if(ack)
    {
        I2C_SDA(1);
    }
    else
    {
        I2C_SDA(0);
    }
    I2C_SCL(1);
    delay_us(5);
}
