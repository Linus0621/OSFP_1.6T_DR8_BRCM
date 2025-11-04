/*
 * App_CDB_CMD_OPT.h
 *
 * Created: 2018/12/26 14:12:02
 *  Author: ZhiWei_Yin
 *  Revise: 2019/07/17
 *  Author: Rick_Chen
 *
 */ 


#ifndef App_CDB_CMD_OPT_H_
#define App_CDB_CMD_OPT_H_
#include "App_CDB_CMD.h"
#include "APP_EEPROM.h"

#if CMIS4_1					//control from OptionFunction.h
	#define CDB_CMIS4_1	1	//0 = CMIS 4.0 
							//1 = CMIS 4.1	//for this CDB use
#else
	#define CDB_CMIS4_1	0	// force CDB in CMIS 4.0
#endif	//#if CMIS4_1


#define Ext_Flash 1		//1 = outer Flash for 400G_SR8_MPO_G2, CPO
						//0 = MCU Flash
#define Ext_EEPROM	_ExtEEPROM_		//1 = outer EEPROM 24LC16	//move to optional.c define
												//0 = MCU Flash


//reference to CMIS 4.0
#define LPL_SIZE 116
#define FLASH_ONE_PAGE_SIZE 8192
#define LPL_WRITE_SIZE 512

#define CALL_BACK_ADD_SIZE 4
#define Length_SIZE 2
#define PAGEA0_AF_SIZE 2048

#define FULL_RESET_MODE 	0x00
#define HITLESS_RESET_MODE 	0x01	//indicate this FW upgrade will not stop the traffic

#define COPY_DIR_AB 	0xAB
#define COPY_DIR_BA 	0xBA
#define NO_ERROR_COPY 	0x00
#define COPY_FAILED 	0x01

#define ERASED_IMAGEA_FLAG (0x01)
#define IMAGEA_COMMITTED (0x01<<1)
#define IMAGEA_RUNNING (0x01)

#define ERASED_IMAGEB_FLAG (0x01)
#define IMAGEB_COMMITTED (0x01<<1)
#define IMAGEB_RUNNING (0x01)

#define CMD_Normal		0x00
#define CMD_RUN			0x01
#define CMD_COMMIT		0x02

//file start address
#define FILE_START_ADD 0 //CMIS define address start from 0, reference from CMIS CDB flow chart 
#define VENDOR_DATA_SIZE 64

//MCU flash ADDRESS
#if Ext_Flash
	#if Ext_EEPROM
		#define CDB_Run_flag (BOOTLOADER_FLAG + 0xA0)//0x3A0
		#define CDB_Recently_Update_Area (BOOTLOADER_FLAG + 0xA1)
		#define CDB_CMD_CHECK_FLAG (BOOTLOADER_FLAG + 0xA2)
		#define CDB_FW_Run_Info_addr (BOOTLOADER_FLAG + 0xB0)//0x3B0
		#define CDB_DSP_Info_addr (BOOTLOADER_FLAG + 0xB9)//0x3B9
		#define CDB1_Bin_CRC_Info_addr (BOOTLOADER_FLAG + 0x80)//0x380
		#define CDB2_Bin_CRC_Info_addr (BOOTLOADER_FLAG + 0x90)//0x390
		#define CDB_DSP_Bin_CRC_Info_addr (BOOTLOADER_FLAG + 0xE0)//0x3E0
// 		#define CDB_TEMPERATURE_HISTOGRAM_DATA_addr (BOOTLOADER_FLAG + 0xE0)//0x3E0
	
	#else
		#define CDB_Run_flag 0x81FA030
		#define CDB_Recently_Update_Area 0x81FA031
		#define CDB_CMD_CHECK_FLAG 0x81FA032
		#define CDB_FW_Run_Info_addr 0x81FA040 //old = 0x5A80	//LUT 0X70000 - 16K
		#define CDB_DSP_Info_addr 0x81FA049
		#define CDB1_Bin_CRC_Info_addr 0x81FA000//old = 0x5A01	//LUT 0X70000 - 32K
		#define CDB2_Bin_CRC_Info_addr 0x81FA010//old = 0x5A0A	//LUT 0X70000 - 24K
		#define CDB_DSP_Bin_CRC_Info_addr 0x81FA020
