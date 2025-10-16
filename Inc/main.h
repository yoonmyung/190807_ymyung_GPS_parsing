/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2019 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include "stm32l4xx_hal.h"
#include "HD44780_F3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RECBUFFERSIZE (100)

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

//Yunseok
typedef enum {
	LEFT = 0,
	CENTER,
	RIGHT
} lcd_align;


typedef struct
{
	uint16_t hh;
	uint16_t mm;
	float ss;
}UTC;

typedef struct
{
	uint16_t deg;
	uint16_t min;
	unsigned char deci[5];
	unsigned char direction;
}CORD;

typedef struct
{
	float altitude;
	unsigned char unit;
}ATTITUDE;

typedef struct
{
	UTC time;
	CORD lati;
	CORD longi;
	ATTITUDE atti;
}GPS_INFO;

typedef struct
{
	uint8_t curPage;
	uint8_t changePageFlag;
	uint8_t nextPktFlag;
	uint8_t curPkt;
	uint8_t numPkt;
}DISP;

typedef struct
{
	unsigned long  Cnt_1mSec;
	unsigned short Flag_1mSec;
	unsigned short Flag_10mSec;
	unsigned short Flag_100mSec;
	unsigned short Flag_500mSec;
 	unsigned short Flag_1Sec;
 	unsigned short Flag_2Sec;
} TIME_FLAG;

typedef struct
{
	uint8_t recChar;
	char recBuffer[RECBUFFERSIZE];	//static so that the previous
											//values of recBuffer aren't reset each
											//time we get here

	/* recBufferIndex is used to keep track of where we are in recBuffer.  */
	int8_t recBufferIndex;		//and again static so we don't reset our
									//value each time we get here

	int8_t sentenceReceived;	//flag that indicates a complete sentence has
									//been received. static for the same reasons
									//above
}GETTING_UART_PARAMS;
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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MCO_Pin GPIO_PIN_0
#define MCO_GPIO_Port GPIOA
#define VCP_TX_Pin GPIO_PIN_2
#define VCP_TX_GPIO_Port GPIOA
#define BTN_EXTI1_Pin GPIO_PIN_1
#define BTN_EXTI3_Pin GPIO_PIN_3
#define BTN_EXTI3_GPIO_Port GPIOA
#define BTN_EXTI3_EXTI_IRQn EXTI3_IRQn
#define SPEAKER_TIM1_C2_Pin GPIO_PIN_9
#define SPEAKER_TIM1_C2_GPIO_Port GPIOA
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define VCP_RX_Pin GPIO_PIN_15
#define VCP_RX_GPIO_Port GPIOA
/* USER CODE BEGIN Private defines */


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
