#include "chassis_0132.h"
Chassis_t Chassis;
void Chassis_Init(void) {
	Chassis.Vx = 0;
	Chassis.Vy = 0;
	Chassis.Wz = 0;
	for (int i = 0; i < 4; i++){
		Chassis.chassis_motor_rpm[i] = 0;
	}
}
void Chassis_SetSpeed(float Vx, float Vy, float Wz) {
	Chassis.Vx = Vx;
	Chassis.Vy = Vy;
	Chassis.Wz = Wz;
}
void Chassis_Calculate(void) {
	Chassis.chassis_motor_rpm[0] = 
		(Chassis.Vx - Chassis.Vy - Chassis.Wz * (CHASSIS_HALF_WB + CHASSIS_HALF_TRACK))*30 / (PI * CHASSIS_WHEEL_R); /*LF*/
	Chassis.chassis_motor_rpm[1] =
		(Chassis.Vx + Chassis.Vy + Chassis.Wz * (CHASSIS_HALF_WB + CHASSIS_HALF_TRACK)) *30/ (PI * CHASSIS_WHEEL_R);/*RF*/
	Chassis.chassis_motor_rpm[2] =
		(Chassis.Vx + Chassis.Vy + Chassis.Wz * (-CHASSIS_HALF_WB - CHASSIS_HALF_TRACK)) *30/ (PI * CHASSIS_WHEEL_R);/*LB*/
	Chassis.chassis_motor_rpm[3] =
		(Chassis.Vx - Chassis.Vy + Chassis.Wz * (CHASSIS_HALF_WB + CHASSIS_HALF_TRACK)) *30/ (PI * CHASSIS_WHEEL_R);/*RB*/
}