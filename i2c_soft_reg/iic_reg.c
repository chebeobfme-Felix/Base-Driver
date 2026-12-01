#include "iic_reg.h"
#include "iic.h"
#include <stdio.h>

#define MPU6050_ADDRESS 0xD0					//如果是7位地址，最低位补0,（写0，读1）


//I2C寻址
void I2C_Address(void)
{
	uint16_t i = 0;								//uint16_t保证不会死循环
	uint8_t address = 0;
    for(i = 0; i< 256; i++)
    {
		I2C_Start();
        I2C_SendByte(i);
		if(I2C_Wait_ACK() == 0)
		{
			I2C_Stop();
			address = i;
			printf("Address:0x%02X" , address);			//%x显示16进制数
			return;
		}
		I2C_Stop();
    }
	if(address != 0)
	{
		printf("未找到地址");
	}	
}


//I2C写寄存器
void I2C_WriteReg(uint8_t reg_addr, uint8_t data)
{
    I2C_Start();
	I2C_SendByte(MPU6050_ADDRESS);
    I2C_Wait_ACK();
	I2C_SendByte(reg_addr);
    I2C_Wait_ACK();
	I2C_SendByte(data);
    I2C_Wait_ACK();
	I2C_Stop();
}



//I2C读寄存器
//读写位为1
uint8_t I2C_ReadReg(uint8_t reg_addr)
{
	uint8_t reg_data = 0;
	
    I2C_Start();
	I2C_SendByte(MPU6050_ADDRESS);
    I2C_Wait_ACK();
	I2C_SendByte(reg_addr);
    I2C_Wait_ACK();
	I2C_Stop();
	
	I2C_Start();
	I2C_SendByte(MPU6050_ADDRESS | 0x01);
    I2C_Wait_ACK();
	reg_data = I2C_ReceiveByte();
	I2C_Send_ACK(1);						//无应答表示只接收
	I2C_Stop();
	
	return reg_data;
}





