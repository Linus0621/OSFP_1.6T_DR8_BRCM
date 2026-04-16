/**
 * init.h
 * This file is intended to contain definitions and configuration details for
 * features and devices that are available on the board, e.g., frequency and
 * startup time for an external crystal, external memory devices, LED and USART pins.
 * 
 * Created: 2018/9/4
 * Author: Wayne_Lin
 */


#include "All_Include.h"


void App_function_ini_and_config(void)
{
	//Enable EXT IRQ for ModSelL pin to enable I2C_Slave or not
	I2C_slave_init();
	
//#if VDM_Funtion
//	VDM_init();
//#endif //#if VDM_Funtion
//
//#if CDB_Function
//
//	DATA_RECORD_CHECK(CDB_FLAG_FLASH);
//	CDB_Function_init();
//
//#endif //#if CDB_Function

	//CMIS 4.0
	//update Active FW Version
	LOWER_MEMORY.Module_Firmware_Version[0] = MSB_MSA_VERSION;
	LOWER_MEMORY.Module_Firmware_Version[1] = LSB_MSA_VERSION;
	
}

void configure_memory_map(void)
{
	uint32_t calChkSum, origChkSum;
	uint32_t memory_start_addr, memory_end_addr;
	uint32_t memory_addr;


	memory_start_addr = PROGRAM_MEM_START;	//0x08000
	memory_end_addr   = PROGRAM_MEM_END;	//0x3BFFF

	//Clear all memory
	memset(&LOWER_MEMORY.IDENTIFIER,0x00,0x1800);
	
	//Read Page F4 and copy into SRAM for Password
	memcpy((uint8_t*)&PASSWORD_PAGE, PASSWORD_PAGE_FACTORY_SETTING, sizeof(PASSWORD_PAGE));
	//Init all GP_REG variables zero. (memset(), String.h Library function)


	
	//計算 FW area CS from 0x8000 ~ 0x70000
	//calChkSum = CheckSumArithmatic_32t((uint8_t*)PROGRAM_MEM_START, (uint8_t*)PROGRAM_MEM_END);
	calChkSum = CheckSumArithmatic_32t((uint8_t*)memory_start_addr, (uint8_t*)memory_end_addr);	//v11.16 revise for re-cal the area A/B CS
	origChkSum = (_16bit_swap(DEBUG_MEMORY.MCheckSumApp) << 16) | _16bit_swap(DEBUG_MEMORY.LCheckSumApp);
	
	if(calChkSum != origChkSum)
	{
		//this is the lower CS (2 Byte) will show in GUI
		DEBUG_MEMORY.LCheckSumApp = calChkSum;
		DEBUG_MEMORY.LCheckSumApp = _16bit_swap(DEBUG_MEMORY.LCheckSumApp);
		
		DEBUG_MEMORY.MCheckSumApp = calChkSum >> 16;
		DEBUG_MEMORY.MCheckSumApp = _16bit_swap(DEBUG_MEMORY.MCheckSumApp);
		calChkSum = _32bit_swap(calChkSum);

	}
	
	//Read Flash Page 0xFA to SRAM Page 0xFA
	memcpy((uint8_t*)inner_INFO_Backup, FLASH_INNER_INFO_DEFAULT, sizeof(inner_INFO_Backup));

	
	//clean F0 SRAM
	//Read Page F0 from Flash and copy into SRAM as default
	memcpy((uint8_t*)IDENTIFY_PAGE, IDENTIFY_DEFAULTS, 64);
#if CDB_Function
	//page F0 module number
	memcpy((uint8_t*)&IDENTIFY_PAGE[0x40], (uint8_t*)file_info, strlen(file_info));
#endif
	
	//update latest FW Version 
 	IDENTIFY_PAGE[0] = MSB_MSA_VERSION;//Version shouldn't save in the table.
 	IDENTIFY_PAGE[1] = LSB_MSA_VERSION;
 	IDENTIFY_PAGE[58] = MSB_INTERNAL_VERSION;
 	IDENTIFY_PAGE[59] = LSB_INTERNAL_VERSION;

 	//Get DSP API version
	uint8_t verBuf[3];
	//TODO-Get DSP API version
	//get_sdk_version(&verBuf[0], &verBuf[1], &verBuf[2]);
	memcpy(&IDENTIFY_PAGE[0x62], &verBuf[0], 3);
	

	//update latest Version 
//	DATA_RECORD_CHECK(BOOT_INFO_FLASH);
//	EEPROM_READ(CRC32_INFO_BOOTLOADER_VER, (uint8_t*)&IDENTIFY_PAGE[0x60], 2);
// 	memcpy((uint8_t*)&IDENTIFY_PAGE[0x60], (uint8_t*)CRC32_INFO_BOOTLOADER_VER, 2);//Get Bootloader Ver.           //bootloader check?????

	*((uint16_t*)&IDENTIFY_PAGE[60]) = DEBUG_MEMORY.LCheckSumApp;
	
	
/*******************************Factory table Init Start*********************************************/
	//Read Page E4 & E6 and copy into SRAM for CALIBRATION
	memcpy((uint8_t*)&CALIB_GB, (uint8_t*)CALIBRATIN_GLOBAL_DEFAULTS, sizeof(CALIB_GB));
	memcpy((uint8_t*)&CALIB_CH, (uint8_t*)CALIBRATIN_CHANNEL_DEFAULTS, sizeof(CALIB_CH));
	memcpy((uint8_t*)&CALIB_TXP, (uint8_t*)CALIBRATIN_TXP_DEFAULTS, sizeof(CALIB_TXP));
	
#if !NEW_GAIN_LUT
	memcpy((uint8_t*)&LDD_VGA_SET, (uint8_t*)VGA_LUT_DEFAULT, sizeof(LDD_VGA_SET));
#endif
	memcpy((uint8_t*)&MACOM_TIA, (uint8_t*)TIA_DEFAULT, sizeof(MACOM_TIA));
	memcpy((uint8_t*)&PMIC, (uint8_t*)PMIC_MAX77812_DEFAULT, sizeof(PMIC_MAX77812_DEFAULT));
	memcpy((uint8_t*)&Temp, (uint8_t*)TEMP_DEFAULT, sizeof(Temp));
	memcpy((uint8_t*)&DAC, (uint8_t*)DAC_DEFAULT, sizeof(DAC_DEFAULT));
	memcpy((uint8_t*)&LDD, (uint8_t*)LDD_DEFAULT, sizeof(LDD_DEFAULT));

	//Read Page E0 and copy into SRAM for CTLE
//	memcpy((uint8_t*)&TxEq_Page, TX_EQ_DEFAULTS, 128);
	memcpy((uint8_t*)&RxPre_Page	,RX_PRE_DEFAULTS	,sizeof(RxPre_Page));
	memcpy((uint8_t*)&RxAmp_Page	,RX_AMP_DEFAULTS	,sizeof(RxAmp_Page));
	memcpy((uint8_t*)&RxPost_Page	,RX_POST_DEFAULTS	,sizeof(RxPost_Page));

	// [Linus] DSP相關，後續再加
//	memcpy((uint8_t*)&DSP_GLOBAL, DSP_GLOBAL_DEFAULTS, sizeof(DSP_GLOBAL_MAP));
//	memcpy((uint8_t*)&DSP_HOST_PRBS, DSP_HOST_PRBS_DEFAULTS, sizeof(DSP_PRBS_MAP));
//	memcpy((uint8_t*)&DSP_LINE_PRBS, DSP_LINE_PRBS_DEFAULTS, sizeof(DSP_PRBS_MAP));
//	for (uint8_t channel=0;channel<CHANNEL_NUM;channel++)
//	{
//		memcpy((uint8_t*)&DSP_HOST_TRX_CONFIG[channel], DSP_HOST_TRX_DEFAULTS[channel], sizeof(DSP_TRX_CONFIG_MAP));
//		memcpy((uint8_t*)&DSP_LINE_TRX_CONFIG[channel], DSP_LINE_TRX_DEFAULTS[channel], sizeof(DSP_TRX_CONFIG_MAP));
//	}
//	memset((uint8_t*)&DSP_LANE_STATUS, 0x00, sizeof(DSP_LANE_STATUS_MAP));
//	memset((uint8_t*)&DSP_CMIS_HISTOGRAM, 0x00, sizeof(DSP_CMIS_HISTOGRAM_MAP));
//	memset((uint8_t*)&DSP_FEC_MONITOR1, 0x00, sizeof(DSP_FEC_MONITOR_MAP_1));
//	memset((uint8_t*)&DSP_FEC_MONITOR2, 0x00, sizeof(DSP_FEC_MONITOR_MAP_2));
//	memset((uint8_t*)&DSP_BER, 0x00, sizeof(DSP_BER_MAP));
//
//	//True means default invert, it will used for polarity flip in MSA page.
//	SW_Flag.DEFAULT_TX_POLARITY	 = DSP_GLOBAL.polarity.hrx;
//	SW_Flag.DEFAULT_RX_POLARITY	 = DSP_GLOBAL.polarity.htx;
//	SW_Flag.DEFAULT_LTX_POLARITY = DSP_GLOBAL.polarity.ltx;
//	SW_Flag.DEFAULT_LRX_POLARITY = DSP_GLOBAL.polarity.lrx;
/*******************************Factory table Init end*********************************************/
	//把Default(Flash)區域的數值複製到SRAM
	//Page0-2
#ifndef _ExtEEPROM_


	memory_addr = DATA_RECORD_CHECK(PAGE00_TO_PAGE02);
	memcpy((uint8_t*)PAGE00_MEMORY	, 	(uint8_t*)memory_addr + 0	, 128);
	memcpy((uint8_t*)&PAGE01_MEMORY	, 	(uint8_t*)memory_addr + 128	, 128);
	memcpy((uint8_t*)&PAGE02_MEMORY	, 	(uint8_t*)memory_addr + 256	, 128);

	//Page3
	memory_addr = DATA_RECORD_CHECK(PAGE03);
	memcpy((uint8_t*)PAGE03_MEMORY	, 	(uint8_t*)memory_addr, 128);

#else
	memcpy((uint8_t*)PAGE00_MEMORY	, 	(uint8_t*)PAGE00_MEMORY_FACTORY_SETTING, 128);
	memcpy((uint8_t*)&PAGE01_MEMORY	, 	(uint8_t*)PAGE01_MEMORY_FACTORY_SETTING, 128);
	memcpy((uint8_t*)&PAGE02_MEMORY	, 	(uint8_t*)PAGE02_MEMORY_FACTORY_SETTING, 128);
	memcpy((uint8_t*)PAGE03_MEMORY	, 	(uint8_t*)PAGE03_MEMORY_FACTORY_SETTING, 128);
#endif

	memcpy((uint8_t*)&PAGE13_MEMORY, PAGE13_MEMORY_DEFAULTS, 16);

#if CMIS5_0	
	PAGE13_MEMORY.M_LossReferenceClock = 0x80;
	memset((uint8_t*)&PAGE13_MEMORY.M_HostChkGatingComplete, 0xFF, 6);
#endif	

	//Read Page E8 and copy into SRAM for SRAM default
	memcpy(&FLASH_BUFFER[0][0], (uint8_t*)SRAM_PAGE_DEFAULTS, 128);

	LOWER_MEMORY.IDENTIFIER = PAGE00_MEMORY[0];
	
	LOWER_MEMORY.VERSION_ID = REFER_MSA_VER;//QSFP-DD Ver	//v11.18 revise, direct to access the MSA version
	
	LOWER_MEMORY.STATUS[0] = FLASH_BUFFER[0][1];
	LOWER_MEMORY.STATUS[1] = MODULE_LP;
    
	//=====Page E8 byte 0x82 & 0xEA define Start.====
	//byte 0x82(FLASH_BUFFER[0][2])
	LOWER_MEMORY.SOFTWARE_RESET 	= FLASH_BUFFER[0][2] & 0xE7;
	//byte 0xEA(FLASH_BUFFER[0][106])
	SW_Flag.I2C_M_STOP				= (FLASH_BUFFER[0][106] 	& BIT0) ? 0x07 : 0 ;//1 = En (default 0)
	DEBUG_MEMORY.I2C_disable		= (SW_Flag.I2C_M_STOP) ? 0x03 : 0x00;
	SW_Flag.VDM_Update_En			= !(FLASH_BUFFER[0][106] 	& BIT1);			//0 = En (default 0)
//	SW_Flag.ZTE_App_En				= FLASH_BUFFER[0][106] 		& BIT2;				//1 = En (default 0 for standard)
	SW_Flag.ARISTA_App_En			= FLASH_BUFFER[0][106] 		& BIT3;				//1 = En (default 0 for standard)
	SW_Flag.COB_DSP					= (FLASH_BUFFER[0][106] 	& BIT4) ? 1 : 0 ;	//1 = En (default 0)
	DEBUG_MEMORY.DSP_API_EN			= SW_Flag.COB_DSP;					//1 = full function, 0 = only LDD (default 1)
//	SW_Flag.DSP_Operation_mode_load_from_Flash_En =	FLASH_BUFFER[0][106] & BIT6;	//1 = En (default 0 for normal use, 1 = debug, save mode)
	//====Page E8 byte 0x82 & 0xEA define End.====
     
	memcpy(&LOWER_MEMORY.M_ModuleStateChange, &FLASH_BUFFER[0][7], 6);

	memset(&PAGE10_MEMORY, 0x00, 128);
	memcpy(&PAGE10_MEMORY.M_LANE_STATE_CHANGE, &FLASH_BUFFER[0][63], 19);
	MSA_FLAG.maskStatus[0] = 0xFFFF;
	MSA_FLAG.maskStatus[1] = 0xFFFF;

	memcpy(&LOWER_MEMORY.MODULE_TYPE_ADVERTISING_CODE, &FLASH_BUFFER[0][13], 33);
     
	 
	uint8_t appSelCount, appSel, *appAddress;
	
	//Initial the State Machine Register 
	SM_Reg.DataPathDeinitS = 0x01;
	SM_Reg.DataPathReDeinitS = 0x01;
	SM_Reg.DataPathDeactivateS = 0x01;
	SM_Reg.ChState = 0xFF;	//v11.21 fix , wait state matchine update
							//while DataPathInit, then set the setting to DSP

     
	appSel = CALIB_GB.tag & 0xF0;
	//Judge the default app is valid or not.
	if(!appSel){
		appSel = 0x10;
	}else{
		uint8_t appCode = appSel >> 4;
		if(appCode > 8)//Application 9~15 is in Page01
			appAddress = (uint8_t*)&PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9];
		else
			appAddress = (uint8_t*)&LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1];
	    
		//If Apply Apsel Code Contents Contain any 0, Set Default Apsel code 
		if(!appAddress[0] || !(appAddress[2] & 0x0F) || !(appAddress[2] & 0xF0) || !appAddress[3] || !PAGE01_MEMORY.MEDIA_LANE_ASSIGNMENT[appCode - 1])
			appSel = 0x10;
	}
	
	//Get the Host Electrical Lanes for this Application
	appSelCount = GetAppSelCount(appSel) - 1;
	PAGE10_MEMORY.S0_APPLICATION_SELECT[0] = appSel;
	//Set Set0 Explicit Control Bit for lane 1
	PAGE10_MEMORY.S0_APPLICATION_SELECT[0] |= FLASH_BUFFER[0][62] & BIT0;

	//Set the Apsel code and Explicit Control Bit for lane 2~8
	for(uint8_t i=1; i<CHANNEL_NUM; i++){
		if(appSelCount){
			PAGE10_MEMORY.S0_APPLICATION_SELECT[i] = PAGE10_MEMORY.S0_APPLICATION_SELECT[i - 1] & 0xFE;
			appSelCount--;
		}else{
			PAGE10_MEMORY.S0_APPLICATION_SELECT[i] = appSel + (i << 1);
			appSelCount = GetAppSelCount(appSel) - 1;
		}
	     
		if(FLASH_BUFFER[0][62] & (0x01 << i))
			PAGE10_MEMORY.S0_APPLICATION_SELECT[i] |= BIT0;
	}
     
	//Set the HOST_LANE_MAPPING & MODULE_LANE_MAPPING
	for(uint8_t i=0; i<CHANNEL_NUM; i++)
	{
		PAGE11_MEMORY.HOST_LANE_MAPPING[i] = FLASH_BUFFER[0][112 + i];
		PAGE11_MEMORY.MODULE_LANE_MAPPING[i] = FLASH_BUFFER[0][120 + i];
	}
	
	//Set DataPath State Machine to DeActivacted
	for(uint8_t i=0;i<4;i++)
		PAGE11_MEMORY.DATAPATH_STATE[i] = 0x11;

	//CDR Control is Permanently Assert (Could not be turn off)
	PAGE10_MEMORY.S0_TX_CDR_CONTROL = 0xFF;	//FF = CDR implement
	PAGE10_MEMORY.S0_RX_CDR_CONTROL = 0xFF;	//FF = CDR implement
	
