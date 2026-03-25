#pragma once 
#define UART1_RX_BUF_SIZE 128
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern volatile uint8_t rx_head;
extern volatile uint8_t rx_tail;

void USART1_UART_Init();
void USART1_DMASend(uint8_t *buf,uint16_t len);
void USART1_DMASendString(const char*str);
void USART1_DMASendNumber(int32_t num);

uint8_t Serial_ReadChar(uint8_t*ch);





