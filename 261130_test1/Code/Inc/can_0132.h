#ifndef _can_0132_h
#define _can_0132_h
#include <stdint.h>
#include "can.h"
void CAN_Init_c(CAN_HandleTypeDef *hcan);
void CAN_Send_c(CAN_HandleTypeDef *hcan, uint32_t StdID, uint8_t data[8]);
#endif
