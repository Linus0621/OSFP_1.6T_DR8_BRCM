/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "Common.h""
#include "MAP_SRAM.h"
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
//[Linus] 根據實際腳位重定義
#define INTL_ASRT  HAL_GPIO_WritePin(M_INT_GPIO_Port, M_INT_Pin, GPIO_PIN_RESET)
#define INTL_DASRT HAL_GPIO_WritePin(M_INT_GPIO_Port, M_INT_Pin, GPIO_PIN_SET)
/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */
#define SET_IO_LEVEL_0(maskBit)		(DEBUG_MEMORY.PinControl[0] & maskBit? true : false)
#define SET_IO_LEVEL_1(maskBit)		(DEBUG_MEMORY.PinControl[1] & maskBit? true : false)
#define SET_IO_LEVEL_2(maskBit)		(DEBUG_MEMORY.PinControl[2] & maskBit? true : false)

#define REFDIV2_CHECK		BIT0
#define P3V3_DC_EN_CHECK	BIT1
#define P3V63_LDD_EN_CHECK	BIT2
#define ISL91212_EN_CHECK	BIT3
#define Crystal_EN_CHECK	BIT4
#define LDD_TXDIS1_CHECK	BIT5
#define LDD_TXDIS2_CHECK	BIT6
#define DSP_MODSEL_CHECK	BIT7

#define DSP_LPMode_CHECK	BIT0
#define DSP_RESET_CHECK		BIT1
#define DSP_Enable_CHECK	BIT2
#define TIA_LOS1_CHECK		BIT3
#define TIA_LOS2_CHECK		BIT4
#define	FLASH_HOLD_CHECK	BIT5
#define P1V8_LDD_EN_CHECK	BIT6
#define TIA_LPMODE_CHECK	BIT7

#define INT_CHECK			BIT0
#define LPWn_CHECK			BIT1
#define P0V9_CHECK			BIT2
#define P0V75_CHECK			BIT3
#define P1V8_CHECK			BIT4


#define CHECK_PIN_CONTROL_0(maskBit)	(DEBUG_MEMORY.PinControl[0] & maskBit? true : false)
#define CHECK_PIN_CONTROL_1(maskBit)	(DEBUG_MEMORY.PinControl[1] & maskBit? true : false)
#define CHECK_PIN_CONTROL_2(maskBit)	(DEBUG_MEMORY.PinControl[2] & maskBit? true : false)


void power_sequence(void);
void power_sequence_lowpower_mode(void);
void power_sequence_for_CDB_RUN(void);
void PowerPinRefresh(void);
uint8_t DSP_WORKING(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

