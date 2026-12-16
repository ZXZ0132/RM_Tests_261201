#include "can_0132.h"
#include "can.h"
void CAN_Init_c(CAN_HandleTypeDef *hcan) {
	CAN_FilterTypeDef f;

	f.FilterBank = 0;                             
	f.FilterMode = CAN_FILTERMODE_IDMASK;         
	f.FilterScale = CAN_FILTERSCALE_32BIT;         
	f.FilterIdHigh = (0x200 & 0x7FF) << 5;          
	f.FilterIdLow = 0;
	f.FilterMaskIdHigh = (0x7F8 & 0x7FF) << 5;          
	f.FilterMaskIdLow = 0;
	f.FilterFIFOAssignment = CAN_RX_FIFO0;                  
	f.FilterActivation = ENABLE;
	f.SlaveStartFilterBank = 14;                            

	HAL_CAN_ConfigFilter(hcan, &f);
	HAL_CAN_Start(hcan);
	HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
}
void CAN_Send_c(CAN_HandleTypeDef *hcan, uint32_t StdId, uint8_t data[8]) {
	CAN_TxHeaderTypeDef rx;
	uint32_t mailbox;
	rx.StdId = StdId;
	rx.ExtId = 0x000;
	rx.IDE = CAN_ID_STD;
	rx.RTR = CAN_RTR_DATA;
	rx.DLC = 8;
	rx.TransmitGlobalTime = DISABLE;
	HAL_CAN_AddTxMessage(hcan, &rx, data, &mailbox);
}