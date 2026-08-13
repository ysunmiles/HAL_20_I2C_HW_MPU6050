#include "i2c.h"
#include "MPU6050_Reg.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_i2c.h"
#include <stdint.h>

#define MPU6050_Addr 0b11010000

uint8_t MPU6050_GetID(void)
{
	uint8_t id;
	HAL_I2C_Mem_Read(&hi2c2, MPU6050_Addr, WHO_AM_I, 1, &id, 1, HAL_MAX_DELAY);
	return id;
}

void MPU6050_Init(void)
{
	uint8_t value;
	//具体配置内容参看寄存器映射手册
	value = 0x00; 
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, PWR_MGMT_1, 1, &value, 1, HAL_MAX_DELAY);
	value = 0x00;
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, PWR_MGMT_2, 1, &value, 1, HAL_MAX_DELAY);
	value = 0x10; 
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, SMPLRT_DIV, 1, &value, 1, HAL_MAX_DELAY);
	value = 0x06; 
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, CONFIG, 1, &value, 1, HAL_MAX_DELAY);
	value = 0x00; 
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, GYRO_CONFIG, 1, &value, 1, HAL_MAX_DELAY);
	value = 0x00; 
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_Addr, ACCEL_CONFIG, 1, &value, 1, HAL_MAX_DELAY);
}

void MPU6050_GetData(int16_t *AccX,	int16_t *AccY,	int16_t *AccZ,
					int16_t *GyroX,	int16_t *GyroY,	int16_t *GyroZ, int16_t *Temp)
{
	uint8_t data[14];  // 从 ACCEL_XOUT_H 开始连续读14字节
	
	// 一次读取所有数据：加速度(6字节) + 温度(2字节) + 陀螺仪(6字节)
	HAL_I2C_Mem_Read(&hi2c2, MPU6050_Addr, ACCEL_XOUT_H, 1, data, 14, HAL_MAX_DELAY);
	
	*AccX  = (data[0] << 8) | data[1];
	*AccY  = (data[2] << 8) | data[3];
	*AccZ  = (data[4] << 8) | data[5];
	*Temp  = (data[6] << 8) | data[7];
	*GyroX = (data[8] << 8) | data[9];
	*GyroY = (data[10] << 8) | data[11];
	*GyroZ = (data[12] << 8) | data[13];
}