/**************Set Control default value to driver's map*****************/
	memcpy(&PAGE10_MEMORY.TX_POLARITY_FLIP, &FLASH_BUFFER[0][48], 11);

	SW_Flag.MODIFY_TX_POLARITY_FLIP = PAGE10_MEMORY.TX_POLARITY_FLIP;
// 	SW_Flag.MODIFY_TX_SQ = PAGE10_MEMORY.TX_SQUELCH_DISABLE;
	SW_Flag.MODIFY_RX_POLARITY_FLIP = PAGE10_MEMORY.RX_POLARITY_FLIP;
	SW_Flag.MODIFY_RX_DIS = PAGE10_MEMORY.RX_DISABLE;
	SW_Flag.MODIFY_RX_SQ = PAGE10_MEMORY.RX_SQUELCH_DISABLE;//v00.24 open

	//SW_Flag.SW_F0 = TX_SQ;
	
/**************Set Control default value to driver's map*****************/

	CTLE_Index(CTLE_SET);

	//Save default SI setting for Apsel code
	memcpy(SI_DEFAULT.ACTIVE_CONTROL, PAGE10_MEMORY.S0_APPLICATION_SELECT, 29);


	memcpy(PAGE11_MEMORY.ACTIVE_CONTROL, PAGE10_MEMORY.S0_APPLICATION_SELECT, 29);

	
	//CMIS4.0_190517, Get DataPath numbers, DataPath Groups and Groups data
	DataPath_Config();
	// [Linus] 記憶體相關，沒有mark的話，會跳到HardFault，待查
