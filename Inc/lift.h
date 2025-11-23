#ifndef _lift_H
#define _lift_H

#include "stm32f4xx_hal.h"
#include "math.h"
#include "pid.h"
#include "main.h"

#define ABS(x)   ((x>0)? (x):(-x))

#define MAX_LIFT_SPEED 16000

typedef struct
{
    float lift1;
    float lift2;
} LIFT_Speed;

void lift_calc(LIFT_Speed* lift_speed,const int each_max_spd,float speed[]);
void lift_RC(DBUS* rc_data,LIFT_Speed* lift_data);
void lift_ctrl(void);

#endif
