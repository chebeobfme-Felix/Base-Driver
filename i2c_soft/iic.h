#ifndef __I2C_H
#define __I2C_H

#include <stdint.h>

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_SendByte(uint8_t Byte);
uint8_t I2C_ReceiveByte(void);
uint8_t I2C_Wait_ACK(void);
void I2C_Send_ACK(uint8_t ack);

#endif // __I2C_H
