/*
 * MAP_SRAM.c
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */
#include "MAP_SRAM.h"

CTLE_MAP			CTLE;
CTLE_MAP			TxEq_Page;
CTLE_MAP			RxPre_Page;
CTLE_MAP			RxAmp_Page;
CTLE_MAP			RxPost_Page;
PASSWORD_PAGE_MAP	PASSWORD_PAGE;
CALIB_GLOBAL_MAP	CALIB_GB;
CALIB_CHANNEL_MAP	CALIB_CH;
CALIB_TXP_MAP		CALIB_TXP;
DEBUG_MEMORY_MAP	DEBUG_MEMORY		__attribute__((section(".DEBUG_MEMORY")));
uint8_t				IDENTIFY_PAGE[128];
MSA_FLAG_MAP		MSA_FLAG			__attribute__((section(".MSA_FLAG")));
USER_INT_MAP		SW_Flag;
SI_SETTING_MAP		SI_DEFAULT			__attribute__((section(".SI_DEFAULT")));
SI_SETTING_MAP		SET0_BUFFER1;
SI_SETTING_MAP		SET0_BUFFER2;
uint8_t				ERRORCODE_BUFFER[4];

uint8_t				inner_INFO_Backup[128];
I2C_S_FLAG_MAP		I2C_S_FLAG;			//__attribute__((section (".FA_I2C_S_FLAG")))	;
State_Machine_Reg   SM_Reg				__attribute__((section(".STATE_MACHINE_FLAG")));
ST_CDB_Reset_Flag	CDB_Reset_Flag		__attribute__((section(".CDB_RESET_FLAG")));

LDD_VGA_LUT			LDD_VGA_SET[2]		__attribute__((section(".LDD_VGA_MEMORY")));
MACOM_TIA_MAP		MACOM_TIA[2]		__attribute__((section(".TIA_MEMORY")));
PMIC_MAP			PMIC				__attribute__((section(".MAX77812_MEMORY")));
DAC_MAP				DAC[2]				__attribute__((section(".DAC_MEMORY")));
TEMP_MAP			Temp				__attribute__((section(".Temp_MEMORY")));
LDD_MAP				LDD					__attribute__((section(".LDD_MEMORY")));

uint8_t Read_Temp[2][128];

uint8_t	FLASH_BUFFER[3][128];





