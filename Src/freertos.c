/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lift.h"
#include "servos.h"
#include "forearm.h"
#include "stdio.h"
#include <pid.h>
#include <chassis.h>
#include <tim.h>
extern fp32 p,i,d;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern motor_measure_t motor_backdata[8];
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern DBUS remoter_data;
/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for lift */
osThreadId_t liftHandle;
const osThreadAttr_t lift_attributes = {
  .name = "lift",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Cylinder */
osThreadId_t CylinderHandle;
const osThreadAttr_t Cylinder_attributes = {
  .name = "Cylinder",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Servos */
osThreadId_t ServosHandle;
const osThreadAttr_t Servos_attributes = {
  .name = "Servos",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for forearm */
osThreadId_t forearmHandle;
const osThreadAttr_t forearm_attributes = {
  .name = "forearm",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void lift_freertos(void *argument);
void Cylinder_freertos(void *argument);
void Servos_freertos(void *argument);
void forearm_freertos(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of lift */
  liftHandle = osThreadNew(lift_freertos, NULL, &lift_attributes);

  /* creation of Cylinder */
  CylinderHandle = osThreadNew(Cylinder_freertos, NULL, &Cylinder_attributes);

  /* creation of Servos */
  ServosHandle = osThreadNew(Servos_freertos, NULL, &Servos_attributes);

  /* creation of forearm */
  forearmHandle = osThreadNew(forearm_freertos, NULL, &forearm_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
//	  if(remoter_data.rc.s1 == 1)//heqi
//	  {
//		  PC0_ON;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 5);
//		  PC1_ON;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5);
//		  PC2_ON;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 5);
//		  PC3_ON;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 5);
//		  PC4_ON;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 5);
//		  PC5_ON;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 5);
//
//	  }
//	  else if(remoter_data.rc.s1 == 2)//zhangkai
//	  {
//		  PC0_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 5);
//		  PC1_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5);
//		  PC2_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 5);
//		  PC3_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 5);
//		  PC4_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 5);
//		  PC5_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 5);
//	  }
//	  else
//	  {
//		  PC0_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
//		  PC1_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0);
//		  PC2_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
//		  PC3_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
//		  PC4_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 0);
//		  PC5_OFF;
//		  __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 0);
//	  }
//	  	 HAL_Delay(1);
//	  if(remoter_data.rc.s1 == 1)
//	  	{
//	  		if(remoter_data.rc.s2 == 2)
//	  		{
//	  			PC0_ON;
//	  			PC2_ON;
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 5);
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 5);
//	  			PC4_ON;
//	  			PC5_ON;
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 5);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 5);
//	  		}
//	  		else if(remoter_data.rc.s2 == 1)
//	  		{
//	  			PC0_OFF;
//	  			PC2_OFF;
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 5);
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 5);
//  				PC4_OFF;
//  				PC5_OFF;
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 5);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 5);
//
//	  		}
//	  		else if(remoter_data.rc.s2 == 3)
//	  		{
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 0);
//	  		}
//	  		else if(remoter_data.rc.s1 == 2||remoter_data.rc.s1 == 3)
//	  		{
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_1, 0);
//	  			__HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_2, 0);
//	  		}
//	  	}
//	  	else if(remoter_data.rc.s1 == 3)
//	  	{
//	  		if(remoter_data.rc.s2 == 2)
//	  			{
//	  			PC1_ON;
//	  			PC3_ON;
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5);
//	  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 5);
//	  			}
//	  			else if(remoter_data.rc.s2 == 1)
//	  			{
//		  			PC1_OFF;
//		  			PC3_OFF;
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 5);
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 5);
//	  			}
//	  			else if(remoter_data.rc.s2 == 3)
//	  			{
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0);
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
//	  			}
//		  		else if(remoter_data.rc.s1 == 2||remoter_data.rc.s1 == 3)
//		  		{
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0);
//		  			__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
//		  		}
//	  	}
	  if(remoter_data.rc.s1==1)
	  {
		  if(remoter_data.rc.s2==1)
	  	  {
	  		 POWER1_ON;
	  		 POWER4_ON;

	  	  }else  if(remoter_data.rc.s2==2)
	  	  {
	  		 POWER1_OFF;
	  		 POWER4_OFF;
	  	  }else if(remoter_data.rc.s2==3)
	  	  {
	  		  POWER1_ON;
	  		 POWER4_OFF;
	  	  }
	  }
	  	  ///////////////////////////////////////////////
	  if(remoter_data.rc.s1==3)
	 	  {
	 		  if(remoter_data.rc.s2==1)
	 	  	  {
	 	  		 POWER3_ON;
	 	  	  }else  if(remoter_data.rc.s2==2)
	 	  	  {

	 	  	  }else if(remoter_data.rc.s2==3)
	 	  	  {
	 	  		  POWER3_OFF;
	 	  	  }
	 	  }
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_lift_freertos */
/**
* @brief Function implementing the lift thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_lift_freertos */
void lift_freertos(void *argument)
{
  /* USER CODE BEGIN lift_freertos */
  /* Infinite loop */
  for(;;)
  {
	lift_ctrl();
    osDelay(1);
  }
  /* USER CODE END lift_freertos */
}