//#if ARISTA_ERROR_CODE_CFG == 1
//	//Error code status default = Success, U11h Byte 202-205
//	memset((uint8_t*)&PAGE11_MEMORY.CONFIG_ERROR[0], 0x11, 4);
//	memcpy((uint8_t*)&ERRORCODE_BUFFER[0], (uint8_t*)&PAGE11_MEMORY.CONFIG_ERROR[0], 4);
//#else
//	//Error code status default = No Status, U11h Byte 202-205
//	memset((uint8_t*)&PAGE11_MEMORY.CONFIG_ERROR[0], 0x00, 4);
//	memcpy((uint8_t*)&ERRORCODE_BUFFER[0], (uint8_t*)&PAGE11_MEMORY.CONFIG_ERROR[0], 4);
//#endif
	
	//G2 v00.11 add for report POR state
	DEBUG_MEMORY.POWERON_MODE = _get_reset_reason();
#if PCBA_Test_USE
	DEBUG_MEMORY.I2C_disable = 0x02; // LDD/TIA I2C default Skip
#endif
	/* Clear all reset flags */
	SET_BIT(RCC->RSR, RCC_RSR_RMVF);

	memset((uint8_t*)&MSA_FLAG, 0x00, sizeof(MSA_FLAG));
}

void configure_memory_map_cdb(void)
{
	uint32_t calChkSum, origChkSum;
	uint32_t memory_start_addr, memory_end_addr;
	uint32_t memory_addr;


	memory_start_addr = PROGRAM_MEM_START;	//0x08000
	memory_end_addr   = PROGRAM_MEM_END;	//0x3BFFF


	//Read Page F4 and copy into SRAM for Password
	memcpy((uint8_t*)&PASSWORD_PAGE, PASSWORD_PAGE_FACTORY_SETTING, sizeof(PASSWORD_PAGE));


	//計算 FW area CS from 0x8000 ~ 0x70000
	//calChkSum = CheckSumArithmatic_32t((uint8_t*)PROGRAM_MEM_START, (uint8_t*)PROGRAM_MEM_END);
	calChkSum = CheckSumArithmatic_32t((uint8_t*)memory_start_addr, (uint8_t*)memory_end_addr);	//v11.16 revise for re-cal the area A/B CS
	origChkSum = (_16bit_swap(DEBUG_MEMORY.MCheckSumApp) << 16) | _16bit_swap(DEBUG_MEMORY.LCheckSumApp);

	if(calChkSum != origChkSum)
	{
		//this is the lower CS (2 Byte) will show in GUI
		DEBUG_MEMORY.LCheckSumApp = calChkSum;
		DEBUG_MEMORY.LCheckSumApp = _16bit_swap(DEBUG_MEMORY.LCheckSumApp);

		DEBUG_MEMORY.MCheckSumApp = calChkSum >> 16;
		DEBUG_MEMORY.MCheckSumApp = _16bit_swap(DEBUG_MEMORY.MCheckSumApp);
		calChkSum = _32bit_swap(calChkSum);

	}

	//Read Flash Page 0xFA to SRAM Page 0xFA
	memcpy((uint8_t*)inner_INFO_Backup, FLASH_INNER_INFO_DEFAULT, sizeof(inner_INFO_Backup));


	//clean F0 SRAM
	//Read Page F0 from Flash and copy into SRAM as default
	memcpy((uint8_t*)IDENTIFY_PAGE, IDENTIFY_DEFAULTS, 64);
#if CDB_Function
	//page F0 module number
	memcpy((uint8_t*)&IDENTIFY_PAGE[0x40], (uint8_t*)file_info, strlen(file_info));
#endif

	//update latest FW Version
 	IDENTIFY_PAGE[0] = MSB_MSA_VERSION;//Version shouldn't save in the table.
 	IDENTIFY_PAGE[1] = LSB_MSA_VERSION;
 	IDENTIFY_PAGE[58] = MSB_INTERNAL_VERSION;
 	IDENTIFY_PAGE[59] = LSB_INTERNAL_VERSION;

	//update latest Version
	DATA_RECORD_CHECK(BOOT_INFO_FLASH);
	EEPROM_READ(CRC32_INFO_BOOTLOADER_VER, (uint8_t*)&IDENTIFY_PAGE[0x60], 2);

	*((uint16_t*)&IDENTIFY_PAGE[60]) = DEBUG_MEMORY.LCheckSumApp;

	//=====Page E8 byte 0x82 & 0xEA define Start.====
	//Read Page E8 and copy into SRAM for SRAM default
	memcpy(&FLASH_BUFFER[0][0], (uint8_t*)SRAM_PAGE_DEFAULTS, 128);
	//byte 0x82(FLASH_BUFFER[0][2])
//	LOWER_MEMORY.SOFTWARE_RESET 	= FLASH_BUFFER[0][2] & 0xE7;
	//byte 0xEA(FLASH_BUFFER[0][106])
	SW_Flag.I2C_M_STOP				= (FLASH_BUFFER[0][106] 	& BIT0) ? 0x07 : 0 ;//1 = En (default 0)
	DEBUG_MEMORY.I2C_disable		= (SW_Flag.I2C_M_STOP) ? 0x03 : 0x00;
	SW_Flag.VDM_Update_En			= !(FLASH_BUFFER[0][106] 	& BIT1);			//0 = En (default 0)
	SW_Flag.ARISTA_App_En			= FLASH_BUFFER[0][106] 		& BIT3;				//1 = En (default 0 for standard)
	SW_Flag.COB_DSP					= (FLASH_BUFFER[0][106] 	& BIT4) ? 1 : 0 ;	//1 = En (default 0)
/*******************************Factory table Init Start*********************************************/
	//Read Page E4 & E6 and copy into SRAM for CALIBRATION
	memcpy((uint8_t*)&CALIB_GB, (uint8_t*)CALIBRATIN_GLOBAL_DEFAULTS, sizeof(CALIB_GB));
	memcpy((uint8_t*)&CALIB_CH, (uint8_t*)CALIBRATIN_CHANNEL_DEFAULTS, sizeof(CALIB_CH));
	memcpy((uint8_t*)&CALIB_TXP, (uint8_t*)CALIBRATIN_TXP_DEFAULTS, sizeof(CALIB_TXP));


	// [Linus] DSP相關，後續再加
//	//Read Page E0 and copy into SRAM for CTLE
////	memcpy((uint8_t*)&TxEq_Page, TX_EQ_DEFAULTS, 128);
//	memcpy((uint8_t*)&RxPre_Page	,RX_PRE_DEFAULTS	,sizeof(RxPre_Page));
//	memcpy((uint8_t*)&RxAmp_Page	,RX_AMP_DEFAULTS	,sizeof(RxAmp_Page));
//	memcpy((uint8_t*)&RxPost_Page	,RX_POST_DEFAULTS	,sizeof(RxPost_Page));
//
//	memcpy((uint8_t*)&DSP_GLOBAL, DSP_GLOBAL_DEFAULTS, sizeof(DSP_GLOBAL_MAP));
//	memcpy((uint8_t*)&DSP_HOST_PRBS, DSP_HOST_PRBS_DEFAULTS, sizeof(DSP_PRBS_MAP));
//	memcpy((uint8_t*)&DSP_LINE_PRBS, DSP_LINE_PRBS_DEFAULTS, sizeof(DSP_PRBS_MAP));
//	for (uint8_t channel=0;channel<CHANNEL_NUM;channel++)
//	{
//		memcpy((uint8_t*)&DSP_HOST_TRX_CONFIG[channel], DSP_HOST_TRX_DEFAULTS[channel], sizeof(DSP_TRX_CONFIG_MAP));
//		memcpy((uint8_t*)&DSP_LINE_TRX_CONFIG[channel], DSP_LINE_TRX_DEFAULTS[channel], sizeof(DSP_TRX_CONFIG_MAP));
//	}
//	memset((uint8_t*)&DSP_LANE_STATUS, 0x00, sizeof(DSP_LANE_STATUS_MAP));
//	memset((uint8_t*)&DSP_CMIS_HISTOGRAM, 0x00, sizeof(DSP_CMIS_HISTOGRAM_MAP));
//	memset((uint8_t*)&DSP_FEC_MONITOR1, 0x00, sizeof(DSP_FEC_MONITOR_MAP_1));
//	memset((uint8_t*)&DSP_FEC_MONITOR2, 0x00, sizeof(DSP_FEC_MONITOR_MAP_2));
//	memset((uint8_t*)&DSP_BER, 0x00, sizeof(DSP_BER_MAP));
//
//	//True means default invert, it will used for polarity flip in MSA page.
//	SW_Flag.DEFAULT_TX_POLARITY	 = DSP_GLOBAL.polarity.hrx;
//	SW_Flag.DEFAULT_RX_POLARITY	 = DSP_GLOBAL.polarity.htx;
//	SW_Flag.DEFAULT_LTX_POLARITY = DSP_GLOBAL.polarity.ltx;
//	SW_Flag.DEFAULT_LRX_POLARITY = DSP_GLOBAL.polarity.lrx;

/*******************************Factory table Init end*********************************************/
	//把Default(Flash)區域的數值複製到SRAM
	//Page0-2
#ifndef _ExtEEPROM_
	DATA_RECORD_CHECK(PAGE00_TO_PAGE02);
	//Page3
	memory_addr = DATA_RECORD_CHECK(PAGE03);
	memcpy((uint8_t*)PAGE03_MEMORY	, 	(uint8_t*)memory_addr, 128);

#else
	memcpy((uint8_t*)PAGE03_MEMORY	, 	(uint8_t*)PAGE03_MEMORY_FACTORY_SETTING, 128);
#endif

	memcpy((uint8_t*)&ERRORCODE_BUFFER[0], (uint8_t*)&PAGE11_MEMORY.CONFIG_ERROR[0], 4);

}

