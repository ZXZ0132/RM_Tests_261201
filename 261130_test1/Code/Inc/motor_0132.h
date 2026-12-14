#ifndef _motor_0132_h
#define _motor_0132_h
#include <stdint.h>
#include "can_0132.h"
typedef struct {
    float   angle;        
    float   rpm;        
    float   current;      
    float   temp;               
    uint32_t id;          
}Motor_t;
extern Motor_t Motor[4];
void Motor_InitAll_c(void);
void Motor_Decode_c(uint32_t StdId, uint8_t data[8]);
void Motor_SendCurrent_c(CAN_HandleTypeDef *hcan, const int16_t current[4], uint32_t StdId);
#endif