/* USER CODE BEGIN Header_Cylinder_freertos */
/**
* @brief Function implementing the Cylinder thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Cylinder_freertos */
void Cylinder_freertos(void *argument)
{
  /* USER CODE BEGIN Cylinder_freertos */
  /* Infinite loop */
  for(;;)
  {
	  ///////////////////////////////////////////////////
	  	  if(remoter_data.rc.s1==2)
	  	 	  {
	  	 		  if(remoter_data.rc.s2==1)
	  	 	  	  {
	  	 	  		 if(remoter_data.rc.sw>300)
	  	 	  		 {
	  	 	  			 p+=0.1;
	  	 	  		 }else if(remoter_data.rc.sw<-300){
	  	 	  			 p-=0.1;
	  	 	  		 }else {

	  	 	  		 }
	  	 	  	  }else  if(remoter_data.rc.s2==2)
	  	 	  	  {
	  	 	  		if(remoter_data.rc.sw>300)
	  	 	  			 	  		 {
	  	 	  			 	  			 i+=0.01;
	  	 	  			 	  		 }else if(remoter_data.rc.sw<-300){
	  	 	  			 	  			 i-=0.01;
	  	 	  			 	  		 }else {

	  	 	  			 	  		 }
	  	 	  	  }else if(remoter_data.rc.s2==3)
	  	 	  	  {
	  	 	  		if(remoter_data.rc.sw>300)
	  	 	  			 	  		 {
	  	 	  			 	  			 d+=0.01;
	  	 	  			 	  		 }else if(remoter_data.rc.sw<-300){
	  	 	  			 	  			 d-=0.01;
	  	 	  			 	  		 }else {

	  	 	  			 	  		 }
	  	 	  	  }
	  	 	  }
	  	osDelay(1000);
  }
  /* USER CODE END Cylinder_freertos */
}

/* USER CODE BEGIN Header_Servos_freertos */
/**
* @brief Function implementing the Servos thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Servos_freertos */
void Servos_freertos(void *argument)
{
  /* USER CODE BEGIN Servos_freertos */
  /* Infinite loop */
  for(;;)
  {
	  //2000000000000000POWER1_ON,POWER2_ON,POWER3_ON,POWER4_ON;
//	  if(remoter_data.rc.s1 == 1)
//	  {
//	 	servos_ctrl();
//	 	front_servos_ctrl();
//	  }
	  //servos_ctrl();
	  osDelay(1);
  }
  /* USER CODE END Servos_freertos */
}

/* USER CODE BEGIN Header_forearm_freertos */
/**
* @brief Function implementing the forearm thread.
* @param argument: Not used
* @retval None
*/



/* USER CODE END Header_forearm_freertos */
void forearm_freertos(void *argument)
{
  /* USER CODE BEGIN forearm_freertos */
  /* Infinite loop */
  for(;;)
  {	chassis_ctrl();
	HAL_Delay(1);
    osDelay(1);
  }
  /* USER CODE END forearm_freertos */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/* USER CODE END Application */