//		#define CDB_TEMPERATURE_HISTOGRAM_DATA_addr 0x76000//0x3E0
	#endif

	#define FW_IMAGEA_ADDRESS 0x8100000
	#define FW_IMAGEB_ADDRESS 0X8174000
	
#else
	#define CDB_Run_flag 0x36000	//old = 0x5A00	//CDB_B last block
	//#define FW_STATUS_INFO 0x5A80
	#define CDB_FW_Run_Info_addr 0x26000 //old = 0x5A80 //CDB_A last block
	#define CDB_Run_Reset_Flag_addr (0x2001FFF0ul)	//absolute SRAM address	//old = 0x5AC0
	#define CDB_Run_Reset_Mode_Flag_addr (0x2001FFF8ul)	//absolute SRAM address	//for save tne Reset Mode from CMD_0109 B137
	#define CDB1_Bin_CRC_Info_addr 0x3E000 //old = 0x5A01
	#define CDB2_Bin_CRC_Info_addr 0x3C000 //old = 0x5A0A
	#define FW_IMAGEA_ADDRESS 0x18000	//inner Flash
	#define FW_IMAGEB_ADDRESS 0x28000	//inner Flash
#endif


#define FW_CRC32_ADD_BOOTLOADER  CRC32_INFO_IMAGEA_LENGTH//0x311

#define FW_RUN_INFO_size	 9
#define FW_CDB_RUN_INFO_size 5



#if !CDB_CMIS4_1	//CMIS 4.0
	#if Password_Change_En
		#define CMD_CODE_NUM 19+11		//2020.08.11 add copy command
	#else
		#define CMD_CODE_NUM 18+11		//2020.08.11 add copy command, //2021.03.29 remove password change function CMD 0002
	#endif
#else				//CMIS 4.1
	#if Password_Change_En
		#define CMD_CODE_NUM 18+11		//2020.08.11 add copy command , no CMD 0x0003
	#else
		#define CMD_CODE_NUM 17+11		//2020.08.11 add copy command , no CMD 0x0003 //2021.03.29 remove password change function CMD 0002
	#endif
#endif

extern struct CDB_CMD_B CDB_CMDS[CMD_CODE_NUM];



#define area_A 0x01
#define area_B 0x02


// flash address map, Copy from AOI-TW Bootloader.h v1.09  //v00.11 revise for Bootloadet Flag address shift
#if Ext_EEPROM
	#define BOOTLOADER_FLAG 			0x300
	#define CRC32_INFO 					(BOOTLOADER_FLAG + 0x10)//0x310
#else
	#define BOOTLOADER_FLAG				0x800A000  // (1  byte)	//for Bootloader use, if 0, stay in bootlaoder
	#define CRC32_INFO					0x800B000  // (21 bytes)
#endif
//Bootloader info start in 0x7A00 for SAMD51 Version with 2M EEPROM IS25LP016D

#define CRC32_INFO_IMAGE_ACTIVE			CRC32_INFO			// Active Flash, 1=A, 2=B
#define CRC32_INFO_IMAGEA_LENGTH		CRC32_INFO + 0x01	// ImageA_Length
#define CRC32_INFO_IMAGEA_CRC			CRC32_INFO + 0x05	// ImageA_CRC
#define CRC32_INFO_IMAGEA_CS			CRC32_INFO + 0x09	// CS of Byte 1-8
#define CRC32_INFO_IMAGEB_LENGTH		CRC32_INFO + 0x0A	// ImageB_Length
#define CRC32_INFO_IMAGEB_CRC			CRC32_INFO + 0x0E	// ImageB_CRC
#define CRC32_INFO_IMAGEB_CS			CRC32_INFO + 0x12	// CS of Byte 10-17

#define CRC32_INFO_ACTIVE_VER			CRC32_INFO + 0x39	// Active image version 
#define CRC32_INFO_BOOTLOADER_VER		CRC32_INFO + 0x3D	// Bootloader_Ver, 2 Byte

