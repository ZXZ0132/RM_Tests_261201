#include "remote_0132.h"
Remote_t Remote;
uint8_t remote_buf[18];
void Remote_Init_c(UART_HandleTypeDef *huart){
    HAL_UART_Receive_DMA(huart, remote_buf, 18);
    __HAL_UART_ENABLE_IT(huart, UART_IT_IDLE);
    for(int i = 0; i < 4; i++){Remote.ch[i] = 0;}
    Remote.s1 = 0;
    Remote.s2 = 0;     
    Remote.last_tick = 0;
    Remote.online_status = 0;
}/*BEGIN 2中调用*/
void Remote_Parse_c(const uint8_t data[18]){
    Remote.ch[0] = (data[0] | (data[1] << 8)) & 0x07FF;
    Remote.ch[1] = ((data[2] << 5) | (data[1] >> 3)) & 0x07FF;  
    Remote.ch[2] = ((data[4] << 10) | (data[3] << 2) | (data[2]>>6)) & 0x7FF;
    Remote.ch[3] = ((data[5] << 7) | (data[4] >> 1)) & 0x7FF;
    Remote.s2 = (data[5] >> 4) & 0x03;
    Remote.s1 = (data[5] >> 6);
    for(int i = 0; i < 4; i++){
        Remote.ch[i] = (Remote.ch[i] - 1024) / 660;
    }
    for(int i = 0; i < 4; i++){
        if(Remote.ch[i] < 0.03 && Remote.ch[i] > -0.03){
            Remote.ch[i] = 0;
        }
    }
    Remote.last_tick = HAL_GetTick();
    Remote.online_status = 1;
}/*解算*/
uint8_t Remote_IsOnline_c(void){
    if(HAL_GetTick() - Remote.last_tick > 100){
    for(int i = 0; i < 4; i++){Remote.ch[i] = 0;}
    Remote.online_status = 0;
    Remote.s1 = 0;
    Remote.s2 = 0;
    }
    /*123*/
    return Remote.online_status;
}