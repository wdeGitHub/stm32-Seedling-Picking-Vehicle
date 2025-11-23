#include "pid.h"
#include "main.h"
#include "math.h"
#define LimitMax(input, max)\
{\
    if (input > max)\
  {\
        input = max;\
  }\
  else if (input < -max)\
  {\
        input = -max;\
  }\
}

void PID_init(PidTypeDef *pid,uint8_t mode,const fp32 PID[3],fp32 max_out,fp32 max_iout)
{//  *pid需要被初始化的包的名字；mode模式；PID[3]初始化的数据；max_out 和 max_iout 是最大输出值
    if(pid==NULL||PID==NULL)
    {
        return;
    }
    pid->mode=mode;
    pid->Kp=PID[0];
    pid->Ki=PID[1];
    pid->Kd=PID[2];
    pid->max_out=max_out;
    pid->max_iout=max_iout;
    pid->Dbuf[0]=pid->Dbuf[1]=pid->Dbuf[2]=0.0f;
    pid->error[0]=pid->error[1]=pid->error[2]=pid->Pout=pid->Iout=pid->Dout=pid->out=0.0f;
}

fp32 PID_Calc(PidTypeDef *pid, fp32 ref, fp32 set)
{// *pid已被初始化的包；ref返回值；set期望值
    if (pid == NULL)
    {
        return 0.0f;
    }

    if (pid->mode == PID_POSITION)
    {
        pid->error[2] = pid->error[1];
        pid->error[1] = pid->error[0];
        pid->set = set;
        pid->fdb = ref;
        pid->error[0] = set - ref;

        pid->Pout = pid->Kp * pid->error[0];
        pid->Iout += pid->Ki * pid->error[0];
        pid->Dbuf[2] = pid->Dbuf[1];
        pid->Dbuf[1] = pid->Dbuf[0];
        pid->Dbuf[0] = (pid->error[0] - pid->error[1]);
        pid->Dout = pid->Kd * pid->Dbuf[0];
        LimitMax(pid->Iout, pid->max_iout);
        pid->out = pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    }
    else if (pid->mode == PID_DELTA)
    {
        pid->Pout = pid->Kp * (pid->error[0] - pid->error[1]);
        pid->Iout = pid->Ki * pid->error[0];
        pid->Dbuf[2] = pid->Dbuf[1];
        pid->Dbuf[1] = pid->Dbuf[0];
        pid->Dbuf[0] = (pid->error[0] - 2.0f * pid->error[1] + pid->error[2]);
        pid->Dout = pid->Kd * pid->Dbuf[0];
        pid->out += pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    }
    return pid->out;
}

fp32 err = 0;
fp32 angle_error(fp32 set, fp32 ref)
{

	fp32 n = 0;

	if(ref >= 360 || ref < -360)
	{
		n = fmod(ref, 360.0f);
		ref -= n * 360;
	}

	if (set >= 0 && set < 180)
	{
		if (ref <= 180 + set)
		{
			err = set - ref;
		}
		else if (ref > 180 + set)
		{
			err = 360 - ref + set;
		}
	}

	else if (set >= 180 && set < 360)
	{
		if (ref >= 90 && ref < 360)
		{
			err = set - ref;
		}
		else if (ref >= 0 && ref < 90)
		{
			err = set - ref - 360;
		}
	}
	return err;
}

fp32 now;
fp32 pro;
fp32 detal;
static fp32 pos = 0;
fp32 angle_accu(fp32 last_angle,fp32 now_angle,fp32 flag)
{
	pro = last_angle;
	now = now_angle;
//		if(flag > 0)
//		{
//			detal = angle_error(now, pro) * 187 / 3591;
//			pos += detal;
//		}
//		else if(flag < 0)
//		{
//			detal = angle_error(now, pro) * 187 / 3591;
//			pos += detal;
//		}
//		if(pos > 360)
//			pos -= 360;
//		else if(pos < 0)
//			pos += 360;

	if(flag > 0)
	{
		detal = angle_error(now, pro) * 187 / 3591;
		pos += detal;
	}
	else if(flag < 0)
	{
		detal = angle_error(now, pro) * 187 / 3591;
		pos += detal;
	}
	if(pos > 180)
		pos -= 360;
	else if(pos < -180)
		pos += 360;
	return pos;
}
