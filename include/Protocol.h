#pragma once
#include "stm32f1xx_hal.h"
#define PROTOCOL_MPU6050_FRAME_HEAD1   0xAA
#define PROTOCOL_MPU6050_FRAME_HEAD2   0x55
#define PROTOCOL_MPU6050_FRAME_TAIL1   0xFE
#define DATA_LENGTH 0x0C
void Protocol_PackMPU6050Frame(int16_t AccX,int16_t AccY,int16_t AccZ,int16_t GyroX,int16_t GyroY,int16_t GyroZ);