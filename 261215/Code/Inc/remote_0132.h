#ifndef __remote_0132_h
#define __remote_0132_h
#include <stdint.h>
#include "usart.h"
void Remote_Init_c(UART_HandleTypeDef *huart);/*Initialize*/
void Remote_Parse_c(const uint8_t data[18]);/*解算*/
uint8_t Remote_IsOnline_c(void);
typedef struct{
    float ch[4];       /* 归一化 [-1, +1] */
    uint8_t s1, s2;      /* 1=上 2=下 3=中 */
    uint32_t last_tick;   /* 最后收帧时刻 ms */
    uint8_t online_status;      /* 1=在线 0=掉线 */
}Remote_t;
extern Remote_t Remote;
extern uint8_t remote_buf[18];
/*123*/
#endif