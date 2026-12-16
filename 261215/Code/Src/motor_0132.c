#include "motor_0132.h"
Motor_t Motor[4];
void Motor_Decode_c(uint32_t StdId, uint8_t data[8]) {
	int i = StdId - 0x201;
	if (i < 0 || i > 3) return;
	Motor[i].angle = (uint16_t)data[0] << 8 | (uint16_t)data[1];
	Motor[i].rpm = (int16_t)((uint16_t)data[2] << 8 | (int16_t)data[3]);
	Motor[i].current = (int16_t)((uint16_t)data[4] << 8 | (int16_t)data[5]);
	Motor[i].temp = (uint8_t)data[6];
}
void Motor_InitAll_c(void){
	for(int i = 0; i < 4; i++){
		Motor[i].angle = 0;
		Motor[i].rpm = 0;
		Motor[i].current = 0;
		Motor[i].temp = 0;
		Motor[i].id = 0x201 + i;
	}
}
void Motor_SendCurrent_c(CAN_HandleTypeDef *hcan, const int16_t current[4], uint32_t StdId) {
	uint8_t tx[8];
	for (int i = 0; i < 4; i++) {
		tx[i * 2] = ((uint16_t)current[i] >> 8);
			tx[i * 2 + 1] = (uint16_t)current[i];
	}
	CAN_Send_c(hcan, StdId, tx);
}