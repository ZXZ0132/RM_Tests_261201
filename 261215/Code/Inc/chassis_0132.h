#ifndef _CHASSIS_0132_H
#define _CHASSIS_0132_H


#define CHASSIS_HALF_WB 0.30f /*半轴距*/
#define CHASSIS_HALF_TRACK 0.25f /*半轮距*/
#define CHASSIS_WHEEL_R     0.05f     /* 轮半径*/
#define CHASSIS_PERIOD         0.005f    /* TIM周期 */
#define PI 3.1415926f

typedef struct {
	float Vx, Vy, Wz;
	float chassis_motor_rpm[4];
}Chassis_t;
extern Chassis_t Chassis;
void Chassis_Init(void);
void Chassis_SetSpeed(float Vx, float Vy, float Wz);
void Chassis_Calculate(void);

#endif