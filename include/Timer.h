#pragma once
#include "stm32f1xx_hal.h"
void Timer_Init();
extern TIM_HandleTypeDef htim2;
extern volatile uint8_t g_tim2_flag;