#ifdef _ExtEEPROM_
void configure_memory_map_from_eeprom(void)
{
	uint8_t read_buffer[128] = {0};
	uint8_t Fail = 0;
	
	SW_Flag.EEPROM_EN = eeprom_enable_check();
	if(!SW_Flag.EEPROM_EN)
	{	
		SW_Flag.EEPROM_EN = eeprom_Recheck();//For bootloader v2.10.
	}
	
	
	if(SW_Flag.EEPROM_EN)
	{
		Fail = EEPROM_READ( CRC32_INFO_BOOTLOADER_VER, (uint8_t*)&read_buffer[0x60], 2 );
		if(!Fail)
		{			
			memcpy( (uint8_t*)&IDENTIFY_PAGE[0x60], &read_buffer[0x60], 2);
		}
		
		Fail = EEPROM_READ( PAGE00_EEPROM_DEFAULTS, read_buffer, 128);
		if(!Fail)
		{
			memcpy( (uint8_t*)PAGE00_MEMORY, &read_buffer, 128);
			LOWER_MEMORY.IDENTIFIER = PAGE00_MEMORY[0];
		}
		
		Fail = EEPROM_READ( PAGE01_EEPROM_DEFAULTS, read_buffer, 128);
		if(!Fail)
		{//byte 80-81 inactive FW version update in CDB init, so do not cover the value.
			memcpy( (uint8_t*)&PAGE01_MEMORY, &read_buffer, 128);
		}
		
		Fail = EEPROM_READ( PAGE02_EEPROM_DEFAULTS, read_buffer, 128);
		if(!Fail)
		{
			memcpy( (uint8_t*)&PAGE02_MEMORY, &read_buffer, 128);
		}
		
		Fail = EEPROM_READ( PAGE03_EEPROM_DEFAULTS, read_buffer, 128);
		if(!Fail)
		{
			memcpy( (uint8_t*)PAGE03_MEMORY, &read_buffer, 128);
		}
		
		Fail = EEPROM_READ( PAGE15_EEPROM_DEFAULTS, read_buffer, 128);
		if(!Fail)
		{
			memcpy( (uint8_t*)&PAGE15_MEMORY, &read_buffer, 128);
		}
		
	}
}

