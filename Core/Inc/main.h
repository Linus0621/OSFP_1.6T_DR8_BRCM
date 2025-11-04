/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32h5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdlib.h"
#include "string.h"
#include "stdbool.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern uint32_t _sfixed;//Interrupt header address link from Flash.ld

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
#define EN_DCDC3V_Pin GPIO_PIN_7
#define EN_DCDC3V_GPIO_Port GPIOI
#define EN_VDDIO_Pin GPIO_PIN_6
#define EN_VDDIO_GPIO_Port GPIOI
#define TRST_Pin GPIO_PIN_4
#define TRST_GPIO_Port GPIOB
#define OPRXLOS3_Pin GPIO_PIN_5
#define OPRXLOS3_GPIO_Port GPIOD
#define OPRXLOS2_Pin GPIO_PIN_11
#define OPRXLOS2_GPIO_Port GPIOC
#define OPRXLOS1_Pin GPIO_PIN_10
#define OPRXLOS1_GPIO_Port GPIOC
#define M_INT_Pin GPIO_PIN_3
#define M_INT_GPIO_Port GPIOI
#define M_RSTn_Pin GPIO_PIN_15
#define M_RSTn_GPIO_Port GPIOH
#define I2C_SEL_Pin GPIO_PIN_5
#define I2C_SEL_GPIO_Port GPIOI
#define TDI_Pin GPIO_PIN_15
#define TDI_GPIO_Port GPIOA
#define OPRXLOS0_Pin GPIO_PIN_0
#define OPRXLOS0_GPIO_Port GPIOI
#define M_LPWn_Pin GPIO_PIN_12
#define M_LPWn_GPIO_Port GPIOA
#define I2C_CE_Pin GPIO_PIN_5
#define I2C_CE_GPIO_Port GPIOE
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define MAX_CE_Pin GPIO_PIN_1
#define MAX_CE_GPIO_Port GPIOI
#define MAX_EN_Pin GPIO_PIN_13
#define MAX_EN_GPIO_Port GPIOH
#define MAX_CE2_Pin GPIO_PIN_11
#define MAX_CE2_GPIO_Port GPIOA
#define SDAH_Pin GPIO_PIN_7
#define SDAH_GPIO_Port GPIOB
#define LPM_R1_Pin GPIO_PIN_14
#define LPM_R1_GPIO_Port GPIOH
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define EN_5V5_Pin GPIO_PIN_0
#define EN_5V5_GPIO_Port GPIOF
#define EN_P72A_Pin GPIO_PIN_13
#define EN_P72A_GPIO_Port GPIOC
#define I2C3_SCL_Pin GPIO_PIN_8
#define I2C3_SCL_GPIO_Port GPIOA
#define Reset1_Pin GPIO_PIN_7
#define Reset1_GPIO_Port GPIOF
#define SCLH_Pin GPIO_PIN_8
#define SCLH_GPIO_Port GPIOB
#define TDO_Pin GPIO_PIN_3
#define TDO_GPIO_Port GPIOB
#define MODSELB1_Pin GPIO_PIN_7
#define MODSELB1_GPIO_Port GPIOC
#define I2C3_SDA_Pin GPIO_PIN_9
#define I2C3_SDA_GPIO_Port GPIOC
#define EN_DCDC3V2_Pin GPIO_PIN_9
#define EN_DCDC3V2_GPIO_Port GPIOA
#define EN_3V_2_Pin GPIO_PIN_9
#define EN_3V_2_GPIO_Port GPIOF
#define EN_3V_6_Pin GPIO_PIN_5
#define EN_3V_6_GPIO_Port GPIOF
#define EN_1V5_Pin GPIO_PIN_6
#define EN_1V5_GPIO_Port GPIOF
#define OPRXLOS4_Pin GPIO_PIN_15
#define OPRXLOS4_GPIO_Port GPIOD
#define EN_3V_5_Pin GPIO_PIN_6
#define EN_3V_5_GPIO_Port GPIOG
#define MAX_EN2_Pin GPIO_PIN_8
#define MAX_EN2_GPIO_Port GPIOG
#define PD7O_Pin GPIO_PIN_1
#define PD7O_GPIO_Port GPIOA
#define PD6O_Pin GPIO_PIN_1
#define PD6O_GPIO_Port GPIOB
#define PD6I_Pin GPIO_PIN_13
#define PD6I_GPIO_Port GPIOF
#define OPRXLOS5_Pin GPIO_PIN_12
#define OPRXLOS5_GPIO_Port GPIOD
#define RSTL_DSP1_Pin GPIO_PIN_14
#define RSTL_DSP1_GPIO_Port GPIOD
#define EN_MPS_Pin GPIO_PIN_2
#define EN_MPS_GPIO_Port GPIOG
#define PD2O_Pin GPIO_PIN_0
#define PD2O_GPIO_Port GPIOC
#define MDC1_Pin GPIO_PIN_1
#define MDC1_GPIO_Port GPIOC
#define PD1O_Pin GPIO_PIN_5
#define PD1O_GPIO_Port GPIOA
#define PD7I_Pin GPIO_PIN_11
#define PD7I_GPIO_Port GPIOF
#define OPRXLOS6_Pin GPIO_PIN_14
#define OPRXLOS6_GPIO_Port GPIOB
#define OPRXLOS7_Pin GPIO_PIN_8
#define OPRXLOS7_GPIO_Port GPIOD
#define RSSI1_Pin GPIO_PIN_2
#define RSSI1_GPIO_Port GPIOC
#define RSSI0_Pin GPIO_PIN_3
#define RSSI0_GPIO_Port GPIOC
#define PD2I_Pin GPIO_PIN_0
#define PD2I_GPIO_Port GPIOA
#define PD3I_Pin GPIO_PIN_3
#define PD3I_GPIO_Port GPIOA
#define PD1I_Pin GPIO_PIN_7
#define PD1I_GPIO_Port GPIOA
#define PD8O_Pin GPIO_PIN_12
#define PD8O_GPIO_Port GPIOF
#define I2C2_SCL_Pin GPIO_PIN_10
#define I2C2_SCL_GPIO_Port GPIOB
#define I2C2_SDA_Pin GPIO_PIN_12
#define I2C2_SDA_GPIO_Port GPIOB
#define LPMode1_Pin GPIO_PIN_13
#define LPMode1_GPIO_Port GPIOB
#define REFDIV2_Pin GPIO_PIN_10
#define REFDIV2_GPIO_Port GPIOD
#define MDIO1_Pin GPIO_PIN_2
#define MDIO1_GPIO_Port GPIOA
#define PD4O_Pin GPIO_PIN_4
#define PD4O_GPIO_Port GPIOC
#define PD8I_Pin GPIO_PIN_14
#define PD8I_GPIO_Port GPIOF
#define Reset0_Pin GPIO_PIN_15
#define Reset0_GPIO_Port GPIOE
#define LPM_R0_Pin GPIO_PIN_11
#define LPM_R0_GPIO_Port GPIOB
#define RX_LOS0_Pin GPIO_PIN_7
#define RX_LOS0_GPIO_Port GPIOH
#define I2C4_SDA_Pin GPIO_PIN_12
#define I2C4_SDA_GPIO_Port GPIOH
#define I2C4_SCL_Pin GPIO_PIN_11
#define I2C4_SCL_GPIO_Port GPIOH
#define PD3O_Pin GPIO_PIN_4
#define PD3O_GPIO_Port GPIOA
#define PD4I_Pin GPIO_PIN_5
#define PD4I_GPIO_Port GPIOC
#define RX_LOS1_Pin GPIO_PIN_12
#define RX_LOS1_GPIO_Port GPIOE
#define EN_3V_3_Pin GPIO_PIN_8
#define EN_3V_3_GPIO_Port GPIOH
#define LD_RST_Pin GPIO_PIN_9
#define LD_RST_GPIO_Port GPIOH
#define RESET_EX_VDAC2_Pin GPIO_PIN_4
#define RESET_EX_VDAC2_GPIO_Port GPIOH
#define RESET_EX_VDAC_Pin GPIO_PIN_3
#define RESET_EX_VDAC_GPIO_Port GPIOH
#define PD5O_Pin GPIO_PIN_6
#define PD5O_GPIO_Port GPIOA
#define PD5I_Pin GPIO_PIN_0
#define PD5I_GPIO_Port GPIOB
#define EN_VTXDRV_Pin GPIO_PIN_2
#define EN_VTXDRV_GPIO_Port GPIOB
#define LD_ON_Pin GPIO_PIN_6
#define LD_ON_GPIO_Port GPIOH

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
