#include "stm32f1xx_hal.h"
#include "Protocol.h"
#include "USART.h"
static uint8_t frame[17];
//负责帧的打包
void Protocol_PackMPU6050Frame(int16_t AccX,int16_t AccY,int16_t AccZ,int16_t GyroX,int16_t GyroY,int16_t GyroZ){
    uint8_t temp_h, temp_l,i=0; // 临时存储uint16_t的高8位、低8位   
    uint8_t check_sum=DATA_LENGTH;
    frame[i++]=PROTOCOL_MPU6050_FRAME_HEAD1;
    frame[i++]=PROTOCOL_MPU6050_FRAME_HEAD2;
    frame[i++]=DATA_LENGTH;
    // 封装uint16_t拆分发送的宏（简化代码，避免重复）
    #define SEND_U16_DATA(u16_val) do{ \
        temp_l = (u16_val) & 0xFF;    \
        temp_h = (u16_val) >> 8;     \
        frame[i++]=temp_h;     \
        frame[i++]=temp_l;     \
        check_sum += temp_h;         \
        check_sum += temp_l;         \
    }while(0)

    // 依次发送AccX/Y/Z、GyroX/Y/Z，自动拆分字节+累加校验
    SEND_U16_DATA(AccX);
    SEND_U16_DATA(AccY);
    SEND_U16_DATA(AccZ);
    SEND_U16_DATA(GyroX);
    SEND_U16_DATA(GyroY);
    SEND_U16_DATA(GyroZ);

    // 销毁临时宏，避免污染其他代码
    #undef SEND_U16_DATA
    frame[i++]=check_sum&0xFF;
    frame[i++]=PROTOCOL_MPU6050_FRAME_TAIL1;
    USART1_DMASend(frame,17);
}       
    