uint8_t eeprom_enable_check(void)
{
	uint8_t EEPROM_Chk_read[4] = {0};
	uint8_t length = strlen(EEPROM_Chk_key);


	EEPROM_READ( Bootloader_Chk_EEPROM, EEPROM_Chk_read, length);
	for (uint8_t key_index = 0 ; key_index < length ; key_index++)
	{
		//compare file info
		if (EEPROM_Chk_read[key_index] != EEPROM_Chk_key[key_index])
		{
			return false;
		}
	}
	return true;
}

uint8_t eeprom_Recheck(void)
{
	uint8_t EEPROM_Chk_read[4] = {0};
	uint8_t length = strlen(EEPROM_Chk_key);

	EEPROM_PAGE_WRITE(Bootloader_Chk_EEPROM, (uint8_t *)EEPROM_Chk_key, length);
	delay_ms(2);
	
	EEPROM_READ( Bootloader_Chk_EEPROM, EEPROM_Chk_read, length);
	for (uint8_t key_index = 0 ; key_index < length ; key_index++)
	{
		//compare file info
		if (EEPROM_Chk_read[key_index] != EEPROM_Chk_key[key_index])
		{
			return false;
		}
	}
	return true;
}

#endif

void DSP_init_cfg(void)
{
	// [Linus] DSP相關，後續再加
//	//DSP Load Configure from MCU by I2C
//	DSP_Initial();
//	delay_ms(1);
//	//Update Latest DSP FW/API Version
//	DSP_GET_FW_DOWNLOAD_STATUS();
//	delay_ms(1);
//	Loopback_Initial();
//	delay_ms(1);
//	PRBS_Initial();
//	delay_ms(1);
//#if VDM_Funtion
//	DSP_SET_DIAG_CMIS_SNR_LTP(true, ALL_HOST_SIDE);
//	delay_ms(20);
//	DSP_SET_DIAG_CMIS_SNR_LTP(true, ALL_MEDIA_SIDE);
//#endif
//	DSP_SET_Voltage();
}

