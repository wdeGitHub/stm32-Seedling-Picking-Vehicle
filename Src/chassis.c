//#include "chassis.h"
//#include "math.h"
//#include "string.h"
//#include "main.h"
//#include "pid.h"
//#include "can.h"
//
//#define max_chassis_speed 6000
//#define unit_speed (max_chassis_speed/660.0)//将遥控器的数值转化为实际的速度值，因为遥控器的最大数值是660
//extern motor_measure_t motor_backdata[8];//存储电机反馈数据,全局变量
//fp32 p=2.1;
//fp32 i=0.07;
//fp32 d=0.05;
//fp32 chassis_pid_toolbag_init[3]={0,0,0};//1.9 0.07 0.05 2.3, 0.1, 0.05
//Chassis_set_speed chassis_set_data={0};//底盘速度设置
//PidTypeDef chassis_pid_toolbag;//PID参数
//extern DBUS remoter_data;//遥控器发送的数据，全局变量
//
//signed int f_out[2];
//	float f_speed[2];
////未被使用
//
//
///*�޷�����-------------------------------------------------------------*/
//
//void MAX_limit(float a, float MAX)
//{
//	if(a > MAX) a = MAX;
//	if(a < -MAX) a = -MAX;
//}//用于限制变量的最大值和最小值，防止超出范围
//
//
//void Mecanum_calc(Chassis_set_speed* chassis_set_speed,const int each_max_spd,float speed[])
//{
//	float buf[4];
//	float max=0,rate;
//
//	MAX_limit(chassis_set_speed->vx,MAX_CHASSIS_VX_SPEED);
//	MAX_limit(chassis_set_speed->vy,MAX_CHASSIS_VY_SPEED);
//	MAX_limit(chassis_set_speed->vw,MAX_CHASSIS_VW_SPEED);
//
//	buf[0]=(float)( chassis_set_speed->vy + chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
//	buf[1]=(float)( chassis_set_speed->vy - chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
//	buf[2]=(float)( -chassis_set_speed->vy - chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
//	buf[3]=(float)( -chassis_set_speed->vy + chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
//
//	for(int i=0;i<3;i++)
//	{
//		if(ABS(buf[i])>max)
//			max=ABS(buf[i]);
//	}
//	if(max>each_max_spd)
//	{
//		rate=each_max_spd/max;
//		for(int j=0;j<= 3;j++)
//			buf[j]*=rate;
//	}
//	memcpy(speed, buf, sizeof(float)*4);
//
//}
////麦轮的计算
//void Mec_RC(DBUS* rc_data,Chassis_set_speed* chassis_data)
//{
//
//	if(rc_data->rc.ch1 > 700)
//	{
//		chassis_data->vx = 0;
//		chassis_data->vy = 0;
//		chassis_data->vw = 0;
//	}
//	else
//	{
//		chassis_data->vx = rc_data->rc.ch2 * unit_speed;
//		chassis_data->vy = -1*rc_data->rc.ch3 * unit_speed;
//		chassis_data->vw = rc_data->rc.ch0 * unit_speed;
//	}
//}
////Mec_RC函数处理遥控器输入，将通道数据转换为底盘的速度指令。
////当某个通道值超过700时，停止运动，否则根据摇杆输入计算各方向速度
//signed int out[4];
//float speed[4];
////float a=2000;
//void chassis_ctrl()
//{
//	chassis_pid_toolbag_init[0]=p;
//	chassis_pid_toolbag_init[1]=i;
//	chassis_pid_toolbag_init[2]=d;
//	PID_init(&chassis_pid_toolbag,PID_POSITION,chassis_pid_toolbag_init,16000,16000);//pid处理函数
//	Mec_RC(&remoter_data,&chassis_set_data);//对遥控器的输入值进行处理函数
//	Mecanum_calc(&chassis_set_data,8000,speed);//麦轮计算函数
//	for(int i = 0;i < 4; i++)
//	{
//		PID_Calc(&chassis_pid_toolbag,motor_backdata[i].speed_rpm,speed[i]);
//		out[i] = chassis_pid_toolbag.out;
//	}
////对四个电机进行循环处理motor_backdata，对每一个电机进行闭环控制
//	CAN_cmd_chassis(out[0],out[1],out[2],out[3]);//通过can发送指令
//}
#include "chassis.h"
#include "math.h"
#include "string.h"
#include "main.h"
#include "pid.h"
#include "can.h"

