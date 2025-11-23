#ifndef _SERVOS_H
#define _SERVOS_H
#define PC0_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,GPIO_PIN_SET)
#define PC0_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,GPIO_PIN_RESET)
#define PC1_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_1,GPIO_PIN_SET)
#define PC1_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_1,GPIO_PIN_RESET)
#define PC2_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_2,GPIO_PIN_SET)
#define PC2_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_2,GPIO_PIN_RESET)
#define PC3_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,GPIO_PIN_SET)
#define PC3_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,GPIO_PIN_RESET)
#define PC4_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,GPIO_PIN_SET)
#define PC4_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,GPIO_PIN_RESET)
#define PC5_ON	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_SET)
#define PC5_OFF	   HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_RESET)
#define angle_1_first  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 15000);//按钮位置
#define angle_2_first  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 15000);
#define angle_3_first  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 15000);
#define angle_4_first  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 15000);
#define angle_5_first  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 15000);
#define angle_6_first  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 15000);

#define angle_1_second  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 15000);
#define angle_2_second  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 15000);
#define angle_3_second  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 15000);
#define angle_4_second  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 15000);
#define angle_5_second  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 15000);
#define angle_6_second  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 15000);

#define angle_1_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
#define angle_2_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0);
#define angle_3_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
#define angle_4_OFF  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
#define angle_5_OFF  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 0);
#define angle_6_OFF  __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 0);
void servos_ctrl(void);
void front_servos_ctrl(void);
void test();
#endif
