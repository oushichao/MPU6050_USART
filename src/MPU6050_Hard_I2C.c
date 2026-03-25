#include "stm32f1xx_hal.h"
#include "MPU6050_Hard_I2C.h"
#include "MPU6050_Reg.h"
#define MPU6050_ADDR 0xD0  // MPU6050 7位地址0x68左移1位（写地址），读地址为0xD1
#define MPU6050_TIMEOUT 100 // 超时时间100ms
I2C_HandleTypeDef hi2c2;

void MPU6050_Hard_I2C_Init(){
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_I2C2_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.Mode=GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pin=GPIO_PIN_10|GPIO_PIN_11;
    GPIO_InitStruct.Pull=GPIO_PULLUP;
    GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB,&GPIO_InitStruct);

    I2C_InitTypeDef MPU6050_Hard_I2C_InitStruct;
    hi2c2.Instance=I2C2;
    MPU6050_Hard_I2C_InitStruct.AddressingMode=I2C_ADDRESSINGMODE_7BIT;//其为寻址
    MPU6050_Hard_I2C_InitStruct.ClockSpeed=100000;//100KHz标准模式
    MPU6050_Hard_I2C_InitStruct.DutyCycle=I2C_DUTYCYCLE_2;
    //快速模式下生效（400KHz）,时钟占空比1:2,频率大于100KHz有用，小于占空比都为1:1
    MPU6050_Hard_I2C_InitStruct.GeneralCallMode=I2C_GENERALCALL_DISABLE;//关闭广播
    MPU6050_Hard_I2C_InitStruct.NoStretchMode=I2C_NOSTRETCH_DISABLE;//开启时钟拉伸
    MPU6050_Hard_I2C_InitStruct.OwnAddress1=0x01;//主机地址（可随便设置）
    MPU6050_Hard_I2C_InitStruct.OwnAddress2=0x00;//备用地址
    
    hi2c2.Init=MPU6050_Hard_I2C_InitStruct;
    HAL_I2C_Init(&hi2c2);
    MPU6050_Hard_I2C_Write(0x6B, 0x00);
}
//自带函数等待
HAL_StatusTypeDef MPU6050_Hard_I2C_Write(uint8_t RegAddr,uint8_t Data){
 // 函数参数：I2C句柄 | 从机地址 | 寄存器地址
 // | 寄存器地址位数(8位) | 数据缓冲区 | 数据长度 | 超时    
    return  HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, RegAddr,
         I2C_MEMADD_SIZE_8BIT, &Data, 1, MPU6050_TIMEOUT);
}
HAL_StatusTypeDef MPU6050_Hard_I2C_Read(uint8_t RegAddr,uint8_t *pData){
    return HAL_I2C_Mem_Read(&hi2c2, MPU6050_ADDR, RegAddr,
         I2C_MEMADD_SIZE_8BIT, pData, 1, MPU6050_TIMEOUT);
}

void MPU6050_GetData(float*AccX ,float*AccY ,float*AccZ,float*GyroX,float*GyroY,float*GyroZ,int16_t*AccX_16 ,int16_t*AccY_16 ,int16_t*AccZ_16,int16_t*GyroX_16,int16_t*GyroY_16,int16_t*GyroZ_16){
	uint8_t DataH,DataL;
	//加速度
	// 读取加速度原始值（高低8位拼接为16位有符号数）
	MPU6050_Hard_I2C_Read(MPU6050_ACCEL_XOUT_H,&DataH); // 【修正】传地址&DataH
    MPU6050_Hard_I2C_Read(MPU6050_ACCEL_XOUT_L,&DataL);
    *AccX_16 = (int16_t)(DataH << 8 | DataL);

    MPU6050_Hard_I2C_Read(MPU6050_ACCEL_YOUT_H,&DataH);
    MPU6050_Hard_I2C_Read(MPU6050_ACCEL_YOUT_L,&DataL);
	*AccY_16 = (int16_t)(DataH << 8 | DataL);

    MPU6050_Hard_I2C_Read(MPU6050_ACCEL_ZOUT_H,&DataH);
    MPU6050_Hard_I2C_Read(MPU6050_ACCEL_ZOUT_L,&DataL);
	*AccZ_16 = (int16_t)(DataH << 8 | DataL);

	// 读取陀螺仪原始值（高低8位拼接为16位有符号数）
	MPU6050_Hard_I2C_Read(MPU6050_GYRO_XOUT_H,&DataH);
    MPU6050_Hard_I2C_Read(MPU6050_GYRO_XOUT_L,&DataL);
	*GyroX_16 = (int16_t)(DataH << 8 | DataL);

	MPU6050_Hard_I2C_Read(MPU6050_GYRO_YOUT_H,&DataH);
    MPU6050_Hard_I2C_Read(MPU6050_GYRO_YOUT_L,&DataL);
	*GyroY_16 = (int16_t)(DataH << 8 | DataL);

	MPU6050_Hard_I2C_Read(MPU6050_GYRO_ZOUT_H,&DataH);
    MPU6050_Hard_I2C_Read(MPU6050_GYRO_ZOUT_L,&DataL);
	*GyroZ_16= (int16_t)(DataH << 8 | DataL);

    *AccX = AccRaw2g(*AccX_16);
    *AccY = AccRaw2g(*AccY_16);
    *AccZ = AccRaw2g(*AccZ_16);
    *GyroX = GyroRaw2Dps(*GyroX_16);
    *GyroY = GyroRaw2Dps(*GyroY_16);
    *GyroZ = GyroRaw2Dps(*GyroZ_16);
}

// 加速度计原始值转g单位（适配±2g量程，灵敏度1/16384）
float AccRaw2g(int16_t raw_accel){
    // 直接用原始值乘以换算因子，返回浮点型结果
    return (float)raw_accel / 16384.0f;
}
// 陀螺仪原始值转°/s（代码中陀螺仪配置也是±250°/s，因子1/131.0）
float GyroRaw2Dps(int16_t raw_gyro){
    return (float)raw_gyro / 131.0f;
}