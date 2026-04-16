/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */
#include "tim.h"
//#include "spi.h"	// [Linus] SPI相關，目前沒有，後續再加
//#include "PMIC_Control.h"	// [Linus] PMIC相關，後續再加
//#include "CMD_DSP.h"	// [Linus] DSP相關，後續再加
#include "PMIC_MAX77812.h"
#include "DAC_AD5593R.h"


uint8_t DSP_working = 0;
uint8_t LDD_working = 0;

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins
     PB4(NJTRST)   ------> DEBUG_JTRST
     PA15(JTDI)   ------> DEBUG_JTDI
     PA14(JTCK/SWCLK)   ------> DEBUG_JTCK-SWCLK
     PA13(JTMS/SWDIO)   ------> DEBUG_JTMS-SWDIO
     PB3(JTDO/TRACESWO)   ------> DEBUG_JTDO-SWO
     PC1   ------> ETH_MDC
     PA2   ------> ETH_MDIO
     PH12   ------> I2C4_SDA
     PH11   ------> I2C4_SCL
*/
void MX_GPIO_Init(void)	// [DONE]
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOI, EN_DCDC3V_Pin|EN_VDDIO_Pin|M_INT_Pin|I2C_SEL_Pin
                          |MAX_CE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, I2C_CE_Pin|Reset0_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOH, MAX_EN_Pin|LPM_R1_Pin|EN_3V_3_Pin|LD_RST_Pin
                          |RESET_EX_VDAC2_Pin|RESET_EX_VDAC_Pin|LD_ON_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, MAX_CE2_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, EN_DCDC3V2_Pin, GPIO_PIN_SET);	//EN_DCDC3V2 如果沒有先啟動，在PowerSequence時，U22會把I2C總線拉到Low，會讓U21無法通訊。

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, EN_5V5_Pin|Reset1_Pin|EN_3V_2_Pin|EN_3V_6_Pin
                          |EN_1V5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, EN_P72A_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC, MODSELB1_Pin, GPIO_PIN_SET);	//EE提出需求，為了要讓BRCM GUI能夠跟DSP通訊，需先將MODSELB1設為HIGH

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOG, EN_3V_5_Pin|MAX_EN2_Pin|EN_MPS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(RSTL_DSP1_GPIO_Port, RSTL_DSP1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LPMode1_Pin|LPM_R0_Pin|EN_VTXDRV_Pin, GPIO_PIN_RESET);

  /**** EE提出需求，OPRXLOS0-7設為output，MCU初始化後設定為HIGH ****/
  HAL_GPIO_WritePin(GPIOD, OPRXLOS3_Pin | OPRXLOS4_Pin | OPRXLOS5_Pin | OPRXLOS7_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOC, OPRXLOS2_Pin | OPRXLOS1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOI, OPRXLOS0_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOB, OPRXLOS6_Pin, GPIO_PIN_SET);

  /***************************************************************/

  /*Configure GPIO pins : PIPin PIPin PIPin PIPin
                           PIPin */
  GPIO_InitStruct.Pin = EN_DCDC3V_Pin|EN_VDDIO_Pin|M_INT_Pin|I2C_SEL_Pin
                          |MAX_CE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pins : PDPin PDPin PDPin PDPin */
  GPIO_InitStruct.Pin = OPRXLOS3_Pin|OPRXLOS4_Pin|OPRXLOS5_Pin|OPRXLOS7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;	//EE提出需求，OPRXLOS0-7設為output，MCU初始化後設定為HIGH
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : PCPin PCPin */
  GPIO_InitStruct.Pin = OPRXLOS2_Pin|OPRXLOS1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;	//EE提出需求，OPRXLOS0-7設為output，MCU初始化後設定為HIGH
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PHPin PHPin */
  GPIO_InitStruct.Pin = M_RSTn_Pin|RX_LOS0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = OPRXLOS0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;	//EE提出需求，OPRXLOS0-7設為output，MCU初始化後設定為HIGH
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OPRXLOS0_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = M_LPWn_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(M_LPWn_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PEPin PEPin */
  GPIO_InitStruct.Pin = I2C_CE_Pin|Reset0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : PHPin PHPin PHPin PHPin
                           PHPin PHPin PHPin */
  GPIO_InitStruct.Pin = MAX_EN_Pin|LPM_R1_Pin|EN_3V_3_Pin|LD_RST_Pin
                          |RESET_EX_VDAC2_Pin|RESET_EX_VDAC_Pin|LD_ON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

  /*Configure GPIO pins : PAPin PAPin */
  GPIO_InitStruct.Pin = MAX_CE2_Pin|EN_DCDC3V2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PFPin PFPin PFPin PFPin
                           PFPin */
  GPIO_InitStruct.Pin = EN_5V5_Pin|Reset1_Pin|EN_3V_2_Pin|EN_3V_6_Pin
                          |EN_1V5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : PCPin PCPin */
  GPIO_InitStruct.Pin = EN_P72A_Pin|MODSELB1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PGPin PGPin PGPin */
  GPIO_InitStruct.Pin = EN_3V_5_Pin|MAX_EN2_Pin|EN_MPS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = RSTL_DSP1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RSTL_DSP1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = MDC1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF11_ETH;
  HAL_GPIO_Init(MDC1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = OPRXLOS6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;	//EE提出需求，OPRXLOS0-7設為output，MCU初始化後設定為HIGH
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OPRXLOS6_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PBPin PBPin PBPin */
  GPIO_InitStruct.Pin = LPMode1_Pin|LPM_R0_Pin|EN_VTXDRV_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = REFDIV2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(REFDIV2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = MDIO1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF11_ETH;
  HAL_GPIO_Init(MDIO1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PHPin PHPin */
  GPIO_InitStruct.Pin = I2C4_SDA_Pin|I2C4_SCL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF4_I2C4;
  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

  /*Configure GPIO pin : PtPin */
  GPIO_InitStruct.Pin = RX_LOS1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(RX_LOS1_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 2 */
extern I2C_HandleTypeDef hi2c2;
extern HAL_StatusTypeDef mp5491_set_current(uint8_t channel_id, float target_current_mA,  uint8_t slew_rate_code,uint8_t bank);
extern HAL_StatusTypeDef mp5491_read_current(uint8_t channel_id, uint16_t *read_back_buf);
extern HAL_StatusTypeDef mp5491_set_channel_enable(uint8_t channel_id, uint8_t enable, uint8_t bank);
extern HAL_StatusTypeDef mp5491_i2c_read(uint8_t reg_addr, uint8_t *data_8bit, uint8_t u8Bank);
extern HAL_StatusTypeDef mp5491_i2c_write(uint8_t reg_addr, uint8_t data_8bit,uint8_t u8Bank);
extern HAL_StatusTypeDef mp5491_read_all_registers_to_map(uint8_t bank);
extern HAL_StatusTypeDef mp5491_write_all_registers_to_device(uint8_t bank);
void power_sequence(void)	// [DONE] 2025.11.20 EE確認Power Sequence上電順序OK
{
	max77812_t pwr;
//	int test_val = 0;
//	int r_val = 0;
	uint8_t rb_data_temp;
	float Current_tmp;

	max77812_init(&pwr, &hi2c2, /*addr7=*/0x33, /*timeout_ms=*/20);

	//=== Step 1 ===
	HAL_GPIO_WritePin(EN_3V_5_GPIO_Port, EN_3V_5_Pin, GPIO_PIN_SET);	//EN_3V_5(PG6) ON

	delay_us(4500);	//TBD(4.5ms)
	delay_ms(10);	//2025.12.15 3V3_5開啟後，多延遲10ms，給EE確認

	//=== Step 2 ===
	HAL_GPIO_WritePin(EN_DCDC3V_GPIO_Port, EN_DCDC3V_Pin, GPIO_PIN_SET);	//EN_DCDC3V(PI7) ON

	delay_us(3800);	//TBD(3.8ms)

	//=== Step 3 ===
	HAL_GPIO_WritePin(MAX_CE_GPIO_Port, MAX_CE_Pin, GPIO_PIN_SET);	//MAX_CE(PI1) ON

	//I2C_CE(PE5)=high, I2C_SEL(PI5)=low, MCU Access U21
	HAL_GPIO_WritePin(I2C_CE_GPIO_Port, I2C_CE_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(I2C_SEL_GPIO_Port, I2C_SEL_Pin, GPIO_PIN_RESET);

	delay_ms(100);

	//U21 setting
	// 設定電壓：LX1=0.60V、LX2=0.60V、LX4=0.72V（LX3不需設定也可）
//	max77812_set_vout_mv(&pwr, 1, 600);   // M1 → LX1 = 0.60V
//	delay_ms(1);
//	max77812_set_vout_mv(&pwr, 2, 600);   // M2 → LX2 = 0.60V
//	delay_ms(1);
//	max77812_set_vout_mv(&pwr, 4, 720);   // M4 → LX4 = 0.72V
//	delay_ms(1);
//	// max77812_set_vout_mv(&pwr, 3, xxx); // LX3 不輸出，可不設
	max77812_set_vout_reg(&pwr, 1, PMIC.MAX77812[0].M1_VOUT);   // M1 → LX1 = 0.60V
	delay_ms(1);
	max77812_set_vout_reg(&pwr, 2, PMIC.MAX77812[0].M2_VOUT);   // M2 → LX2 = 0.60V
	delay_ms(1);
	max77812_set_vout_reg(&pwr, 4, PMIC.MAX77812[0].M4_VOUT);   // M4 → LX4 = 0.72V
	delay_ms(1);
	// max77812_set_vout_reg(&pwr, 3, xxx); // LX3 不輸出，可不設

	max77812_set_enable(&pwr, /*M1*/1, /*M2*/1, /*M3*/0, /*M4*/0);
	delay_us(300);
	max77812_set_enable(&pwr, /*M1*/1, /*M2*/1, /*M3*/0, /*M4*/1);
	delay_us(300);
	HAL_GPIO_WritePin(MAX_EN_GPIO_Port, MAX_EN_Pin, GPIO_PIN_SET);	//MAX_EN(PH13) ON

	max77812_read_all_regs_to_map(&pwr, &PMIC.MAX77812[0]);

	HAL_GPIO_WritePin(EN_DCDC3V2_GPIO_Port, EN_DCDC3V2_Pin, GPIO_PIN_SET);	//EN_DCDC3V2(PA9) ON

	delay_us(3800);	//TBD(3.8ms)

	//=== Step 4 ===
	//I2C_CE(PE5)=high, I2C_SEL(PI5)=high, DSP Access U21
	HAL_GPIO_WritePin(I2C_CE_GPIO_Port, I2C_CE_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(I2C_SEL_GPIO_Port, I2C_SEL_Pin, GPIO_PIN_SET);


	HAL_GPIO_WritePin(MAX_CE2_GPIO_Port, MAX_CE2_Pin, GPIO_PIN_SET);	//MAX_CE2(PA11) ON

	//U22 setting
	// 設定電壓：LX1=0.9V、LX2=0.9V、LX3=1.5V、LX4=0.72V
//	max77812_set_vout_mv(&pwr, 1, 900);   // M1 → LX1 = 0.90V
//	max77812_set_vout_mv(&pwr, 2, 900);   // M2 → LX2 = 0.90V
//	max77812_set_vout_mv(&pwr, 4, 720);   // M4 → LX4 = 0.72V
//	max77812_set_vout_mv(&pwr, 3, 1500);  // M3 → LX3 = 1.50V
	max77812_set_vout_reg(&pwr, 1, PMIC.MAX77812[1].M1_VOUT);   // M1 → LX1 = 0.90V
	max77812_set_vout_reg(&pwr, 2, PMIC.MAX77812[1].M2_VOUT);   // M2 → LX2 = 0.90V
	max77812_set_vout_reg(&pwr, 4, PMIC.MAX77812[1].M4_VOUT);   // M4 → LX4 = 0.72V
	max77812_set_vout_reg(&pwr, 3, PMIC.MAX77812[1].M3_VOUT);   // M3 → LX3 = 1.50V

	delay_ms(1);

	//=== Step 5 ===
	delay_us(300);	// TBD(300us) multi-phase?

	//=== Step 6 ===
	HAL_GPIO_WritePin(EN_P72A_GPIO_Port, EN_P72A_Pin, GPIO_PIN_SET);	//EN_P72A(PC13) ON

	delay_us(300);	// TBD(300us)
	delay_us(500);	// 2025.12.17 DVDDIO要在DVDDM之後，所以請外包將DVDDIO延後0.1ms
	delay_ms(10);	// 2025.12.22 實測後DVDDIO還是比DVDDM快了0.6ms，故再增加延遲時間來驗證。

	//=== Step 7 ===
	HAL_GPIO_WritePin(EN_VDDIO_GPIO_Port, EN_VDDIO_Pin, GPIO_PIN_SET);	//EN_VDDIO(PI6) ON

	delay_us(500);	// TBD(500us)

	//=== Step 8 ===
	max77812_set_enable(&pwr, /*M1*/0, /*M2*/0, /*M3*/0, /*M4*/1);
	delay_us(300);
	max77812_set_enable(&pwr, /*M1*/1, /*M2*/1, /*M3*/0, /*M4*/1);
	delay_us(300);
	max77812_set_enable(&pwr, /*M1*/1, /*M2*/1, /*M3*/1, /*M4*/1);
	HAL_GPIO_WritePin(MAX_EN2_GPIO_Port, MAX_EN2_Pin, GPIO_PIN_SET);	//MAX_EN2(PG8) ON
	delay_us(300);	// TBD(300us)

	max77812_read_all_regs_to_map(&pwr, &PMIC.MAX77812[1]);
	//=== Step 9 ===
	HAL_GPIO_WritePin(EN_VTXDRV_GPIO_Port, EN_VTXDRV_Pin, GPIO_PIN_SET);	//EN_VTXDRV(PB2) ON

	delay_ms(2);
	delay_ms(700);	//2025.12.17 EE提出Reset Low->High時間往後20ms

	//=== Step 10 ===
	HAL_GPIO_WritePin(RSTL_DSP1_GPIO_Port, RSTL_DSP1_Pin, GPIO_PIN_SET);	//RSTL_DSP1(PD14) ON

	//TIA Power
	delay_ms(50);
	HAL_GPIO_WritePin(EN_3V_6_GPIO_Port, EN_3V_6_Pin, GPIO_PIN_SET);	//EN_3V_6 ON
	HAL_GPIO_WritePin(EN_3V_3_GPIO_Port, EN_3V_3_Pin, GPIO_PIN_SET);	//EN_3V_3 ON

	//LDD/DAC Power
	HAL_GPIO_WritePin(EN_3V_2_GPIO_Port, EN_3V_2_Pin, GPIO_PIN_SET);	//EN_3V_2 ON
	delay_ms(5);
	HAL_GPIO_WritePin(EN_5V5_GPIO_Port, EN_5V5_Pin, GPIO_PIN_SET);		//EN_5V5 ON
	delay_ms(5);
	HAL_GPIO_WritePin(EN_MPS_GPIO_Port, EN_MPS_Pin, GPIO_PIN_SET);		//EN_MPS ON
	delay_ms(5);
	HAL_GPIO_WritePin(LD_ON_GPIO_Port, LD_ON_Pin, GPIO_PIN_SET);		//LD_ON ON
	delay_ms(5);
	HAL_GPIO_WritePin(RESET_EX_VDAC2_GPIO_Port, RESET_EX_VDAC2_Pin, GPIO_PIN_SET);	//RESET_EX_VDAC2 ON
	delay_ms(5);
	HAL_GPIO_WritePin(RESET_EX_VDAC_GPIO_Port, RESET_EX_VDAC_Pin, GPIO_PIN_SET);	//RESET_EX_VDAC ON
	PowerPinRefresh();

	delay_ms(80);	//2025.12.16 實測要有80ms的延遲，後續電流才會輸出
//	mp5491_i2c_write(0x00, 0x80, 0);
//	mp5491_i2c_read(0x00, &rb_data_temp, 0);
//
//	Current_tmp = (float)Temp.LDD_Current_Code[0] * 0.25f;
//	if(Current_tmp > 250.0f)	Current_tmp = 250.0f;
//	mp5491_set_current(1, Current_tmp, 0x00, 0);
//	mp5491_read_current(1, &Temp.LDD_Current_Code_Rb[0]);
//	mp5491_set_channel_enable(1, 1, 0);
//
//	Current_tmp = (float)Temp.LDD_Current_Code[1] * 0.25f;
//	if(Current_tmp > 250.0f)	Current_tmp = 250.0f;
//	mp5491_set_current(2, Current_tmp, 0x00, 0);
//	mp5491_read_current(2, &Temp.LDD_Current_Code_Rb[1]);
//	mp5491_set_channel_enable(2, 1, 0);
//
//	Current_tmp = (float)Temp.LDD_Current_Code[2] * 0.25f;
//	if(Current_tmp > 250.0f)	Current_tmp = 250.0f;
//	mp5491_set_current(3, Current_tmp, 0x00, 0);
//	mp5491_read_current(3, &Temp.LDD_Current_Code_Rb[2]);
//	mp5491_set_channel_enable(3, 1, 0);
//
//	Current_tmp = (float)Temp.LDD_Current_Code[3] * 0.25f;
//	if(Current_tmp > 250.0f)	Current_tmp = 250.0f;
//	mp5491_set_current(4, Current_tmp, 0x00, 0);
//	mp5491_read_current(4, &Temp.LDD_Current_Code_Rb[3]);
//	mp5491_set_channel_enable(4, 1, 0);

	mp5491_write_all_registers_to_device(0);
	mp5491_read_all_registers_to_map(0);

	AD5593R_Init();
}

void power_sequence_lowpower_mode(void)
{
	PowerPinRefresh();
}

void power_sequence_for_CDB_RUN(void)
{
	PowerPinRefresh();
}


void PowerPinRefresh(void)
{
	// [Linus] IO相關，後續再加
//	uint8_t levelTemp;
//
//	levelTemp = 0;
//	levelTemp |= HAL_GPIO_ReadPin(REFDIV2_GPIO_Port, REFDIV2_Pin)			<< 0;
//	levelTemp |= HAL_GPIO_ReadPin(P3V3_DC_EN_GPIO_Port, P3V3_DC_EN_Pin)		<< 1;
//	levelTemp |= HAL_GPIO_ReadPin(P3V63_LDD_EN_GPIO_Port, P3V63_LDD_EN_Pin)	<< 2;
//	levelTemp |= HAL_GPIO_ReadPin(ISL91212_EN_GPIO_Port, ISL91212_EN_Pin)	<< 3;
//	levelTemp |= HAL_GPIO_ReadPin(Crystal_EN_GPIO_Port, Crystal_EN_Pin) 	<< 4;
//	levelTemp |= HAL_GPIO_ReadPin(LDD_TXDIS1_GPIO_Port, LDD_TXDIS1_Pin)		<< 5;
//	levelTemp |= HAL_GPIO_ReadPin(LDD_TXDIS2_GPIO_Port, LDD_TXDIS2_Pin) 	<< 6;
//	levelTemp |= HAL_GPIO_ReadPin(DSP_MODSEL_GPIO_Port, DSP_MODSEL_Pin)		<< 7;
//	DEBUG_MEMORY.PinControl[0] = levelTemp;
//
//	levelTemp = 0;
//	levelTemp |= HAL_GPIO_ReadPin(DSP_LPMode_GPIO_Port, DSP_LPMode_Pin)		<< 0;
//
//	if(levelTemp & BIT0)
//		IDENTIFY_PAGE[0x75] = DSP_STATUS_LOW_POWER_MODE;
//	else
//		IDENTIFY_PAGE[0x75] = DSP_STATUS_READY;
//
//	levelTemp |= HAL_GPIO_ReadPin(DSP_RESET_GPIO_Port, DSP_RESET_Pin)		<< 1;
//	levelTemp |= HAL_GPIO_ReadPin(DSP_Enable_GPIO_Port, DSP_Enable_Pin)		<< 2;
//	levelTemp |= HAL_GPIO_ReadPin(TIA_LOS1_GPIO_Port, TIA_LOS1_Pin)			<< 3;
//	levelTemp |= HAL_GPIO_ReadPin(TIA_LOS2_GPIO_Port, TIA_LOS2_Pin)			<< 4;
//	levelTemp |= HAL_GPIO_ReadPin(FLASH_HOLD_GPIO_Port, FLASH_HOLD_Pin)		<< 5;
//	levelTemp |= HAL_GPIO_ReadPin(P1V8_LDD_EN_GPIO_Port, P1V8_LDD_EN_Pin)	<< 6;
//	levelTemp |= HAL_GPIO_ReadPin(TIA_LPMODE_GPIO_Port, TIA_LPMODE_Pin)		<< 7;
//	DEBUG_MEMORY.PinControl[1] = levelTemp;
//
//	levelTemp = 0;
//	levelTemp |= HAL_GPIO_ReadPin(INT_GPIO_Port, INT_Pin)					<< 0;
//	levelTemp |= HAL_GPIO_ReadPin(LPWn_GPIO_Port, LPWn_Pin)					<< 1;
//	levelTemp |= PMIC_En_check(PMIC_P0V9_EN)								<< 2;
//	levelTemp |= PMIC_En_check(PMIC_P0V75_EN)								<< 3;
//	levelTemp |= PMIC_En_check(PMIC_P1V8_EN)								<< 4;
//	DEBUG_MEMORY.PinControl[2] = levelTemp;
//
//	//Check DSP Pins working or not (i2c.master will Interrupt)
//	if(	CHECK_PIN_CONTROL_0(ISL91212_EN_CHECK)	&& \
//		CHECK_PIN_CONTROL_1(DSP_Enable_CHECK) )
//	{
//		DSP_working = 1;
//	}
//	else
//	{
//		DSP_working = 0;
//	}
//
//	//Check LDD Pins working or not (i2c.master will Interrupt)
//	if(	CHECK_PIN_CONTROL_1(P1V8_LDD_EN_CHECK) && \
//		CHECK_PIN_CONTROL_0(P3V3_DC_EN_CHECK) && \
//		CHECK_PIN_CONTROL_0(P3V63_LDD_EN_CHECK) )
//	{
//		LDD_working = 1;
//	}
//	else
//	{
//		LDD_working = 0;
//	}
}

uint8_t DSP_WORKING(void)
{
	return DSP_working;
}

/* USER CODE END 2 */
