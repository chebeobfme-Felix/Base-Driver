#ifndef __IIC_REG_H
#define __IIC_REG_H

#include "stm32f1xx_hal.h"

void I2C_Address(void);
void I2C_WriteReg(uint8_t reg_addr, uint8_t data);
uint8_t I2C_ReadReg(uint8_t reg_addr);



#endif // __IIC_REG_H
