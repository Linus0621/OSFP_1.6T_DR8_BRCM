/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include <All_Include.h>
//#include "main.h"
//#include "adc.h"
//#include "crc.h"
//#include "flash.h"
//#include "i2c.h"
//#include "tim.h"
//#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
bool CDB_LIVE_UPDATE = false;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	SCB->VTOR = (uint32_t)&_sfixed; //Redirect Interrupt pointer.

	CDB_LIVE_UPDATE = _CDB_Live_update_check();
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
	HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
	SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
	if(!CDB_LIVE_UPDATE)
	{
	  MX_GPIO_Init();
	}
	MX_ADC1_Init();
	MX_ADC2_Init();
	MX_I2C1_Init();
	MX_I2C2_Init();
	MX_I2C3_Init();
	MX_TIM1_Init();
	MX_TIM2_Init();
	MX_CRC_Init();
  /* USER CODE BEGIN 2 */
	if(!CDB_LIVE_UPDATE)
	{
		configure_memory_map();
	}
	else
	{
	  configure_memory_map_cdb();
	}

	VccInit();
//	TemperatureInit();	//[Linus] 沒有外部熱敏電阻，溫度部分需再看怎麼做
	delay_ms(140);	//2025.12.15 減少3V3_5前的延遲時間，減少10ms，給EE確認
	App_function_ini_and_config();

	monitor_LowPowerMode_init();

	if(CDB_LIVE_UPDATE)	//from CMD_0109 + Hitless Reset
	{
		CDB_Reset_Flag.Reset_Hitless_En = 0x00;    //Clear Hitless flag after jump.
		power_sequence_for_CDB_RUN();	//set each MCU's GPIO high

		Init_Drivers_for_CDB_RUN();
		resampleADC();
	}
	else
	{
		if(LowPwrS()) ////If LowPwrs True, Enter ModuleLowPwr ;
		{
			LOWER_MEMORY.STATUS[1] = (LOWER_MEMORY.STATUS[1] & 0xF1) | MODULE_LOWPOWER_STATE;
			DEBUG_MEMORY.Now_State |= MODULE_LP;
			//Raise State Change Flag
			LOWER_MEMORY.L_ModuleStateChange |= BIT0;
			CheckMask(LOWER_MEMORY.L_ModuleStateChange & BIT0, MODULE_STATE_CHANGE_INT, LOWER_MEMORY.M_ModuleStateChange & BIT0);
			power_sequence_lowpower_mode();

			delay_ms(50);
			resampleADC();
			HAL_I2C_DeInit(&hi2c2);
		}
		else //If LowPwrs False, Enter ModulePwrUp and prepare for ModuleReady
		{
			//Exit condition met, Set the State to MODULE_PWRUP_STATE and Bypass to ModuleReady
			LOWER_MEMORY.STATUS[1] = (LOWER_MEMORY.STATUS[1] & 0xF1) | MODULE_PWRUP_STATE;
			DEBUG_MEMORY.Now_State = MODULE_PWRUP;
			//SM = enter ModulePwrUp
			power_sequence();
			Init_Drivers();
			//SM = exit ModulePwrUp
		}
	}
	_Global_TCC_1s_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//	  _Global_TCC_1s_Polling();
//	  setModuleState();
	  QSFP_DD_SR8_StateMachine();
//	  CDB_PM_Temp_Histogram_update();
//	  CDB_Live_Update_Function();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV2;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */


/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