#define max_chassis_speed 5000
#define unit_speed (max_chassis_speed/660.0)//灏嗛仴鎺у櫒鐨勬暟鍊艰浆鍖栦负瀹為檯鐨勯€熷害鍊硷紝鍥犱负閬ユ帶鍣ㄧ殑鏈€澶ф暟鍊兼槸660
extern motor_measure_t motor_backdata[8];//瀛樺偍鐢垫満鍙嶉鏁版嵁,鍏ㄥ眬鍙橀噺

fp32 chassis_pid_toolbag_init[3] = {3.0, 0.1, 0};
Chassis_set_speed chassis_set_data={0};//搴曠洏閫熷害璁剧疆
PidTypeDef chassis_pid_toolbag;//PID鍙傛暟
extern DBUS remoter_data;//閬ユ帶鍣ㄥ彂閫佺殑鏁版嵁锛屽叏灞€鍙橀噺

signed int f_out[2];
	float f_speed[2];
//鏈浣跨敤


/*锟睫凤拷锟斤拷锟斤拷-------------------------------------------------------------*/

void MAX_limit(float a, float MAX)
{
	if(a > MAX) a = MAX;
	if(a < -MAX) a = -MAX;
}//鐢ㄤ簬闄愬埗鍙橀噺鐨勬渶澶у€煎拰鏈€灏忓€硷紝闃叉瓒呭嚭鑼冨洿


void Mecanum_calc(Chassis_set_speed* chassis_set_speed,const int each_max_spd,float speed_t[])
{
	float buf[4];
	float max=0,rate;

	MAX_limit(chassis_set_speed->vx,MAX_CHASSIS_VX_SPEED);
	MAX_limit(chassis_set_speed->vy,MAX_CHASSIS_VY_SPEED);
	MAX_limit(chassis_set_speed->vw,MAX_CHASSIS_VW_SPEED);

	buf[0]=(float)( chassis_set_speed->vy + chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
	buf[1]=(float)( chassis_set_speed->vy - chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
	buf[2]=(float)( -chassis_set_speed->vy - chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));
	buf[3]=(float)( -chassis_set_speed->vy + chassis_set_speed->vx + chassis_set_speed->vw*(ER_FFcdistance+ER_FBcdistance));

	for(int i=0;i<3;i++)
	{
		if(ABS(buf[i])>max)
			max=ABS(buf[i]);
	}
	if(max>each_max_spd)
	{
		rate=each_max_spd/max;
		for(int j=0;j<= 3;j++)
			buf[j]*=rate;
	}
	memcpy(speed_t, buf, sizeof(float)*4);

}
//楹﹁疆鐨勮绠?
void Mec_RC(DBUS* rc_data,Chassis_set_speed* chassis_data)
{

	if(rc_data->rc.ch1 > 700)
	{
		chassis_data->vx = 0;
		chassis_data->vy = 0;
		chassis_data->vw = 0;
	}
	else
	{
		chassis_data->vx = rc_data->rc.ch2 * unit_speed;
		chassis_data->vy = rc_data->rc.ch3 * unit_speed;
		chassis_data->vw = rc_data->rc.ch0 * unit_speed;
	}

}
//Mec_RC鍑芥暟澶勭悊閬ユ帶鍣ㄨ緭鍏ワ紝灏嗛€氶亾鏁版嵁杞崲涓哄簳鐩樼殑閫熷害鎸囦护銆?
//褰撴煇涓€氶亾鍊艰秴杩?00鏃讹紝鍋滄杩愬姩锛屽惁鍒欐牴鎹憞鏉嗚緭鍏ヨ绠楀悇鏂瑰悜閫熷害
signed int out_t[4] = {0};
float speed_t[4]={0};
int a[] = {1,2,3,4};\
int b = 0;
//float a=2000;
void chassis_ctrl()
{

	PID_init(&chassis_pid_toolbag,PID_POSITION,chassis_pid_toolbag_init,16000,16000);//pid澶勭悊鍑芥暟
	Mec_RC(&remoter_data,&chassis_set_data);//瀵归仴鎺у櫒鐨勮緭鍏ュ€艰繘琛屽鐞嗗嚱鏁?
	Mecanum_calc(&chassis_set_data,8000,speed_t);//楹﹁疆璁＄畻鍑芥暟
	for(int i = 0;i < 4; i++)
	{
		PID_Calc(&chassis_pid_toolbag,motor_backdata[i].speed_rpm,speed_t[i]);
		out_t[i] = chassis_pid_toolbag.out;
	}
//瀵瑰洓涓數鏈鸿繘琛屽惊鐜鐞唌otor_backdata锛屽姣忎竴涓數鏈鸿繘琛岄棴鐜帶鍒?
	CAN_cmd_chassis(out_t[0],out_t[1],out_t[2],out_t[3]);//閫氳繃can鍙戦€佹寚浠?
}
