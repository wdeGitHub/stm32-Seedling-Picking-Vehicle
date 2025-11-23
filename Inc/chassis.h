#ifndef __Chassis_H_
#define __Chassis_H_
/*
	1 4
	2 3   
*/
#include "stm32f4xx_hal.h"
#include "math.h"
#include "pid.h"
#include "main.h"

#define ABS(x)   ((x>0)? (x):(-x))  //ȡ����ֵ

#define ER_FFcdistance 0.192500
#define ER_FBcdistance 0.155000

#define c 0.135
#define k 0.21

#define MAX_CHASSIS_VX_SPEED 5000
#define MAX_CHASSIS_VY_SPEED 5000
#define MAX_CHASSIS_VW_SPEED 4000
//定义各个方向的的最大速度

typedef struct
{
    float vx;
    float vy;
    float vw;
} Chassis_set_speed;
//对速度进行分解
void Mecanum_calc(Chassis_set_speed* chassis_set_speed,const int each_max_spd,float speed[]);
//麦轮的速度的分解
void Mec_RC(DBUS* rc_data,Chassis_set_speed* chassis_data);
//遥控器的输入
void chassis_ctrl(void);
//地盘控制的总程序
#endif
