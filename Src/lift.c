#include "lift.h"
#include "main.h"
#include "can.h"
#include "pid.h"
#include "math.h"
#include "string.h"

#define max_lift_speed 15000
#define unit_speed (max_lift_speed/660.0)
extern motor_measure_t motor_backdata[8];

fp32 lift_pid_init[3] = {3.0, 0.1, 0};
LIFT_Speed lift_data={0};
PidTypeDef lift_pid_toolbag;

extern DBUS remoter_data;


void MAX_limit_t(float a, float MAX_t)
{
	if(a > MAX_t) a = MAX_t;
	if(a < -MAX_t) a = -MAX_t;
}

#define bol_1 rc_data_t->rc.ch1<600
#define bol_2 rc_data_t->rc.ch1>-600
//void lift_RC(DBUS* rc_data_t,LIFT_Speed* lift_data)
//{
//	HAL_Delay(5);//&&rc_data_t->rc.ch1<600&&rc_data_t->rc.ch1>-600
//	if(rc_data_t->rc.s1==2)
//	{
//	if(rc_data_t->rc.s2 ==1)//&&!bol_1&&!bol_2
//	{
//		lift_data->lift = 500* unit_speed ;
//	}
//	else if(rc_data_t->rc.s2==2)//&&!bol_1&&!bol_2
//	{
//		lift_data->lift=500* unit_speed * -1;
//	}
//	else if(rc_data_t->rc.s2==3)//&&!bol_1&&!bol_2
//	{
//		lift_data->lift=0;
//	}
////	else if(!bol_2)
////	{
////		lift_data->lift=0;
////	}
////	else if(rc_data_t->rc.ch1>600){
////		lift_data->lift=500* unit_speed * 1;
////	}
////	else if(rc_data_t->rc.ch1<-600)
////	{
////		lift_data->lift=500* unit_speed * -1;
////	}
//	//改建保护
//	else if(rc_data_t->rc.s1==1||rc_data_t->rc.s1==3){
//			lift_data->lift=0;
//		}
//	else {
//		lift_data->lift=0;
//	}
//	}
//	else if(rc_data_t->rc.s1==1||rc_data_t->rc.s1==3){//改建保护
//		lift_data->lift=0;
//	}
//	else {
//		lift_data->lift=0;
//	}
//}


void lift_RC(DBUS* rc_data_t,LIFT_Speed* lift_data)
{
	if(rc_data_t->rc.s1==1)
	{
		if(rc_data_t->rc.sw > 700||(rc_data_t->rc.sw<40&&rc_data_t->rc.sw>-40))
	{
		lift_data->lift1 = 0;
	}
	else
	{
		lift_data->lift1 = rc_data_t->rc.sw * unit_speed * -1;
	}
	}
	if(rc_data_t->rc.s1==3)
	{
	if(rc_data_t->rc.sw > 700||(rc_data_t->rc.sw<40&&rc_data_t->rc.sw>-40))
	{
		lift_data->lift2 = 0;
	}
	else
	{
		lift_data->lift2 = rc_data_t->rc.sw * unit_speed * -1;
	}
	}
}
void lift_calc(LIFT_Speed* lift_speed,const int each_max_spd,float speed[])
{
	float buf_t[3];
	float max=0,rate;

	MAX_limit_t(lift_speed->lift1,MAX_LIFT_SPEED);
	MAX_limit_t(lift_speed->lift2,MAX_LIFT_SPEED);
	buf_t[0]=(float)( lift_speed->lift1 );
	buf_t[1]=(float)( lift_speed->lift2 );
	buf_t[2]=(float)( lift_speed->lift1 );

	for(int i=0;i<3;i++)
	{
		if(ABS(buf_t[i])>max)
			max=ABS(buf_t[i]);
	}
	if(max>each_max_spd)
	{
		rate=each_max_spd/max;
		for(int j=0;j<3;j++)
			buf_t[j]*=rate;
	}
	memcpy(speed, buf_t, sizeof(float)*3);
}

//signed int out_t[3];
//float speed_t[3];
//void lift_ctrl(void)
//{
//	PID_init(&lift_pid_toolbag,PID_POSITION,lift_pid_init,16000,16000);
//	lift_RC(&remoter_data,&lift_data);
//	lift_calc(&lift_data,16000,speed_t);
//	for(int i = 0;i < 3; i++)
//	{
//		PID_Calc(&lift_pid_toolbag,motor_backdata[i+4].speed_rpm,speed_t[i]);
//		out_t[i] = lift_pid_toolbag.out;
//	}
//	CAN_cmd_lift(out_t[0],out_t[1],out_t[2]);
//}
//void lift_RC(DBUS* rc_data_t,LIFT_Speed* lift_data)
//{
//	if(rc_data_t->rc.sw > 700)
//	{
//		lift_data->lift = 0;
//	}
//	else
//	{
//		lift_data->lift = rc_data_t->rc.sw * unit_speed * -1;
//	}
//}
//
//void lift_calc(LIFT_Speed* lift_speed,const int each_max_spd,float speed[])
//{
//	float buf_t[3];
//	float max=0,rate;
//
//	MAX_limit_t(lift_speed->lift,MAX_LIFT_SPEED);
//
//	buf_t[0]=(float)( lift_speed->lift );
//	buf_t[1]=(float)( lift_speed->lift );
//	buf_t[2]=(float)( lift_speed->lift );
//
//	for(int i=0;i<3;i++)
//	{
//		if(ABS(buf_t[i])>max)
//			max=ABS(buf_t[i]);
//	}
//	if(max>each_max_spd)
//	{
//		rate=each_max_spd/max;
//		for(int j=0;j<3;j++)
//			buf_t[j]*=rate;
//	}
//	memcpy(speed, buf_t, sizeof(float)*3);
//}

signed int out_t[3];
float speed_t[3];
void lift_ctrl(void)
{
	PID_init(&lift_pid_toolbag,PID_POSITION,lift_pid_init,16000,16000);
	lift_RC(&remoter_data,&lift_data);
	lift_calc(&lift_data,16000,speed_t);
	for(int i = 0;i < 3; i++)
	{
		PID_Calc(&lift_pid_toolbag,motor_backdata[i+4].speed_rpm,speed_t[i]);
		out_t[i] = lift_pid_toolbag.out;
	}

	CAN_cmd_lift(out_t[0],out_t[1],out_t[2]);

}
