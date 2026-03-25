#include "stm32f1xx_hal.h"
#include "Timer.h"
TIM_HandleTypeDef htim2;
// 定义定时标志位（1表示定时到，需要执行发送/业务逻辑）
volatile uint8_t g_tim2_flag = 0;
void Timer_Init(){
    __HAL_RCC_TIM2_CLK_ENABLE();
    TIM_Base_InitTypeDef Timer_InitStruct;
    htim2.Instance=TIM2;
    Timer_InitStruct.AutoReloadPreload=TIM_AUTORELOAD_PRELOAD_ENABLE;//预装载缓冲，及写入ARR值立即生效还是等待更新事件生效
    Timer_InitStruct.ClockDivision=TIM_ICPSC_DIV1;
    Timer_InitStruct.CounterMode=TIM_COUNTERMODE_UP;
    Timer_InitStruct.Period=100-1;
    Timer_InitStruct.Prescaler=8000-1;
    Timer_InitStruct.RepetitionCounter=0;//重复计数器，高级定时器才有
    htim2.Init=Timer_InitStruct;

    HAL_TIM_Base_Init(&htim2);

    __HAL_TIM_ENABLE_IT(&htim2,TIM_IT_UPDATE);//开启更新中断

    HAL_NVIC_SetPriority(TIM2_IRQn,1,0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
   
    HAL_TIM_Base_Start(&htim2);
}
void TIM2_IRQHandler(){
    HAL_TIM_IRQHandler(&htim2);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if(htim->Instance==TIM2){
        g_tim2_flag=1;
    }
}