//Module information
#define Moudule_Number_Info             CRC32_INFO + 0x3F  // Module Number String, 32 Bytes
//#define Moudule_BOOT_EMPTY_3F35			0x7A35  // ( 1 bytes)	//Reserved	//no use

//Compare Table-1/2
#define BOOTLOADER_TABLE_FLAG           (CRC32_INFO + 0x13)//0x323  // 1 byte	,1=need check cs, 0=Skip
#define TABLE1_INFO                     (CRC32_INFO + 0x14)//0x324			//  (9 bytes)


#define TABLE1_INFO_LENGTH              TABLE1_INFO + 0	//		0-3 = Table1 Length
#define TABLE1_INFO_CRC                 TABLE1_INFO + 4	//		4-7 = Table1 CRC
#define TABLE1_INFO_CS                  TABLE1_INFO + 8	//		8   = Table1 8Byte CS
#define TABLE2_INFO                     TABLE1_INFO + 9 //  (9 bytes)
#define TABLE2_INFO_LENGTH              TABLE2_INFO + 0	//		0-3 = Table2 Length
#define TABLE2_INFO_CRC                 TABLE2_INFO + 4	//		4-7 = Table2 CRC
#define TABLE2_INFO_CS                  TABLE2_INFO + 8	//		8   = Table2 8Byte CS




#define BOOTLOADER_START_ADDRESS		0x8000000
#define BOOTLOADER_END_ADDRESS			0x800BFFF // 48K
//#define FLASH1_START_ADDRESS			0x04000
//#define FLASH1_END_ADDRESS			0x1FFFF // 112K
//#define FLASH2_START_ADDRESS			0x24000
//#define FLASH2_END_ADDRESS			0x3FFFF // 112K
// H563 CDB A,CDB B Adderss 0x8100000, 0x81740000
#if Ext_Flash
//	#define CDB_A_START_ADDRESS				0x000000	//Flash		0K
//	#define CDB_A_END_ADDRESS				0x07FFFF	//			512K
//	#define CDB_B_START_ADDRESS				0x080000	//Flash		1632K
//	#define CDB_B_END_ADDRESS				0x0FFFFF	//			1632K+416K-1
//
	#define DSP_FW1_START_ADDRESS			0x000000	//Flash		   0K
	#define DSP_FW1_END_ADDRESS				0x097FFF	//Flash		   0K+608K-1
	#define DSP_FW2_START_ADDRESS			0x098000	//Flash		 608K
	#define DSP_FW2_END_ADDRESS				0x12FFFF	//Flash		 608K+608K-1
#else
	#define CDB_A_START_ADDRESS				0x18000
	#define CDB_A_END_ADDRESS				0x27FFF // 64K
	#define CDB_B_START_ADDRESS				0x28000
	#define CDB_B_END_ADDRESS				0x37FFF // 64K
#endif	//#if Outer_Flash

	#define CDB_A_START_ADDRESS				0x8100000	//Flash		0K
	#define CDB_A_END_ADDRESS				0x8173FFF	//			464K
	#define CDB_B_START_ADDRESS				0x8174000	//Flash		928K
	#define CDB_B_END_ADDRESS				0x81E7FFF	//			928K+416K-1

#define TABLE_START_ADDRESS				0x81F6000
#define TABLE_END_ADDRESS				0x81FFFFF //40K


#define APP_FLASH_SIZE					(CDB_A_END_ADDRESS - CDB_A_START_ADDRESS + 1)

#define CMD_STEP_START				    0
//#define CMD_STEP_ERASE                  1 //Cisco request start from 0101h. 20230911.
#define CMD_STEP_WRITE                  1
#define CMD_STEP_READ                   2
#define CMD_STEP_COMPLETE               3

void CDB_Function_init(void);
void CDB_PW_backup(void);
void CDB_PW_recovery(void);
extern const  char *live_update_key; 	//v00.10 add for CDB_Live_update
extern const  char *file_info;



#endif /* APP_CDB_CMD_OPT_H_ */
