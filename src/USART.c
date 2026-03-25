#include "stm32f1xx_hal.h"
#include "USART.h"
#include <string.h>
volatile uint8_t g_temp_rx = 0; // 新增全局临时接收变量，用于中断接收
DMA_HandleTypeDef hdma_usart1_tx; // USART1_TX -> DMA1_Channel4
static volatile uint8_t g_uart1_dma_tx_busy = 0;
UART_HandleTypeDef huart1;

static uint8_t rx_buf[UART1_RX_BUF_SIZE] = {0}; 
volatile uint8_t rx_head=0;
volatile uint8_t rx_tail=0;


void USART1_UART_Init(){
    huart1.Instance=USART1;
    huart1.Init.BaudRate=115200;//波特率
    huart1.Init.HwFlowCtl=UART_HWCONTROL_NONE;//无硬件流控制
    huart1.Init.Mode=UART_MODE_TX_RX;//收发模式
    huart1.Init.OverSampling=UART_OVERSAMPLING_16;//过采样16倍
    huart1.Init.Parity=UART_PARITY_NONE;//无奇偶校验
    huart1.Init.StopBits=UART_STOPBITS_1;//1位停止位
    huart1.Init.WordLength=UART_WORDLENGTH_8B;//8位数据位
    HAL_UART_Init(&huart1);
    HAL_UART_Receive_IT(&huart1,(uint8_t*)&g_temp_rx,1);
}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle){
// 不需要在 main 函数中手动调用，它是由 HAL 库底层自动触发调用的 而非用户显式调用。
// HAL_UART_Init：负责串口通用参数初始化（波特率、校验位等），是 HAL 库通用逻辑；
// HAL_UART_MspInit：负责串口底层硬件初始化（GPIO、时钟、中断），
// 是和 STM32F1 芯片强相关的逻辑，由用户重写实现    
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  
  if(uartHandle->Instance==USART1)
  {
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Mode=GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pin=GPIO_PIN_9;
    GPIO_InitStruct.Pull=GPIO_PULLUP;
    GPIO_InitStruct.Speed=GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA,&GPIO_InitStruct);

    GPIO_InitStruct.Mode=GPIO_MODE_INPUT;
    GPIO_InitStruct.Pin=GPIO_PIN_10;
    GPIO_InitStruct.Pull=GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA,&GPIO_InitStruct);
    
    HAL_NVIC_SetPriority(USART1_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);

    __HAL_RCC_DMA1_CLK_ENABLE(); // 使能DMA1时钟
    
    // 初始化DMA句柄
    hdma_usart1_tx.Instance = DMA1_Channel4; // USART1_TX对应DMA1_Channel4
    hdma_usart1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_usart1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_usart1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_usart1_tx.Init.Mode = DMA_NORMAL;
    hdma_usart1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_usart1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_usart1_tx.Init.Priority = DMA_PRIORITY_MEDIUM;
    if (HAL_DMA_Init(&hdma_usart1_tx) != HAL_OK){
      while(1);
    }

    __HAL_LINKDMA(uartHandle, hdmatx, hdma_usart1_tx);
    HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 1, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn);
  }
}

void USART1_DMASend(uint8_t *buf,uint16_t len){
    if(g_uart1_dma_tx_busy==0&&buf!=NULL&&len!=0){
        g_uart1_dma_tx_busy=1;
        HAL_UART_Transmit_DMA(&huart1,buf,len);
    }
}

void USART1_DMASendString(const char*str){
    if(g_uart1_dma_tx_busy==0&&str!=NULL){
        USART1_DMASend((uint8_t*)str,strlen(str));
    }        
}

void USART1_DMASendNumber(int32_t num){
    uint8_t i=0;
    static char group[16]={0};
    uint8_t sign;
    if(num==0){
        group[i++] = '0'; 
    }
    else{
        if(num>0){
            sign=0;
        }
        else{
            sign=1;
            num=-num;
        }
        while(num>0){
            group[i++]=num%10+'0';//串口发送的是字符的 ASCII 码
            num/=10;
        }
        if(sign==0)group[i++]='+';
        else if(sign==1)group[i++]='-';
        for(uint8_t j=0; j < i/2; j++){
            uint8_t temp = group[j];
            group[j] = group[i-1-j];
            group[i-1-j] = temp;
        }    
    }
    USART1_DMASend((uint8_t*)group,i);
}

uint8_t Serial_ReadChar(uint8_t*ch){
    if(rx_head==rx_tail)return 0;
    *ch=rx_buf[rx_tail++];
    if(rx_tail>=UART1_RX_BUF_SIZE)rx_tail=0;
    return 1;
}

void DMA1_Channel4_IRQHandler(){
    HAL_DMA_IRQHandler(&hdma_usart1_tx);
} 

void USART1_IRQHandler(void){//DMA模式下不使用，保留防止异常
  HAL_UART_IRQHandler(&huart1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef*huart){
    if(huart->Instance==USART1){
        uint8_t next_head=rx_head+1;
        if(next_head>=UART1_RX_BUF_SIZE) next_head=0;
        if(next_head!=rx_tail){
            rx_buf[rx_head]=g_temp_rx;
            rx_head=next_head;
        }
        HAL_UART_Receive_IT(&huart1,(uint8_t*)&g_temp_rx,1);
    }
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef*huart){
    if (huart->Instance == USART1)
    {
        g_uart1_dma_tx_busy = 0; // 发送完成，置为空闲）
    }    
}
