/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
#define POWER1_ON	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_2,GPIO_PIN_SET)
#define POWER1_OFF	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_2,GPIO_PIN_RESET)
#define POWER2_ON	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_3,GPIO_PIN_SET)
#define POWER2_OFF	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_3,GPIO_PIN_RESET)
#define POWER3_ON	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_4,GPIO_PIN_SET)
#define POWER3_OFF	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_4,GPIO_PIN_RESET)
#define POWER4_ON	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_5,GPIO_PIN_SET)
#define POWER4_OFF	   HAL_GPIO_WritePin(GPIOH,GPIO_PIN_5,GPIO_PIN_RESET)


typedef struct
{
    struct
    {
        signed short ch0;
        signed short ch1;
        signed short ch2;
        signed short ch3;
        unsigned char s1;
        unsigned char s2;

        signed short sw;
    }rc;
}DBUS;

typedef struct
{

    int16_t speed_rpm;
    int16_t real_current;
    uint8_t temperate;

    uint16_t last_angle;
    uint16_t angle_value;
    int16_t real_angle;
	int32_t	total_angle;
	int32_t	round_cnt;
	int16_t angle;

	int16_t set;
}motor_measure_t;


typedef enum
{
  CAN_CHASSIS_ALL_ID = 0x200,
  CAN_AUXILIARY_ALL_ID = 0x1FF,
  motor1 = 0x201,
  motor2 = 0x202,
  motor3 = 0x203,
  motor4 = 0x204,
  motor5 = 0x205,
  motor6 = 0x206,
  motor7 = 0x207,
  motor8 = 0x208,
}can_msg_id;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
