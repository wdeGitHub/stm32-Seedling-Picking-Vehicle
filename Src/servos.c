#include "main.h"
#include "tim.h"
#include "servos.h"
/*
	1     4

	2     3
*/
#define angle_1_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
#define angle_2_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0);
#define angle_3_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
#define angle_4_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
#define angle_5_OFF  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 0);
#define angle_6_OFF  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 0);
#define RUN_TIME 10		//秒数
extern DBUS remoter_data;
void test()
{
	PC0_ON;
	HAL_Delay(1000);
	PC0_OFF;
	HAL_Delay(1000);
}
void servos_ctrl(void)
{
	  if(remoter_data.rc.s1==1&&remoter_data.rc.s2==1)
	  {
		 POWER1_ON;
	  }else  if(remoter_data.rc.s1==1&&remoter_data.rc.s2==2)
	  {
		 POWER1_OFF;
	  }else if(remoter_data.rc.s1==1&&remoter_data.rc.s2==3)
	  {

	  }
	  ///////////////////////////////////////////////
	  if(remoter_data.rc.s1==3&&remoter_data.rc.s2==1)
	  {
	 	POWER3_ON;
	  }else if(remoter_data.rc.s1==3&&remoter_data.rc.s2==2)
	  {
		  POWER3_OFF;
	  }else if(remoter_data.rc.s1==3&&remoter_data.rc.s2==3)
	  {

	  }
	  ///////////////////////////////////////////////////
	  if(remoter_data.rc.s1==2&&remoter_data.rc.s2==1)
	  {
	  	 	POWER4_ON;
	  }else if(remoter_data.rc.s1==2&&remoter_data.rc.s2==2)
	  {
	  		  POWER4_OFF;
	  }else if(remoter_data.rc.s1==2&&remoter_data.rc.s2==3)
	  {

	  }
}
//void servos_ctrl(void)
//{
//	if(remoter_data.rc.s2 == 1)
//	{
//		if(remoter_data.rc.s1 == 2)
//		{
//			PC0_ON;
//			PC1_ON;
//			PC2_ON;
//			PC3_ON;
//			angle_1_first;
//			angle_2_first;
//			angle_3_first;
//			angle_4_first;
//		}
//		else if(remoter_data.rc.s1 == 1)
//		{
//			PC0_OFF;
//			PC1_OFF;
//			PC2_OFF;
//			PC3_OFF;
//			angle_1_second;
//			angle_2_second;
//			angle_3_second;
//			angle_4_second;
//		}
//		else if(remoter_data.rc.s1 == 3)
//		{
//			angle_1_OFF;
//			angle_2_OFF;
//			angle_3_OFF;
//			angle_4_OFF;
//		}
//	}
//	else if(remoter_data.rc.s2 == 2)
//	{
//		if(remoter_data.rc.s1 == 2)
//			{
//				PC4_ON;
//				PC5_ON;
//				angle_5_first;
//				angle_6_first;
//			}
//			else if(remoter_data.rc.s1 == 1)
//			{
//				PC4_OFF;
//				PC5_OFF;
//				angle_5_second;
//				angle_6_second;
//			}
//			else if(remoter_data.rc.s1 == 3)
//			{
//				angle_5_OFF;
//				angle_6_OFF;
//			}
//	}
//	else if(remoter_data.rc.s2 == 3){
//		//run mode
//
//	}
//}

void front_servos_ctrl(void)
{
	if(remoter_data.rc.s2 == 1)
	{
		PC4_ON;
		PC5_ON;
		angle_5_first;
		angle_6_first;
	}
	else if(remoter_data.rc.s2 == 2)
	{
		PC4_OFF;
		PC5_OFF;
		angle_5_second;
		angle_6_second;
	}
	else if(remoter_data.rc.s2 == 3)
	{
		angle_5_OFF;
		angle_6_OFF;
	}
}
