#pragma once
#include "stm32f1xx_hal.h"
extern I2C_HandleTypeDef hi2c2;
void MPU6050_Hard_I2C_Init();
HAL_StatusTypeDef MPU6050_Hard_I2C_Write(uint8_t RegAddr,uint8_t Data);
HAL_StatusTypeDef MPU6050_Hard_I2C_Read(uint8_t RegAddr,uint8_t *pData);
void MPU6050_GetData(float*AccX ,float*AccY ,float*AccZ,float*GyroX,float*GyroY,float*GyroZ,int16_t*AccX_16 ,int16_t*AccY_16 ,int16_t*AccZ_16,int16_t*GyroX_16,int16_t*GyroY_16,int16_t*GyroZ_16);
float AccRaw2g(int16_t raw_accel);
float GyroRaw2Dps(int16_t raw_gyro);