//config TX W/ datapath and config LDD & DSP
void Init_Drivers(void)
{
	//Do not open Tx if Datapath is not ready
	SM_Reg.Tx_temp = 0x00;

	//Init TIA
	TIA_INIT();

	//Init LDD
//	LDD_SW_RST();
//	LDD_INIT();
//
//	if( (LOWER_MEMORY.SOFTWARE_RESET & BIT5) == BIT5)	//Bi5 = 1 = Pave , force TxP off
//	{
//		TxControl(~SM_Reg.Tx_temp);
//	}
//	else
//	{
//		TxControl(~SM_Reg.Tx_temp);
//		TX_ForceSQ(0x00);//Reset DSP squelch channel. 20230206. Eric.
//		TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );  //ask DSP do squelch
//	}
//
//	if(SW_Flag.COB_DSP)
//	{
//		//DSP Load Configure from MCU by I2C
//		DSP_init_cfg();
//	}
//
//	//Enable Rx Output with PAGE10 Register
//	RxOutput(ALL_CHANNEL, PAGE10_MEMORY.RX_DISABLE);
//
//	//Update Bias and Mod Currents for all channels based on TINDEX
//	for(uint8_t i=0; i<CHANNEL_NUM; i++)
//		UpdateBiasMod(i);


	//Update State to Debug Memory if not Manual Mode
	if((DEBUG_MEMORY.Now_State & MANUAL) != MANUAL)
	{
		DEBUG_MEMORY.Now_State &= 0xF0; //clear state, but remain the flag
		DEBUG_MEMORY.Now_State |= MODULE_READY_STATE;
	}

	resampleADC();

}

