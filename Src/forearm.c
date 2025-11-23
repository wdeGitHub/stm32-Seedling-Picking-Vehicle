/*
#include "main.h"
#include "can.h"
#include "pid.h"
#include "forearm.h"
#include "stdio.h"
extern DBUS remoter_data;
extern motor_measure_t motor_backdata[8];

fp32 forearm_pid_init[3] = {0.3, 0.00f, 0.00f};//current
fp32 forearm_pid_init_1[3] = {1.51f, 0.15f, 0.02f};//speed
fp32 forearm_pid_init_2[3] = {12.25f, 0.0f, 1.00f};//pos


int16_t forearm_send_data[2];

PidTypeDef forearm_pid_toolbag; 	//current
PidTypeDef forearm_pid_toolbag_1;	//speed
PidTypeDef forearm_pid_toolbag_2;	//pos
*/
/*
   	head
   6    5
*/
/*
void forearm_ctrl(void)
{
	PID_init(&forearm_pid_toolbag, PID_POSITION, forearm_pid_init, 8000, 8000);
	PID_init(&forearm_pid_toolbag_1, PID_POSITION, forearm_pid_init_1, 1300, 1300);
	PID_init(&forearm_pid_toolbag_2, PID_POSITION, forearm_pid_init_2, 8000, 8000);

	if(remoter_data.rc.sw > 0)
	{
		motor_backdata[4].set = 155;
		motor_backdata[5].set = -155;
	}
	else if(remoter_data.rc.sw < 0)
	{
		motor_backdata[4].set = 20;
		motor_backdata[5].set = -20;
	}
	for(int i = 0; i < 2; i++)
	{
		PID_Calc(&forearm_pid_toolbag_2, motor_backdata[i + 4].angle, motor_backdata[i + 4].set);
		PID_Calc(&forearm_pid_toolbag_1, motor_backdata[i + 4].speed_rpm, forearm_pid_toolbag_2.out);
		forearm_send_data[i] = forearm_pid_toolbag_1.out;
	}
	CAN_cmd_forearm(forearm_send_data[0],forearm_send_data[1]);
	HAL_Delay(5);
*/
//	PID_init(&forearm_pid_toolbag, PID_POSITION, forearm_pid_init, 8000, 8000);
//	PID_init(&forearm_pid_toolbag_1, PID_POSITION, forearm_pid_init_1, 1500, 1500);
//	PID_init(&forearm_pid_toolbag_2, PID_POSITION, forearm_pid_init_2, 8000, 8000);
//
//	if(remoter_data.rc.sw > 0)
//	{
//		motor_backdata[4].set = 155;
//		motor_backdata[5].set = -155;
//	}
//	else if(remoter_data.rc.sw < 0)
//	{
//		motor_backdata[4].set = 20;
//		motor_backdata[5].set = -20;
//	}
//	for(int i = 0; i < 2; i++)
//	{
//		PID_Calc(&forearm_pid_toolbag_2, motor_backdata[i + 4].angle, motor_backdata[i + 4].set);
//		PID_Calc(&forearm_pid_toolbag_1, motor_backdata[i + 4].speed_rpm, forearm_pid_toolbag_2.out);
//		PID_Calc(&forearm_pid_toolbag, motor_backdata[i + 4].real_current, forearm_pid_toolbag_1.out);
//		forearm_send_data[i] = forearm_pid_toolbag_1.out;
//	}
//	CAN_cmd_forearm(forearm_send_data[0],forearm_send_data[1]);
//	HAL_Delay(5);
//}

