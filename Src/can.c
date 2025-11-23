/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
#include "can.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

CAN_HandleTypeDef hcan1;

/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 7;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_3TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOD_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(CAN1_TX_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_TX_IRQn);
    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOD, GPIO_PIN_0|GPIO_PIN_1);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN1_TX_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
uint8_t rx_data[8];
motor_measure_t motor_backdata[8];

#define get_motor_measure(ptr,data)\
{\
	(ptr)->last_angle=(ptr)->angle_value;\
    (ptr)->angle_value=(uint16_t)((data)[0]<<8|(data)[1]);\
    (ptr)->speed_rpm=(uint16_t)((data)[2]<<8|(data)[3]);\
    (ptr)->real_current=(uint16_t)((data)[4]<<8|(data)[5]);\
    (ptr)->temperate=(data)[6];\
    if((ptr)->angle_value - (ptr)->last_angle > 4096)\
	(ptr)->round_cnt --;\
    else if((ptr)->angle_value - (ptr)->last_angle < -4096)\
	(ptr)->round_cnt ++;\
    (ptr)->total_angle = (ptr)->round_cnt * 8192.0f + (ptr)->angle_value;\
    (ptr)->real_angle=(ptr)->angle_value/8192.0f*360.0f;\
    (ptr)->angle=(ptr)->total_angle*360.f/8192.0f*187.0f/3591.0f;\
}

void can_filter_init(void)
{

    CAN_FilterTypeDef can_filter_st;

    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
    can_filter_st.FilterIdHigh = 0x0000;
    can_filter_st.FilterIdLow = 0x0000;
    can_filter_st.FilterMaskIdHigh = 0x0000;
    can_filter_st.FilterMaskIdLow = 0x0000;
    can_filter_st.FilterBank = 0;
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
    HAL_CAN_ConfigFilter(&hcan1, &can_filter_st);
}

void can1_start(void)
{
    can_filter_init();
    HAL_CAN_Start(&hcan1);//启动CAN1
    HAL_CAN_ActivateNotification(&hcan1,CAN_IT_RX_FIFO0_MSG_PENDING);//使能中断
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{

    CAN_RxHeaderTypeDef rx_header;
    HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rx_header, rx_data);
    switch(rx_header.StdId)
    {
        case motor1:
        case motor2:
        case motor3:
        case motor4:
		case motor5:
		case motor6:
		case motor7:
        {
            static uint8_t i = 0;
            i = rx_header.StdId - motor1;
            get_motor_measure(&motor_backdata[i],rx_data);
            break;
        }

        default:
        {
            break;
        }
    }
}

uint8_t chassis_can_send_data[8];
CAN_TxHeaderTypeDef chassis_tx_message;
void CAN_cmd_chassis(int16_t M1, int16_t M2, int16_t M3, int16_t M4)
{
    uint32_t send_mail_box_chassis;
    chassis_tx_message.StdId=0x200;
    chassis_tx_message.IDE=CAN_ID_STD;
    chassis_tx_message.RTR=CAN_RTR_DATA;
    chassis_tx_message.DLC=0x08;
    chassis_can_send_data[0]=M1>>8;
    chassis_can_send_data[1]=M1;
    chassis_can_send_data[2]=M2>>8;
    chassis_can_send_data[3]=M2;
    chassis_can_send_data[4]=M3>>8;
    chassis_can_send_data[5]=M3;
    chassis_can_send_data[6]=M4>>8;
    chassis_can_send_data[7]=M4;

    HAL_CAN_AddTxMessage(&hcan1,&chassis_tx_message,chassis_can_send_data,&send_mail_box_chassis);
}


uint8_t lift_can_send_data[6];
CAN_TxHeaderTypeDef lift_tx_message_handler;
void CAN_cmd_lift(int16_t M5, int16_t M6, int16_t M7)
{
    uint32_t send_mail_box_lift;
    lift_tx_message_handler.StdId=0x1ff;
    lift_tx_message_handler.IDE=CAN_ID_STD;
    lift_tx_message_handler.RTR=CAN_RTR_DATA;
    lift_tx_message_handler.DLC=0x08;
    lift_can_send_data[0]=M5>>8;
    lift_can_send_data[1]=M5;
    lift_can_send_data[2]=M6>>8;
    lift_can_send_data[3]=M6;
    lift_can_send_data[4]=M7>>8;
    lift_can_send_data[5]=M7;

    HAL_CAN_AddTxMessage(&hcan1,&lift_tx_message_handler,lift_can_send_data,&send_mail_box_lift);
}





/*
uint8_t forearm_can_send_data[4];
CAN_TxHeaderTypeDef forearm_tx_message_handler;
void CAN_cmd_forearm(int16_t M5, int16_t M6)
{
    uint32_t send_mail_box_forearm;
    forearm_tx_message_handler.StdId=0x1ff;
    forearm_tx_message_handler.IDE=CAN_ID_STD;
    forearm_tx_message_handler.RTR=CAN_RTR_DATA;
    forearm_tx_message_handler.DLC=0x08;
    forearm_can_send_data[0]=M5>>8;
    forearm_can_send_data[1]=M5;
    forearm_can_send_data[2]=M6>>8;
    forearm_can_send_data[3]=M6;
    HAL_CAN_AddTxMessage(&hcan1,&forearm_tx_message_handler,forearm_can_send_data,&send_mail_box_forearm);
    HAL_Delay(5);
}

*/

/* USER CODE END 1 */