void Init_Drivers_for_CDB_RUN(void)
{
	// [Linus] DSP相關，後續再加
//	if( IDENTIFY_PAGE[0x75] != DSP_STATUS_READY)
//	{
//		//B8:b2 = 1 for CMIS 4.1 function
//
//		//v00.22.L add, force DSP FW version as all 0
//		IDENTIFY_PAGE[0x6B] = 0x00;
//		IDENTIFY_PAGE[0x6C] = 0x00;
//		IDENTIFY_PAGE[0x6D] = 0x00;
//		IDENTIFY_PAGE[0x6E] = 0x00;
//		IDENTIFY_PAGE[0x6F] = 0x00;
//		IDENTIFY_PAGE[0x70] = 0x00;
//		IDENTIFY_PAGE[0x71] = 0x00;
//		IDENTIFY_PAGE[0x72] = 0x00;
//		IDENTIFY_PAGE[0x73] = 0x00;
//	}
//	else
//	{
//		DSP_GET_FW_DOWNLOAD_STATUS();
//	}

	if(LOWER_MEMORY.STATUS[1] == MODULE_READY_STATE)
	{
		//Update Bias and Mod Currents for all channels based on TINDEX
		for(uint8_t i=0; i<8; i++)
			UpdateBiasMod(i);
	}


	CheckMask(LOWER_MEMORY.L_ModuleStateChange & BIT0, MODULE_STATE_CHANGE_INT, LOWER_MEMORY.M_ModuleStateChange & BIT0);

	resampleADC();
	
}

uint16_t __swap_bytes_uint16(uint16_t X)
{
	return ((X & 0XFF) << 8) | ((X & 0xFF00) >> 8);
}
int16_t __swap_bytes_int16(int16_t X)
{
	return ((X & 0XFF) << 8) | ((X & 0xFF00) >> 8);
}
uint32_t EndianConv_int(uint32_t a)
{
	union
	{
		uint32_t i;
		char c[4];
	} u, r;

	u.i = a;
	r.c[0] = u.c[3];
	r.c[1] = u.c[2];
	r.c[2] = u.c[1];
	r.c[3] = u.c[0];

	return r.i;
}


