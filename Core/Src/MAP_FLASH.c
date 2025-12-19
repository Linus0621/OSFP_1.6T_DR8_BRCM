/*
 * MAP_FLASH.c
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */
#include "main.h"
#include "OptionFunction.h"


//const uint8_t CUSTOMIZABLE_PAGE[4][128]		__attribute__ ((section(".FLASH_CUSTOMIZABLE_PAGE1"))) = //page customizable
//{
//		[0][0x00 ... 0x7F] = 0xFF,
//		[1][0x00 ... 0x7F] = 0xFF,
//		[2][0x00 ... 0x7F] = 0xFF,
//		[3][0x00 ... 0x7F] = 0xFF
//};

const uint8_t IDENTIFY_DEFAULTS[128] __attribute__((section(".FLASH_IDENTIFY"))) =	//page 0xF0
{
		MSB_MSA_VERSION,LSB_MSA_VERSION,			// MSA version      2byte
		0x19,										// Identifier       1byte
		'O','S','F','P','S','R','8',				// COMPLIANCE CODES 7byte
		'S','T','3','2','H','5','6','3',			// MCU              8byte
		'M','A','L','D','-','3','9','4','3','5',	// LDD              10byte
		'M','A','T','A','-','3','9','5','3','4',	// TIA              10byte
		'B','R','C','M','8','5','8','1','4',' ',	// DSP			   20byte
		' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',

		MSB_INTERNAL_VERSION,
		LSB_INTERNAL_VERSION,						// Internal version 2byte
		0x00,0x00,									// FW CheckSum      2byte
		0x00,0x00,									// Password define  2byte

		//26byte module info
		'O','S','F','P','-','8','0','0','G','-','S','R','8','-','B','R','C','M',' ',' ',' ',' ',' ',' ',' ',' ',	//For PCBA2.0

		[0x5A ... 0x5F] = 0x00,						//Module information 32byte

		0x00,0x00,									// Bootloader ver   2byte	//0x60 - 0x61
		' ',' ',' ',' ',' ',' ',' ',' ',' ',		// API ver		   9byte	//0x62 - 0x6A
		' ',' ',' ',' ',' ',' ',' ',' ',' ',		// DPS FW ver	   9byte	//0x6B - 0x73
		0x00,0x00,									// DSP mode		   2byte	//0x74 - 0x75
};

const uint8_t BIAS[8][128] __attribute__((section(".FLASH_BIAS"))) =	//page 0xC0 -0xC7 //v11.16 revise BIAS = 180
{
	//v00.24a revise 180/180/190, and after 102 C, set same value with 102C
	//v01.22 EE-Eric Wang request to set default value like below
	//BIAS[0]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF

	},
	//BIAS[1]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[2]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[3]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[4]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[5]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[6]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	},
	//BIAS[7]
	{
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x80~0x8F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0x90~0x9F
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xA0~0xAF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xB0~0xBF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xC0~0xCF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xD0~0xDF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xE0~0xEF
		65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,65,	//0xF0~0xFF
	}
};


const uint8_t MOD[8][128] __attribute__((section(".FLASH_MOD"))) =	//page 0xC8 - 0xCF
{
	//v01.22 EE-Eric Wang request to set default value like below
	//MOD[0]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF

	},
	//MOD[1]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[2]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[3]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[4]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[5]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[6]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	},
	//MOD[7]
	{
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x80~0x8F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0x90~0x9F
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xA0~0xAF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xB0~0xBF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xC0~0xCF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xD0~0xDF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xE0~0xEF
		125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,125,	//0xF0~0xFF
	}

};


// Calibration_Global
const uint8_t CALIBRATIN_GLOBAL_DEFAULTS[128] __attribute__((section(".FLASH_CALIB_GB"))) =		//page 0xE4
{
	//v01.01 EE-Hank request to set default value like below
	//Voltage__0x80-0x93
	//MCU 3.3V
	0x02,0xBC,      //int16_t MCU_VCC_OFFSET;            //Address 0x80-81
	0x01,           //uint8_t MCU_VCC_SCALEM;            //Address 0x82
	0x00,           //uint8_t MCU_VCC_SCALED;            //Address 0x83
	//TRX 3.3V
	0x00,0x00,      //int16_t TRX_VCC_OFFSET;            //Address 0x84-85
	0x01,	 	    //uint8_t TRX_VCC_SCALEM;            //Address 0x86
	0x00,		    //uint8_t TRX_VCC_SCALED;            //Address 0x87
	//3.875V
	0x00,0x00,      //int16_t VDD_OFFSET;                //Address 0x88-89
	0x01,           //uint8_t VDD_SCALEM;                //Address 0x8A
	0x00,	        //uint8_t VDD_SCALED;                //Address 0x8B

	//1.6V
	0x00,0x00,      //int16_t TX_VCCL_OFFSET;            //Address 0x8C-8D
	0x01,           //uint8_t TX_VCCL_SCALEM;            //Address 0x8E
	0x00,           //uint8_t TX_VCCL_SCALED;            //Address 0x8F

	//1.6V
	0x00,0x00,      //int16_t RX_VCCL_OFFSET;            //Address 0x90-91
	0x01,           //uint8_t RX_VCCL_SCALEM;            //Address 0x92
	0x00,           //uint8_t RX_VCCL_SCALED;            //Address 0x93


	//Temp__0x94-0xA7
	//TempSelect bit[0] => 0 for Thermistor, 1 for Internal Temp
	//TempSelect bit[1] => 0 for one slope, 1 for three slope
	#if Ext_Thermistor_USE	//from External Thermistor
		#if POWER_STATUS == ONLY_POWERON_DRV
			0x03,			//uint8_t TempSelect;	//if COB FW, force use internal MCU Temp, casue vsoruce 0v94 not turn on
		#else
			0x02,			//uint8_t TempSelect;	//Ext Thermistor
		#endif
	#else					//from Internal MCU Temperature
	0x03,           //uint8_t TempSelect;                //Address 0x94	// = 1 slope + Internal MCU Temperature
	#endif	//Ext_Thermistor_USE

	//3T point		//These 3 temp. are used by BIAS & MOD LUT
	0x10,           //int8_t LowTemp;					//Address 0x95	// =16C	//G2 v00.17 revise
	0x3A,           //int8_t NormalTemp;				//Address 0x96	// =58C
	0x50,           //int8_t HighTemp;					//Address 0x97	// =80C

	//3T Slope
	0xF8,0x9A,      //int16_t TEMP_OFFSET1;				//Address 0x98-99	//Low Temp
	0x35,           //uint8_t TEMP_SCALE1M;				//Address 0x9A
	0x06,           //uint8_t TEMP_SCALE1D;				//Address 0x9B
	0xF2,0x80,      //int16_t TEMP_OFFSET2;				//Address 0x9C-9D	// Offset = 0	//v11.18 fro PCB V3.0
	0x01,           //uint8_t TEMP_SCALE2M;				//Address 0x9E		// M      = 1	//v11.18
	0x00,           //uint8_t TEMP_SCALE2D;				//Address 0x9F		// D      = 0
	0x15,0x9A,      //int16_t TEMP_OFFSET3;				//Address 0xA0-A1	//High Temp
	0x11,           //uint8_t TEMP_SCALE3M;				//Address 0xA2
	0x05,           //uint8_t TEMP_SCALE3D;				//Address 0xA3

	0x23,0x00,      //int16_t NegativeThreshold;		//Address 0xA4-A5	//0x16 = 22C	//for GUI cal the 3T Slope transfer point
	0x4B,0x00,      //int16_t UpperThreshold;			//Address 0xA6-A7	//0x35 = 53C	//給GUI 計�?轉�?點使??


	//Rx LOS__0xA8-C8
	//uint16_t  LOSAssert[8];				//Address 0xA8-B7
	0x00,0x2D,  //ch1	// 0x003C = 60		//v00.34 revise 20210616
	0x00,0x2D,	//ch2
	0x00,0x2D,	//ch3
	0x00,0x2D,	//ch4
	0x00,0x2D,	//ch5
	0x00,0x2D,	//ch6
	0x00,0x2D,	//ch7
	0x00,0x2D,	//ch8

	//uint16_t  LOSDeAssert[8];				//Address 0xB8-C7
	0x00,0x4B,  //ch1	//0x0078 = 120		//v01.26 revise
	0x00,0x4B,	//ch2
	0x00,0x4B,	//ch3
	0x00,0x4B,	//ch4
	0x00,0x4B,	//ch5
	0x00,0x4B,	//ch6
	0x00,0x4B,	//ch7
	0x00,0x4B,	//ch8	//0x0078 = 120 for v2.1 PCBA
	//0x00,0xA0,	//ch8	//0X00A0 = 160 only for v2.0 PCBA

	//LOSSelect => 0 Read From Device (Default), LOSSelect => 1 Compare ADC Result
#if FW_RXLOS	//1 = FW judge RxLos
	0x01,			//uint8_t LOSSelect;	//Address 0xC8
#else			//0 = DSP judge RxLos
	0x00,           //uint8_t LOSSelect;	//Address 0xC8
#endif

	//tag__0xC9
	0x1A,			//uint8_t tag;			//Address 0xC9

	//Reservede_0xCA-CB
	0x00,0x00,		//uint16_t RSVD_0xCA	//Address 0xCA	//Reserved

	//Initmode__0xCC-D3
	0xFF,0xFF,0xFF,0xFF,	//uint32_t InitMode_PIN;			 //Address 0xCC~0xCF
	0x00,0x00,0x00,0x00,	//uint32_t InitMode_PIN_Threshould;  //Address 0xD0~0xD3

	//PMIC Control__0xD4-DB  //due to the FBDIV = 2.0V , so the unit is 0.002v / Step	                                                                   // 7nm
	0xCC,0x01,		//uint16_t PMIC_0p62V;	    //Address 0xD4-D5	0x0050 = 0.65V	//20240703 EE-Eric request modify.
	0x81,0x01,		//uint16_t PMIC_0p63V;		//Address 0xD6-D7	0x0052 = 0.66v	//20240703 EE-Eric request modify.
	0x84,0x03,		//uint16_t PMIC_1P05V;		//Address 0xD8-D9	0x00A5 = 1.075v	//20231201 EE-Eric request modify.
	0x00,0x00,		//uint16_t RSVD;			//Address 0xDA-DB	0x03CF = 1.95v

	//DAC__0xDA-DD  , for control TIA OA Voltage
	//vref = 2.5v with 12bit DAC
	0x00,0x00,		//uint16_t AmpCtrl_1;				//Address 0xDC-DD	//DAC 0x851 * 2.5v / 4095 => 1.3v
	0x00,0x00,		//uint16_t AmpCtrl_2;               //Address 0xDE-DF	//DAC 0x851 * 2.5v / 4095 => 1.3v

	//Reserved below 0xDE-FF
	0x90, 0x7B, 0x00, 0x00, //BOD33_SET					//Address 0xE0-E3
	0x3D, 0xB8, 			//R_current_ICC1			//Address 0xE4-E5	//?�阻?�設??0.5K -> 15.8K
	0xF3, 0xF3, 0xF3, 0xF3, //PMIC_CGF[4]				//Address 0xE6-E9
	0x29, 0x04, 			//R_current_ICC2			//Address 0xEA-EB	//?�阻?�設??0.5K -> 15.8K ->10.5K
	//3T point		//These 3 temp. are used by NEW VGA LUT
	0x0C,           //int8_t LowTemp;					//Address 0x95	// =16C
	0x3A,           //int8_t NormalTemp;				//Address 0x96	// =58C
	0x58,           //int8_t HighTemp;					//Address 0x97	// =80C
	//3T point		//These 3 temp. are used by Tx Eq LUT
	0x10,           //int8_t LowTemp;					//Address 0x98	// =16C
	0x3A,           //int8_t NormalTemp;				//Address 0x99	// =58C
	0x50,           //int8_t HighTemp;					//Address 0x9A	// =80C
	[0x72 ... 0x7F] = 0x00,

};
// Calibration_Channel
const uint8_t CALIBRATIN_CHANNEL_DEFAULTS[128] __attribute__((section(".FLASH_CALIB_CH"))) = //page 0xE6
{
	/************************TX CALIB***************************/
	//v01.01 EE-Hank request to set default value like below
	//uint32_t TXP_OFFSET[8];       //Address 0x80-9F
	0x00,0x00,0x1F,0x40,    //ch1
	0x00,0x00,0x1F,0x40,	//ch2
	0x00,0x00,0x1F,0x40,	//ch3
	0x00,0x00,0x1F,0x40,	//ch4
	0x00,0x00,0x1F,0x40,	//ch5
	0x00,0x00,0x1F,0x40,	//ch6
	0x00,0x00,0x1F,0x40,	//ch7
	0x00,0x00,0x1F,0x40,	//ch8

	//int8_t   TXP_SCALEM[8];           //Address 0xA0-A7
	0xEB,           //ch1	//v1.11 revise default
	0xEB,	        //ch2
	0xEB,	        //ch3
	0xEB,	        //ch4
	0xEB,	        //ch5
	0xEB,	        //ch6
	0xEB,	        //ch7
	0xEB,	        //ch8

	//uint8_t TXP_SCALED[8];           //Address 0xA8-AF
	0x06,           //ch1	//v1.11 revise default
	0x06,	        //ch2
	0x06,	        //ch3
	0x06,	        //ch4
	0x06,	        //ch5
	0x06,	        //ch6
	0x06,	        //ch7
	0x06,	        //ch8
	/************************TX CALIB***************************/

	/***********************BIAS CALIB**************************/
	//int16_t BMON_OFFSET[8];             //Address 0xB0-BF
	0x00,0x00,      //ch1
	0x00,0x00,      //ch2
	0x00,0x00,      //ch3
	0x00,0x00,      //ch4
	0x00,0x00,      //ch5
	0x00,0x00,      //ch6
	0x00,0x00,      //ch7
	0x00,0x00,      //ch8

	//uint8_t BMON_SCALEM[8];          //Address 0xC0-C7
	0x01,           //ch1
	0x01,	        //ch2
	0x01,	        //ch3
	0x01,	        //ch4
	0x01,	        //ch5
	0x01,	        //ch6
	0x01,	        //ch7
	0x01,	        //ch8

	//uint8_t BMON_SCALED[8];          //Address 0xC8-CF
	0x00,           //ch1
	0x00,	        //ch2
	0x00,	        //ch3
	0x00,	        //ch4
	0x00,	        //ch5
	0x00,	        //ch6
	0x00,	        //ch7
	0x00,	        //ch8
	/***********************BIAS CALIB**************************/

	/************************RX CALIB***************************/
	//int16_t RX_OFFSET[8];				//Address 0xD0-DF
	0x00,0x32,      //ch1
	0x00,0x32,      //ch2
	0x00,0x32,      //ch3
	0x00,0x32,      //ch4
	0x00,0x32,      //ch5
	0x00,0x32,      //ch6
	0x00,0x32,      //ch7
	0x00,0x32,      //ch8

	//uint8_t RX_SCALEM[8];				//Address 0xE0-E7
	0x35,           //ch1
	0x35,	        //ch2
	0x35,	        //ch3
	0x35,	        //ch4
	0x35,	        //ch5
	0x35,	        //ch6
	0x35,	        //ch7
	0x35,	        //ch8

	//uint8_t RX_SCALED[8];				//Address 0xE8-EF
	0x02,           //ch1
	0x02,	        //ch2
	0x02,	        //ch3
	0x02,	        //ch4
	0x02,	        //ch5
	0x02,	        //ch6
	0x02,	        //ch7
	0x02,	        //ch8
	/************************RX CALIB***************************/

	[0x70 ... 0x7F] = 0x00,

};
const uint8_t CALIBRATIN_TXP_DEFAULTS[128] __attribute__((section(".FLASH_CALIB_TXP"))) =	//page 0xE7
{
	/******************* TXP LOW TEMP. Slope *******************/
	//v01.01 EE-Hank request to set default value like below
	//uint32_t TXP_LOW_OFFSET[8];       //Address 0x80-9F
	0x00,0x00,0x00,0x00,    //ch1
	0x00,0x00,0x00,0x00,	//ch2
	0x00,0x00,0x00,0x00,	//ch3
	0x00,0x00,0x00,0x00,	//ch4
	0x00,0x00,0x00,0x00,	//ch5
	0x00,0x00,0x00,0x00,	//ch6
	0x00,0x00,0x00,0x00,	//ch7
	0x00,0x00,0x00,0x00,	//ch8

	//int8_t   TXP_LOW_SCALEM[8];           //Address 0xA0-A7
	0x00,           //ch1
	0x00,	        //ch2
	0x00,	        //ch3
	0x00,	        //ch4
	0x00,	        //ch5
	0x00,	        //ch6
	0x00,	        //ch7
	0x00,	        //ch8

	//uint8_t TXP_LOW_SCALED[8];           //Address 0xA8-AF
	0x00,           //ch1
	0x00,	        //ch2
	0x00,	        //ch3
	0x00,	        //ch4
	0x00,	        //ch5
	0x00,	        //ch6
	0x00,	        //ch7
	0x00,	        //ch8
	/******************* TXP LOW TEMP. Slope *******************/

	/******************* TXP HIGH TEMP. Slope ******************/
	//uint32_t TXP_HIGH_OFFSET[8];       //Address 0xB0-CF
	0x00,0x00,0x00,0x00,    //ch1
	0x00,0x00,0x00,0x00,	//ch2
	0x00,0x00,0x00,0x00,	//ch3
	0x00,0x00,0x00,0x00,	//ch4
	0x00,0x00,0x00,0x00,	//ch5
	0x00,0x00,0x00,0x00,	//ch6
	0x00,0x00,0x00,0x00,	//ch7
	0x00,0x00,0x00,0x00,	//ch8

	//int8_t   TXP_HIGH_SCALEM[8];           //Address 0xD0-D7
	0x00,           //ch1
	0x00,	        //ch2
	0x00,	        //ch3
	0x00,	        //ch4
	0x00,	        //ch5
	0x00,	        //ch6
	0x00,	        //ch7
	0x00,	        //ch8

	//uint8_t TXP_HIGH_SCALED[8];           //Address 0xD8-DF
	0x00,           //ch1
	0x00,	        //ch2
	0x00,	        //ch3
	0x00,	        //ch4
	0x00,	        //ch5
	0x00,	        //ch6
	0x00,	        //ch7
	0x00,	        //ch8
	/******************* TXP HIGH TEMP. Slope ******************/

	0x16,0x00,      //int16_t NegativeThreshold;            //Address 0xE0-E1
	0x35,0x00,      //int16_t UpperThreshold;               //Address 0xE2-E3

	0x00,           //uint8_t TXPSelect;                	//Address 0xE4
	0x00,			//uint8_t	 RSVD_E5_EF[11];
	0x00,0x00,
	0x00,0x00,
	0x00,0x00,
	0x00,0x00,
	0x00,0x00,
	0x39,			//uint8_t TXP_CNST_SCALEM[8];
	0x39,
	0x39,
	0x39,
	0x39,
	0x39,
	0x39,
	0x39,
	0x04,			//uint8_t TXP_CNST_SCALED[8];
	0x04,
	0x04,
	0x04,
	0x04,
	0x04,
	0x04,
	0x04,

};

// SRAM_Page
const uint8_t SRAM_PAGE_DEFAULTS[128] __attribute__((section(".FLASH_SRAM_PAGE"))) =	//page 0xE8
{
/***********************LOWER MEMORY**************************/
		REFER_MSA_VER,           //uint8_t VERSION_ID;           //Address 0x80    <-> 0x01	//MSA Version
		0x04,                    //uint8_t STATUS[0];            //Address 0x81    <-> 0x02	//Flat memory /I2C Speed = 1MHz

		//CMIS4.0_190515, Adding Default LowPwr bit = 1; 0x00->0x40, 0x20->0x60
#if CUSTOMER == ARISTA

		0x40,					//uint8_t SOFTWARE_RESET;       //Address 0x82    <-> 0x1A	//OMA v1.14 add for ARISTA ASK for OMA , ARISTA V21

#elif POWER_STATUS == ONLY_POWERON_DRV

		0x40,					//uint8_t SOFTWARE_RESET;       //Address 0x82    <-> 0x1A	//COB FW need force Tx_on = OMA

#else	//default setting

	#if DEFAULT_TX_SQ_PAVE
			0x60,                    //uint8_t SOFTWARE_RESET;       //Address 0x82    <-> 0x1A	//Pave
	#else
			0x40,                    //uint8_t SOFTWARE_RESET;       //Address 0x82    <-> 0x1A	//OMA
	#endif

#endif

		0x00,0x00,0x00,0x00,     //uint8_t RSVD3[4];             //Address 0x83-86 <-> 0x1B-1E

		0x00,                    //uint8_t M_ModuleStateChange;  //Address 0x87    <-> 0x1F
		0x00,                    //uint8_t M_VCC_TEMP;           //Address 0x88    <-> 0x20
		0x00,0x00,               //uint8_t M_AUX[2];             //Address 0x89-8A <-> 0x21-22
		0x00,0x00,               //uint8_t RSVD4[2];             //Address 0x8B-8C <-> 0x23-24


#if CUSTOMER == ARISTA		//v11.20 Arista
	#if (MODULE_TYPE == AOC)
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		0x04,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;//Address 0x8D <-> 0x55

		0x11,0x03,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[0][];//Address 0x8E-91 <-> 0x56-59
		0xFF,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[1][];//Address 0x92-95 <-> 0x5A-5D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[2][];//Address 0x96-99 <-> 0x5E-61
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[3][];//Address 0x9A-9D <-> 0x62-65
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[4][];//Address 0x9E-A1 <-> 0x66-69
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[5][];//Address 0xA2-A5 <-> 0x6A-6D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[6][];//Address 0xA6-A9 <-> 0x6E-71
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[7][];//Address 0xAA-AD <-> 0x72-75
		//Apsel code 2 is NRZ: 0000 0010	//v1.14 ARISTA for NRZ with 25G
		//Apsel code 3 is NRZ: 0000 0100	//v11.30 ARISTA for NRZ with 10G
		0x06,                //uint8_t AppRate[0];                 //Address 0xAE    <-> 0x56-75	//v1.14 arista for NRZ
		0x00,                //uint8_t AppRate[1];                 //Address 0xAF    <-> 0xDF-FA

	#else	//MPO  //ARISTA //DEFAULT MPO //2020.01.15 revise for Arista EEORIN v40 (excel with Rev_034)
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		0x01,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;//Address 0x8D <-> 0x55

		0x11,0x10,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[0][];//Address 0x8E-91 <-> 0x56-59
		0x0B,0x09,0x44,0x11, //uint8_t MODULE_HOST_MEDIA_CODE[1][];//Address 0x92-95 <-> 0x5A-5D
		0x06,0x04,0x44,0x11, //uint8_t MODULE_HOST_MEDIA_CODE[2][];//Address 0x96-99 <-> 0x5E-61
		0x0F,0x0E,0x44,0x11, //uint8_t MODULE_HOST_MEDIA_CODE[3][];//Address 0x9A-9D <-> 0x62-65
		0xFF,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[4][];//Address 0x9E-A1 <-> 0x66-69
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[5][];//Address 0xA2-A5 <-> 0x6A-6D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[6][];//Address 0xA6-A9 <-> 0x6E-71
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[7][];//Address 0xAA-AD <-> 0x72-75
		//Apsel code 2 is NRZ: 0000 0010	//v1.14 ARISTA for NRZ with 25G
		//Apsel code 3 is NRZ: 0000 0100	//v11.30 ARISTA for NRZ with 10G
		0x06,                //uint8_t AppRate[0];                 //Address 0xAE    <-> 0x56-75	//v1.14 arista for NRZ
		0x00,                //uint8_t AppRate[1];                 //Address 0xAF    <-> 0xDF-FA
	#endif
#elif CUSTOMER == ZTE	 //default setting /
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		//2021.05.12 v00.32 revise for separate ZTE AOC/MPO
	#if (MODULE_TYPE == AOC)//?��?ZTE Spec V1.6
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		0x04,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;//Address 0x8D <-> 0x55

		0x11,0x03,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[0][];//Address 0x8E-91 <-> 0x56-59
		0xFF,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[1][];//Address 0x92-95 <-> 0x5A-5D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[2][];//Address 0x96-99 <-> 0x5E-61
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[3][];//Address 0x9A-9D <-> 0x62-65
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[4][];//Address 0x9E-A1 <-> 0x66-69
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[5][];//Address 0xA2-A5 <-> 0x6A-6D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[6][];//Address 0xA6-A9 <-> 0x6E-71
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[7][];//Address 0xAA-AD <-> 0x72-75
		//Apsel code 2 is NRZ: 0000 0010	//v1.14 ARISTA for NRZ with 25G
		//Apsel code 3 is NRZ: 0000 0100	//v11.30 ARISTA for NRZ with 10G
		0x00,                //uint8_t AppRate[0];                 //Address 0xAE    <-> 0x56-75	//v1.14 arista for NRZ
		0x00,                //uint8_t AppRate[1];                 //Address 0xAF    <-> 0xDF-FA
	#else //?��?ZTE Spec V1.5
		//MPO
		0x01,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;//Address 0x8D <-> 0x55

		0x11,0x10,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[0][];//Address 0x8E-91 <-> 0x56-59
		0xFF,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[1][];//Address 0x92-95 <-> 0x5A-5D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[2][];//Address 0x96-99 <-> 0x5E-61
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[3][];//Address 0x9A-9D <-> 0x62-65
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[4][];//Address 0x9E-A1 <-> 0x66-69
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[5][];//Address 0xA2-A5 <-> 0x6A-6D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[6][];//Address 0xA6-A9 <-> 0x6E-71
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[7][];//Address 0xAA-AD <-> 0x72-75

		0x00,                //uint8_t AppRate[0];                 //Address 0xAE    <-> 0x56-75
		0x00,                //uint8_t AppRate[1];                 //Address 0xAF    <-> 0xDF-FA
	#endif
#else
	#if (MODULE_TYPE == AOC)
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		0x04,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;//Address 0x8D <-> 0x55

		0x52,0x03,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[0][];//Address 0x8E-91 <-> 0x56-59
		0xFF,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[1][];//Address 0x92-95 <-> 0x5A-5D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[2][];//Address 0x96-99 <-> 0x5E-61
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[3][];//Address 0x9A-9D <-> 0x62-65
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[4][];//Address 0x9E-A1 <-> 0x66-69
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[5][];//Address 0xA2-A5 <-> 0x6A-6D
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[6][];//Address 0xA6-A9 <-> 0x6E-71
		0x00,0x00,0x00,0x00, //uint8_t MODULE_HOST_MEDIA_CODE[7][];//Address 0xAA-AD <-> 0x72-75
		//Apsel code 2 is NRZ: 0000 0010	//v1.14 ARISTA for NRZ with 25G
		//Apsel code 3 is NRZ: 0000 0100	//v11.30 ARISTA for NRZ with 10G
		0x00,                //uint8_t AppRate[0];                 //Address 0xAE    <-> 0x56-75	//v1.14 arista for NRZ
		0x00,                //uint8_t AppRate[1];                 //Address 0xAF    <-> 0xDF-FA

	#else	//MPO
		//uint8_t MODULE_HOST_MEDIA_CODE[8][4];//Address 0xCA-E9
		0x01,                    //uint8_t MODULE_TYPE_ADVERTISING_CODE;	//Address 0x8D <-> 0x55 //0x01:Optical Interface MMF
		//======APP1========================================================//
		//8x100G 															//
		//Host:100GAUI-1-L C2M (Annex 120G);Media:100GBASE-SR1 (Clause 167) //
		//==================================================================//
		0x4C,0x0D,0x11,0xFF, //uint8_t MODULE_HOST_MEDIA_CODE[0][];			//Address 0x8E-91 <-> 0x56-59

		//======APP2========================================================//
		//8x100G 															//
		//Host:100GAUI-1-S C2M (Annex 120G);Media:100GBASE-SR1 (Clause 167) //
		//==================================================================//
		0x4B,0x0D,0x11,0xFF, //uint8_t MODULE_HOST_MEDIA_CODE[0][];			/Address 0x92-95 <-> 0x5A-5D

		//======APP3========================================================//
		//IB NDR (InfiniBand)												//
		//2x400G															//
		//Host:IB NDR;Media:400GBASE-SR4 (Clause 167)	         			//
		//==================================================================//
		0x32,0x11,0x44,0x11, //uint8_t MODULE_HOST_MEDIA_CODE[1][];			//Address 0x96-99 <-> 0x5E-61

		//======APP4========================================================//
		//IB NDR (InfiniBand)												//
		//4x200G															//
		//Host:IB NDR;Media:200GBASE-SR2 (Clause 167)	         			//
		//==================================================================//
		0x32,0x1B,0x22,0x55, //uint8_t MODULE_HOST_MEDIA_CODE[1][];			//Address 0x9A-9D <-> 0x62-65

		//======APP5========================================================//
		//8*100G 															//
		//Host:IB;Media:100GBASE-SR1 (Clause 167)							//
		//==================================================================//
		0x32,0x0D,0x11,0xFF, //uint8_t MODULE_HOST_MEDIA_CODE[3][];			//Address 0xAA-AD <-> 0x72-75

		//======APP6========================================================//
		//1x800G 															//
		//Host:800G L C2M (placeholder);Media:800GBASE-SR8 (Placeholder)	//
		//==================================================================//
		0x52,0x12,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[2][];			//Address 0x9E-A1 <-> 0x66-69

		//======APP7========================================================//
		//1x800G 															//
		//Host:800G S C2M (placeholder);Media:800GBASE-SR8 (Placeholder)	//
		//==================================================================//
		0x51,0x12,0x88,0x01, //uint8_t MODULE_HOST_MEDIA_CODE[2][];			//Address 0xA2-A5 <-> 0x6A-6D

		//======APP8========================================================//
		//2x400G 															//
		//Host:400GAUI-4-L C2M (Annex 120G);Media:400GBASE-SR4 (Clause 167)	//
		//==================================================================//
		0x50,0x11,0x44,0x11, //uint8_t MODULE_HOST_MEDIA_CODE[2][];

		0x00,                //uint8_t AppRate[0];                 			//Address 0xAE    <-> 0x56-75
		0x00,                //uint8_t AppRate[1];                 			//Address 0xAF    <-> 0xDF-FA
	#endif
#endif
/***********************LOWER MEMORY**************************/


/*************************Page10h*****************************/
		0x00,                    //uint8_t TX_POLARITY_FLIP;            //Address 0xB0    <-> 0x81
		0x00,                    //uint8_t TX_DISABLE;         			//Address 0xB1    <-> 0x82

		0x00,                    //uint8_t TX_SQUELCH_DISABLE;          //Address 0xB2    <-> 0x83

		0x00,                    //uint8_t TX_FORCE_SQUELCH;            //Address 0xB3    <-> 0x84
		0x00,                    //uint8_t RSVD;                        //Address 0xB4    <-> 0x85
		0x00,                    //uint8_t TX_EQ_ADAPTION_FREEZE;       //Address 0xB5    <-> 0x86
		0x00,0x00,               //uint8_t TX_EQ_ADAPTION_STORE[2];     //Address 0xB6-B7 <-> 0x87-88

		0x00,                    //uint8_t RX_POLARITY_FLIP;            //Address 0xB8    <-> 0x89
		0x00,                    //uint8_t RX_DISABLE;                  //Address 0xB9    <-> 0x8A
		0x00,                    //uint8_t RX_SQUELCH_DISABLE;          //Address 0xBA    <-> 0x8B

		0x00,0x00,0x00,          //uint8_t RSVD1[3];                    //Address 0xBB-BD <-> 0x8C-8E

		0x00,                    //Set0 Explicit;                       //Address 0xBE    <-> 0x91-98

		0x00,                    //uint8_t M_LANE_STATE_CHANGE;         //Address 0xBF    <-> 0xD5
		0x00,                    //uint8_t M_TX_FAULT;                  //Address 0xC0    <-> 0xD6
		0x00,                    //uint8_t M_TX_LOS;                    //Address 0xC1    <-> 0xD7
		0x00,                    //uint8_t M_TX_CDRLOL;                 //Address 0xC2    <-> 0xD8
		0x00,                    //uint8_t M_TX_ADAPTIVE_EQ_FAULT;      //Address 0xC3    <-> 0xD9

		0x00,                    //uint8_t M_TX_POWER_H_ALARM;          //Address 0xC4    <-> 0xDA
		0x00,                    //uint8_t M_TX_POWER_L_ALARM;          //Address 0xC5    <-> 0xDB
		0x00,                    //uint8_t M_TX_POWER_H_WARN;           //Address 0xC6    <-> 0xDC
		0x00,                    //uint8_t M_TX_POWER_L_WARN;           //Address 0xC7    <-> 0xDD

		0x00,                    //uint8_t M_TX_BIAS_H_ALARM;           //Address 0xC8    <-> 0xDE
		0x00,                    //uint8_t M_TX_BIAS_L_ALARM;           //Address 0xC9    <-> 0xDF
		0x00,                    //uint8_t M_TX_BIAS_H_WARN;            //Address 0xCA    <-> 0xE0
		0x00,                    //uint8_t M_TX_BIAS_L_WARN;            //Address 0xCB    <-> 0xE1

		0x00,                    //uint8_t M_RX_LOS;                    //Address 0xCC    <-> 0xE2
		0x00,                    //uint8_t M_RX_CDRLOL;                 //Address 0xCD    <-> 0xE3

		0x00,                    //uint8_t M_RX_POWER_H_ALARM;          //Address 0xCE    <-> 0xE4
		0x00,                    //uint8_t M_RX_POWER_L_ALARM;          //Address 0xCF    <-> 0xE5
		0x00,                    //uint8_t M_RX_POWER_H_WARN;           //Address 0xD0    <-> 0xE6
		0x00,                    //uint8_t M_RX_POWER_L_WARN;           //Address 0xD1    <-> 0xE7


		//uint8_t RSVD4[24];     //ten byte per line                    //Address 0xD2-E9 <-> 0xE8-FF
		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//10
		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//20
		0x00,0x00,0x00,0x00,                              //24

		#if POWER_STATUS == ONLY_POWERON_DRV
						0x50,	//combo use							//Address 0xEA
								//bit 0 = SW_Flag.DSP_show_debug_info	, 1 = En (default 0)
								//bit 1 = SW_Flag.VDM_Update_En			, 0 = En (default 0)
								//bit 2 = SW_Flag.ZTE_App_En			, 1 = En (default 0)
								//bit 3 = SW_Flag.ARISTA_App_En			, 1 = En (1 for Arista)
								//bit 4 = COB_DSP_En					, 1 = En (default 1)
								//bit 6 = DSP_Operation_mode_load_from_Flash_En, 1 = En (1 = for COB select DSP mode from Flash)
								//bit 7 = DataPathCheckPostponed_En		, 0 = En (default 0)
		#elif CUSTOMER == ARISTA
						0x18,	//combo use							//Address 0xEA
								//bit 0 = SW_Flag.DSP_show_debug_info	, 1 = En (default 0)
								//bit 1 = SW_Flag.VDM_Update_En			, 0 = En (default 0)
								//bit 2 = SW_Flag.ZTE_App_En			, 1 = En (default 0)
								//bit 3 = SW_Flag.ARISTA_App_En			, 1 = En (1 for Arista)		<---1
								//bit 4 = COB_DSP_En					, 1 = En (default 1)
								//bit 7 = DataPathCheckPostponed_En		, 0 = En (default 0)
		#elif CUSTOMER == ZTE	//for ZTE, i2c_stretch = DISABL , Gray / DSP preocder control control Enable
						0x10,	//combo use							//Address 0xEA
								//bit 0 = SW_Flag.DSP_show_debug_info	, 1 = En (default 0)
								//bit 1 = SW_Flag.VDM_Update_En			, 0 = En (default 0)
								//bit 2 = ZTE_App_En					, 1 = En (1 for ZTE)		<---1
								//bit 3 = SW_Flag.ARISTA_App_En			, 1 = En (default 0 for standard)
								//bit 4 = COB_DSP_En					, 1 = En (default 1)
								//bit 7 = DataPathCheckPostponed_En		, 0 = En (default 0)
		#else //default setting
						0xF0,	//combo use							//Address 0xEA
								//bit 0 = SW_Flag.I2C_M_STOP			, 0 = En (default 0)
								//bit 1 = SW_Flag.VDM_Update_En			, 0 = En (default 0)
								//bit 2 = MxL_DSP_BOOT_FROM set			, 1 = boot from Host (default 1) ; 0:DSP boot from flash
								//bit 3 = SW_Flag.ARISTA_App_En			, 1 = En (default 0 for standard)
								//bit 4 = COB_DSP_En					, 1 = En (default 1)
								//bit 5 = Power P5V_TIA set				, 1 = En (default 1)
								//bit 6 = MxL ORX_SNR threshold set     , 0 = 18dB (default 0) ; 1:15.8db
								//bit 7 = MxL DVS Ctrl Function set		, 0 = En (default 0)
		#endif

/*************************Page10h*****************************/


/*************************Page11h*****************************/
		0x00,0x00,0x00,0x00,0x00,//uint8_t RSVD3[5];                     //Address 0xEB-EF <-> 0xEB-EF


		//uint8_t HOST_LANE_MAPPING[8];                                  //Address 0xF0-F7 <-> 0xF0-F7
		0x11,0x22,0x33,0x44,
		0x55,0x66,0x77,0x88,

		//uint8_t MODULE_LANE_MAPPING[8];                                //Address 0xF8-FF <-> 0xF8-FF
		0x11,0x22,0x33,0x44,
		0x55,0x66,0x77,0x88
/*************************Page11h*****************************/
};

const uint8_t PASSWORD_PAGE_FACTORY_SETTING[128] __attribute__((section(".FLASH_PASSWORD"))) =	//page 0xF4
{
/***********************Password Enable***************************/
	0x41,               //uint8_t PWD_EN;                    //Address 0x80
	0x00,0x00,0x00,     //uint8_t RSV1[3];                   //Address 0x81-83
/***********************Password Enable***************************/

/**************************Password*******************************/
	0x00,0x00,0x10,0x11,//uint8_t hostPassword[4];           //Address 0x84-87	//host Pawwrod //refer CMIS4.0 8.2.10 Password Entry and change

	0x01,0x11,0x11,0x11,//uint8_t user1Password[4];          //Address 0x88-8B
	0x02,0x22,0x22,0x22,//uint8_t user2Password[4];          //Address 0x8C-8F
	0x03,0x33,0x33,0x33,//uint8_t user3Password[4];          //Address 0x90-93
	0x04,0x44,0x44,0x44,//uint8_t user4Password[4];          //Address 0x94-97
	0x05,0x55,0x55,0x55,//uint8_t user5Password[4];          //Address 0x98-9B
	0xC1,0x4D,0x41,0x5A,//uint8_t user6Password[4];          //Address 0x9C-9F	//AWS Password //v1.15 check
/**************************Password*******************************/
	//uint8_t RSV2[86];     Address 0xA0-F5     //ten byte per line
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//4
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//5
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//6
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//7
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//8
	0x00,0x00,0x00,0x00,0x00,0x00,
/*************************Access Area******************************/
	//password Permission default
	0x38,               //uint8_t user6AccessArea;           //Address 0xF6
	0x00,               //uint8_t user5AccessArea;           //Address 0xF7
	0x00,               //uint8_t user4AccessArea;           //Address 0xF8
	0x00,               //uint8_t user3AccessArea;           //Address 0xF9
	0x00,               //uint8_t user2AccessArea;           //Address 0xFA
	0x00,               //uint8_t user1AccessArea;           //Address 0xFB

	0x38,               //uint8_t hostAccessArea;            //Address 0xFC
/*************************Access Area******************************/
	0x87,               //uint8_t checkSum;                  //Address 0xFD


	0x00,0x00           //uint8_t RSV3[2];                   //Address 0xFE-FF


};

const uint8_t FLASH_INNER_INFO_DEFAULT[128]__attribute__ ((section(".FLASH_INNER_INFO_BACKUP"))) = 	//page 0xFA	//v00.13 add
{
	[0x00 ... 0x6F] = 0xFF,
	[0x70 ... 0x7F] = 0x00
};

const uint8_t LDD_DEFAULT[2][128] __attribute__((section(".FLASH_LDD"))) =	//page 0xB2
{
	{//LDD1
		0x00,//	uint8_t RESET;							//Address 0x80 => Register address : 0x02
		0x00,//	uint8_t I2C_Config;						//Address 0x81 => Register address : 0x03
		0x08,//	uint8_t Driver_Measurement;				//Address 0x82 => Register address : 0x1B
		0x06,//	uint8_t ADC_Config0;					//Address 0x83 => Register address : 0x00
		0x00,//	uint8_t ADC_Config1;					//Address 0x84 => Register address : 0x01

		//CH1
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00 Address 0x85
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10	Address 0x90
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH2
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH3
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH4
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18

		//Read-Only default
		//CH1
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH2
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH3
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH4
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F

		[0x5D ... 0x6F] = 0,
		//V1.22 EE-Eric Wang Request Bias?�Mod?�Gain Enable for Default setting	(mail:RE: About OSFP 800G SR8 MxL FW Hex Release. 20231212)
		0xFF,//uint8_t BiasModLutUse;					//Address 0xF0 BIAS LUT table select    Ch1~Ch8
		0xFF,//uint8_t GainLutUse;						//Address 0xF1 GAIN LUT table select	Ch1~Ch8
		0xFF,//uint8_t TxEq_LutUse;						//Address 0xF2 TxEq LUT table select    Ch1~Ch8
		[0x73 ... 0x7F] = 0
	},
	{//LDD2
		0x00,//	uint8_t RESET;							//Address 0x80 => Register address : 0x02
		0x00,//	uint8_t I2C_Config;						//Address 0x81 => Register address : 0x03
		0x08,//	uint8_t Driver_Measurement;				//Address 0x82 => Register address : 0x1B
		0x06,//	uint8_t ADC_Config0;					//Address 0x83 => Register address : 0x00
		0x00,//	uint8_t ADC_Config1;					//Address 0x84 => Register address : 0x01

		//CH5
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH6
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH7
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18
		//CH8
		0x00,//uint8_t 	CHANNEL_POWERDOWN;				//Register address : 0x00
		0x0F,//uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
		0x00,//uint8_t 	VGA1_Gain_Change;				//Register address : 0x02
		0x00,//uint8_t	VGA1_Bandwidth;					//Register address : 0x03
		0x19,//uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
		0x00,//uint8_t	VGA2_Gain_Change;				//Register address : 0x05
		0x00,//uint8_t	VGA2_Bandwidth;					//Register address : 0x06
		0x03,//uint8_t	Input_Differential_Termination; //Register address : 0x07
		0x00,//uint8_t	VGA_DCD_VCM;					//Register address : 0x08
		0x03,//uint8_t	LOS_Config;						//Register address : 0x09
		0x01,//uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
		0x20,//uint8_t	RVCSEL;							//Register address : 0x10
		0x50,//uint8_t	IBIAS;							//Register address : 0x11
		0x00,//uint8_t	IBURNIN;						//Register address : 0x12
		0x7D,//uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
		0x10,//uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
		0x01,//uint8_t	EQ_Range;						//Register address : 0x16
		0x00,//uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
		0x00,//uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18

		//Read-Only default
		//CH1
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH2
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH3
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F
		//CH4
		0x00,//uint8_t	LOS_OUT;						//Register address : 0x0C
		0x21,//uint8_t 	DRIVER_FAULT_ALARM;				//Register address : 0x0E
		0x00,//uint8_t	DRIVER_FAULT_CLEAR;				//Register address : 0x0F

		[0x5D ... 0x7F] = 0,
	}
};

const uint8_t TXEQ_LUT_DEFAULT[8][128] __attribute__((section(".FLASH_LDD_TXEQ_LUT"))) =
{
	{//CH1
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH2
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH3
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH4
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH5
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH6
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH7
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
	{//CH8
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x80~0x8F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0x90~0x9F
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//0xA0~0xAF
		0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,3,					//0xB0~0xBF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xC0~0xCF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xD0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3, 					//0xE0~0xDF
		3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,					//0xF0~0xFF
	},
};

//#if NEW_GAIN_LUT
//v01.22 EE-Eric Wang request to set default value like below
	const uint8_t VGA1_LUT_DEFAULT[8][128] __attribute__((section(".FLASH_LDD_GAIN1_LUT"))) =	//page 0xB0
	{
		{//CH1
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH2
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH3
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH4
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH5
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH6
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH7
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH8
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
	};

	const uint8_t VGA2_LUT_DEFAULT[8][128] __attribute__((section(".FLASH_LDD_GAIN2_LUT"))) =	//page 0xB0
	{
		{//CH1
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH2
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH3
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH4
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH5
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH6
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH7
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
		{//CH8
		//	 0	1  2  3  4  5  6  7  8  9  A  B  C	D  E  F
			32,31,31,31,31,30,30,30,30,30,29,29,29,29,28,28,	//0x80~0x8F
			28,28,27,27,27,27,26,26,26,26,25,25,25,25,25,24,	//0x90~0x9F
			24,24,24,23,23,23,23,22,22,22,22,21,21,21,21,20,	//0xA0~0xAF
			20,20,20,19,19,19,19,18,18,18,18,17,17,17,16,16,	//0xB0~0xBF
			16,16,15,15,15,15,14,14,14,13,13,13,13,12,12,12,	//0xC0~0xCF
			12,11,11,11,10,10,10,10, 9, 9, 9, 9, 8, 8, 8, 7,	//0xD0~0xDF
			 7, 7, 7, 6, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 3, 3,	//0xE0~0xEF
			 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,	//0xF0~0xFF
		},
	};
//#else
//	const uint8_t VGA_LUT_DEFAULT[2][128] __attribute__((section(".FLASH_LDD_GAIN_LUT"))) =	//page 0xB0/0xB1
//	{
//		{	//LDD1
//			0xF6, 	//-10C					//int8_t Temperature[11];	//0x80-0x8A
//			0x00,	//0C
//			0x0A,	//10C
//			0x14,	//20C
//			0x1E,	//30C
//			0x28,	//40C
//			0x32,	//50C
//			0x3C,	//60C
//			0x46,	//70C
//			0x50,	//80C
//			0x5A,	//90c
//
//			0x00,0x00,0x00,0x00,0x00,		//uint8_t RSVD				//0x8B-0x8F
//
//			0x00,							//uint8_t	LUT_EN			//0x90
//			0x0B,							//uint8_t	Temp_point		//0x91
//
//			0x00,0x00,
//			0x00,0x00,0x00,0x00,
//			0x00,0x00,0x00,0x00,
//			0x00,0x00,0x00,0x00,				//uint8_t RSVD						//0x92-0x9F
//
//			//VGA1
//			0x13,0x12,0x11,0x10,				//uint8_t CH1-VGA1_LUT[0][12]	//0xA0-0xAB
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH2-VGA1_LUT[0][12]	//0xAC-0xB7
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH3-VGA1_LUT[0][12]	//0xB8-0xC3
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH4-VGA1_LUT[0][12]	//0xC4-0xCF
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			//VGA2
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH1-VGA2_LUT[0][12]	//0xD0-0xDB
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH2-VGA2_LUT[0][12]	//0xDC-0xE7
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH3-VGA2_LUT[0][12]	//0xE8-0xF3
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH4-VGA2_LUT[0][12]	//0xF4-0xFF
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//		},
//		{	//LDD2
//			0xF6, 	//-10C					//int8_t Temperature[11];	//0x80-0x8A
//			0x00,	//0C
//			0x0A,	//10C
//			0x14,	//20C
//			0x1E,	//30C
//			0x28,	//40C
//			0x32,	//50C
//			0x3C,	//60C
//			0x46,	//70C
//			0x50,	//80C
//			0x5A,	//90c
//
//			0x00,0x00,0x00,0x00,0x00,		//uint8_t RSVD				//0x8B-0x8F
//
//			0x00,							//uint8_t	LUT_EN			//0x90
//			0x0B,							//uint8_t	Temp_point		//0x91
//
//			0x00,0x00,
//			0x00,0x00,0x00,0x00,
//			0x00,0x00,0x00,0x00,
//			0x00,0x00,0x00,0x00,				//uint8_t RSVD						//0x92-0x9F
//
//			//VGA1
//			0x13,0x12,0x11,0x10,				//uint8_t CH5-VGA1_LUT[0][12]	//0xA0-0xAB
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH6-VGA1_LUT[0][12]	//0xAC-0xB7
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH7-VGA1_LUT[0][12]	//0xB8-0xC3
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			0x13,0x12,0x11,0x10,				//uint8_t CH8-VGA1_LUT[0][12]	//0xC4-0xCF
//			0x0F,0x0E,0x0D,0x0C,
//			0x0B,0x0A,0x09,0x00,
//
//			//VGA2
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH5-VGA2_LUT[0][12]	//0xD0-0xDB
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH6-VGA2_LUT[0][12]	//0xDC-0xE7
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH7-VGA2_LUT[0][12]	//0xE8-0xF3
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//
//			0x1D,0x1C,0x1B,0x1A,				//uint8_t CH8-VGA2_LUT[0][12]	//0xF4-0xFF
//			0x19,0x18,0x17,0x16,
//			0x15,0x14,0x13,0x00,
//		}
//	};
////#endif


const uint8_t TIA_DEFAULT[2][128] __attribute__((section(".FLASH_TIA"))) =	//page 0xB4
{
	{//TIA1
		//Global Page
		0x6C,//uint8_t	CHIPID;				//Address 0x80 => Register address : 00h / 0x00
		0x00,//uint8_t	REVID;				//Address 0x81 => Register address : 00h / 0x01
		0x00,//uint8_t	RESET; 				//Address 0x82 => Register address : 00h / 0x02
		0x00,//uint8_t	PIN_MODE;			//Address 0x83 => Register address : 00h / 0x03
		0x00,//uint8_t	SOFT_PIN;			//Address 0x84 => Register address : 00h / 0x04
		0x00,//uint8_t	DEVICE_ID_CODE;		//Address 0x85 => Register address : 00h / 0x50
		0x03,//uint8_t	DEVICE_ID_MODE;		//Address 0x86 => Register address : 00h / 0x51
		0x16,//uint8_t	DEVICE_ID_VALUE;	//Address 0x87 => Register address : 00h / 0x52
		0x00,//uint8_t	PAGE_SELECTION;		//Address 0x88 => Register address : 00h / 0xFF
		//OTP REGISTERS
		0x00,//uint8_t	OTP2;				//Address 0x89 => Register address : 01h / 0x02
		0x00,//uint8_t	OTP3;				//Address 0x8A => Register address : 01h / 0x03
		0x00,//uint8_t	OTP4;				//Address 0x8B => Register address : 01h / 0x04
		0x00,//uint8_t	OTP5;				//Address 0x8C => Register address : 01h / 0x05
		0x00,//uint8_t	OTP6;				//Address 0x8D => Register address : 01h / 0x06
		//DDMI REGISTERS
		0x00,//uint8_t	DDMI10;				//Address 0x8E => Register address : 11h / 0x1A
		0x20,//uint8_t	TEMP_SENS;			//Address 0x8F => Register address : 11h / 0x23
		0x00,//uint8_t	DDMI_OUT_0H;		//Address 0x90 => Register address : 11h / 0x40
		0x00,//uint8_t	DDMI_OUT_1H;		//Address 0x91 => Register address : 11h / 0x41
		0x00,//uint8_t	DDMI_OUT_8H;		//Address 0x92 => Register address : 11h / 0x48
		0x00,//uint8_t	DDMI_OUT_9H;		//Address 0x93 => Register address : 11h / 0x49
		0x00,//uint8_t	DDMI_OUT_10H;		//Address 0x94 => Register address : 11h / 0x60
		0x00,//uint8_t	DDMI_OUT_11H;		//Address 0x95 => Register address : 11h / 0x61
		0x00,//uint8_t	DDMI_OUT_12H;		//Address 0x96 => Register address : 11h / 0x62
		0x00,//uint8_t	DDMI_OUT_13H;		//Address 0x97 => Register address : 11h / 0x63
		0x00,//uint8_t	DDMI_OUT_14H;		//Address 0x98 => Register address : 11h / 0x64
		0x00,//uint8_t	DDMI_OUT_15H;		//Address 0x99 => Register address : 11h / 0x65
		0x00,//uint8_t	DDMI_OUT_16H;		//Address 0x9A => Register address : 11h / 0x66
		0x00,//uint8_t	DDMI_OUT_17H;		//Address 0x9B => Register address : 11h / 0x67
		0x00,//uint8_t	DDMI_OUT_18H;		//Address 0x9C => Register address : 11h / 0x68
		0x00,//uint8_t	DDMI_OUT_19H;		//Address 0x9D => Register address : 11h / 0x69
		//All Channel Setting
		0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
		0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
		0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
		0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
		0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
		0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
		0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
		0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
		0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
		0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
		0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
		0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
		0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
		0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
		0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
		0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
		0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
		0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
		0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
		//Channel 1 Setting
		0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
		0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
		0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
		0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
		0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
		0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
		0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
		0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
		0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
		0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
		0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
		0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
		0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
		0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
		0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
		0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
		0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
		0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
		0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
		//Channel 2 Setting
		0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
		0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
		0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
		0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
		0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
		0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
		0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
		0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
		0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
		0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
		0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
		0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
		0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
		0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
		0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
		0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
		0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
		0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
		0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
		//Channel 3 Setting
		0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
		0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
		0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
		0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
		0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
		0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
		0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
		0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
		0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
		0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
		0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
		0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
		0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
		0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
		0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
		0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
		0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
		0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
		0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
		//Channel 4 Setting
		0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
		0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
		0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
		0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
		0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
		0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
		0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
		0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
		0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
		0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
		0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
		0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
		0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
		0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
		0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
		0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
		0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
		0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
		0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
		//Reserved
		0x00,//uint8_t	Reserved_1;			//Address 0xFD
		0x00,//uint8_t	Reserved_2;			//Address 0xFE
		0x00,//uint8_t	Reserved_3;			//Address 0xFF
	},
	{//TIA2
			//Global Page
			0x6C,//uint8_t	CHIPID;				//Address 0x80 => Register address : 00h / 0x00
			0x00,//uint8_t	REVID;				//Address 0x81 => Register address : 00h / 0x01
			0x00,//uint8_t	RESET; 				//Address 0x82 => Register address : 00h / 0x02
			0x00,//uint8_t	PIN_MODE;			//Address 0x83 => Register address : 00h / 0x03
			0x00,//uint8_t	SOFT_PIN;			//Address 0x84 => Register address : 00h / 0x04
			0x00,//uint8_t	DEVICE_ID_CODE;		//Address 0x85 => Register address : 00h / 0x50
			0x03,//uint8_t	DEVICE_ID_MODE;		//Address 0x86 => Register address : 00h / 0x51
			0x16,//uint8_t	DEVICE_ID_VALUE;	//Address 0x87 => Register address : 00h / 0x52
			0x00,//uint8_t	PAGE_SELECTION;		//Address 0x88 => Register address : 00h / 0xFF
			//OTP REGISTERS
			0x00,//uint8_t	OTP2;				//Address 0x89 => Register address : 01h / 0x02
			0x00,//uint8_t	OTP3;				//Address 0x8A => Register address : 01h / 0x03
			0x00,//uint8_t	OTP4;				//Address 0x8B => Register address : 01h / 0x04
			0x00,//uint8_t	OTP5;				//Address 0x8C => Register address : 01h / 0x05
			0x00,//uint8_t	OTP6;				//Address 0x8D => Register address : 01h / 0x06
			//DDMI REGISTERS
			0x00,//uint8_t	DDMI10;				//Address 0x8E => Register address : 11h / 0x1A
			0x20,//uint8_t	TEMP_SENS;			//Address 0x8F => Register address : 11h / 0x23
			0x00,//uint8_t	DDMI_OUT_0H;		//Address 0x90 => Register address : 11h / 0x40
			0x00,//uint8_t	DDMI_OUT_1H;		//Address 0x91 => Register address : 11h / 0x41
			0x00,//uint8_t	DDMI_OUT_8H;		//Address 0x92 => Register address : 11h / 0x48
			0x00,//uint8_t	DDMI_OUT_9H;		//Address 0x93 => Register address : 11h / 0x49
			0x00,//uint8_t	DDMI_OUT_10H;		//Address 0x94 => Register address : 11h / 0x60
			0x00,//uint8_t	DDMI_OUT_11H;		//Address 0x95 => Register address : 11h / 0x61
			0x00,//uint8_t	DDMI_OUT_12H;		//Address 0x96 => Register address : 11h / 0x62
			0x00,//uint8_t	DDMI_OUT_13H;		//Address 0x97 => Register address : 11h / 0x63
			0x00,//uint8_t	DDMI_OUT_14H;		//Address 0x98 => Register address : 11h / 0x64
			0x00,//uint8_t	DDMI_OUT_15H;		//Address 0x99 => Register address : 11h / 0x65
			0x00,//uint8_t	DDMI_OUT_16H;		//Address 0x9A => Register address : 11h / 0x66
			0x00,//uint8_t	DDMI_OUT_17H;		//Address 0x9B => Register address : 11h / 0x67
			0x00,//uint8_t	DDMI_OUT_18H;		//Address 0x9C => Register address : 11h / 0x68
			0x00,//uint8_t	DDMI_OUT_19H;		//Address 0x9D => Register address : 11h / 0x69
			//All Channel Setting
			0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
			0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
			0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
			0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
			0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
			0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
			0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
			0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
			0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
			0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
			0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
			0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
			0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
			0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
			0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
			0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
			0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
			0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
			0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
			//Channel 1 Setting
			0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
			0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
			0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
			0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
			0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
			0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
			0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
			0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
			0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
			0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
			0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
			0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
			0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
			0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
			0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
			0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
			0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
			0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
			0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
			//Channel 2 Setting
			0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
			0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
			0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
			0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
			0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
			0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
			0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
			0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
			0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
			0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
			0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
			0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
			0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
			0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
			0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
			0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
			0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
			0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
			0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
			//Channel 3 Setting
			0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
			0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
			0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
			0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
			0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
			0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
			0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
			0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
			0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
			0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
			0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
			0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
			0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
			0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
			0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
			0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
			0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
			0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
			0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
			//Channel 4 Setting
			0x00,//uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
			0x07,//uint8_t REFERENCE_SWING;			//Register address : 0x02
			0x00,//uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
			0x00,//uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
			0x88,//uint8_t LOS_THRESH_HYST;			//Register address : 0x19
			0x0D,//uint8_t LOS_THRESH;				//Register address : 0x1A
			0x00,//uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
			0x00,//uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
			0x35,//uint8_t AGC_FILTER_0;			//Register address : 0x92
			0x00,//uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
			0x7E,//uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
			0x00,//uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
			0x35,//uint8_t DCD_FILTER_0;			//Register address : 0xB2
			0x00,//uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
			0x00,//uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
			0x00,//uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
			0x25,//uint8_t BIAS_FILTER_0;			//Register address : 0xD2
			0x00,//uint8_t BIAS_AVERAGED_UP_DN;		//Register address : 0xE6
			0x10,//uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
			//Reserved
			0x00,//uint8_t	Reserved_1;			//Address 0xFD
			0x00,//uint8_t	Reserved_2;			//Address 0xFE
			0x00,//uint8_t	Reserved_3;			//Address 0xFF
	}
};


// CTLE

//const uint8_t TX_EQ_DEFAULTS[128] __attribute__((section(".FLASH_TXEQ"))) = {0};//page 0xE0
const uint8_t TX_EQ_DEFAULTS[128] __attribute__((section(".FLASH_TXEQ"))) =	//page 0xE0
{
/****************************Tx EQ*********************************/	//v1.10 //page_0xE0
		//uint16_t TxEQU_Compare_Level[16];   //Address 0x80-9F
		//uint16_t TxEQU_Compare_Level[16];   //Address 0x80-9F
		0x00,0x00,				//index 0
		0x00,0x00,				//index 1
		0x00,0x00,				//index 2
		0x00,0x00,				//index 3
		0x00,0x00,				//index 4
		0x00,0x00,				//index 5
		0x00,0x00,				//index 6
		0x00,0x00,				//index 7
		0x00,0x00,				//index 8
		0x00,0x00,				//index 9
		0x00,0x00,				//index10
		0x00,0x00,				//index11
		0x00,0x00,				//index12
		0x00,0x00,				//index13
		0x00,0x00,				//index14
		0x00,0x00,				//index15

		//uint16_t TxEQU_Level[16];           //Address 0xA0-BF
		0x0D,0x03,				//index 0
		0x0C,0x03,				//index 1
		0x0B,0x03,				//index 2
		0x0A,0x03,				//index 3
		0x09,0x03,				//index 4
		0x08,0x03,				//index 5
		0x05,0x03,				//index 6
		0x03,0x03,				//index 7
		0x02,0x03,				//index 8
		0x01,0x03,				//index 9
		0x00,0x00,				//index10
		0x00,0x00,				//index11
		0x00,0x00,				//index12
		0x00,0x00,				//index13
		0x00,0x00,				//index14
		0x00,0x00,				//index15

		//uint8_t  TxEQ_Implement;            //Address 0xC0
		0x0B,
/****************************Tx EQ*********************************/
};

const uint8_t RX_PRE_DEFAULTS[128] __attribute__((section(".FLASH_RXPRE"))) =	//page 0xE1
{
	/************************Rx EQ Pre-tap****************************/	//v1.14 //page_0xE1
	//int16_t Rx_Pre_Compare_Level[16];    //Address 0x80-9F
	0x00,0x00,				//index 0	0
	0xFD,0xFF,				//index 1	-3
	0xF9,0xFF,				//index 2	-7
	0xF4,0xFF,				//index 3	-12
	0xEF,0xFF,				//index 4	-17
	0xEB,0xFF,				//index 5	-21
	0xE6,0xFF,				//index 6	-26
	0xE1,0xFF,				//index 7	-31
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//int16_t Rx_Pre_Level[16];    //Address 0xA0-BF
	0x00,0x00,				//index 0	0
	0xFC,0xFF,				//index 1	-4
	0xF8,0xFF,				//index 2	-8
	0xF3,0xFF,				//index 3	-13
	0xEE,0xFF,				//index 4	-18
	0xEA,0xFF,				//index 5	-22
	0xE5,0xFF,				//index 6	-27
	0xE0,0xFF,				//index 7	-32
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//uint8_t  Rx_Pre_Implement;   //Address 0xC0
	0x08,
	0x00,//RSVD

	//int16_t Rx_Pre_Level_2[15];    //Address 0xC3-DF
	0x00,0x00,				//index 0	0
	0x00,0x00,				//index 1	0
	0x01,0x00,				//index 2	1
	0x02,0x00,				//index 3	2
	0x03,0x00,				//index 4	3
	0x04,0x00,				//index 5	4
	0x05,0x00,				//index 6	5
	0x06,0x00,				//index 7	6
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14

	//int16_t Rx_Pre_Level_3[15];    //Address 0xE0-FD
	0x00,0x00,				//index 0
	0x00,0x00,				//index 1
	0x00,0x00,				//index 2
	0x00,0x00,				//index 3
	0x00,0x00,				//index 4
	0x00,0x00,				//index 5
	0x00,0x00,				//index 6
	0x00,0x00,				//index 7
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	/************************Rx EQ Pre-tap****************************/
};

const uint8_t RX_AMP_DEFAULTS[128] __attribute__((section(".FLASH_RXAMP"))) =	//page 0xE0
{
	/************************Rx main-tap****************************/	//v1.14 //page_0xE0
	//int16_t Rx_Amp_Compare_Level[16];    //Address 0x80-9F
	0x00,0x00,				//index 0	0
	0x57,0x00,				//index 1	87
	0x62,0x00,				//index 2	98
	0x6E,0x00,				//index 3	110
	0x00,0x00,				//index 4
	0x00,0x00,				//index 5
	0x00,0x00,				//index 6
	0x00,0x00,				//index 7
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//int16_t Rx_Amp_Level[16];    //Address 0xA0-BF
	0x51,0x00,				//index 0	81
	0x5D,0x00,				//index 1	93
	0x68,0x00,				//index 2	104
	0x74,0x00,				//index 3	116
	0x00,0x00,				//index 4
	0x00,0x00,				//index 5
	0x00,0x00,				//index 6
	0x00,0x00,				//index 7
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//uint8_t  Rx_Amp_Implement;   //Address 0xC0
	0x04,
	/************************Rx main-tap****************************/
};

const uint8_t RX_POST_DEFAULTS[128] __attribute__((section(".FLASH_RXP0ST"))) =	//page 0xE0
{
	/************************Rx Post-tap****************************/	//v1.14 //page_0xE0
	//int16_t Rx_Post_Compare_Level[16];    //Address 0x80-9F
	0x00,0x00,				//index 0	0
	0x01,0x00,				//index 1	1
	0x02,0x00,				//index 2	2
	0x03,0x00,				//index 3	3
	0x04,0x00,				//index 4	4
	0x05,0x00,				//index 5	5
	0x06,0x00,				//index 6	6
	0x07,0x00,				//index 7	7
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//int16_t Rx_Post_Level[16];    //Address 0xA0-BF
	0x00,0x00,				//index 0	0
	0x02,0x00,				//index 1	2
	0x03,0x00,				//index 2	3
	0x04,0x00,				//index 3	4
	0x05,0x00,				//index 4	5
	0x06,0x00,				//index 5	6
	0x07,0x00,				//index 6	7
	0x08,0x00,				//index 7	8
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	0x00,0x00,				//index15

	//uint8_t  Rx_Post_Implement;   //Address 0xC0
	0x08,
	0x00,//RSVD

	//int16_t Rx_Post_Level_2[15];    //Address 0xC2-DF
	0x00,0x00,				//index 0	0
	0xFF,0xFF,				//index 1	-1
	0xFE,0xFF,				//index 2	-2
	0xFE,0xFF,				//index 3	-2
	0xFD,0xFF,				//index 4	-3
	0xFD,0xFF,				//index 5	-3
	0xFC,0xFF,				//index 6	-4
	0xFC,0xFF,				//index 7	-4
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14

	//int16_t Rx_Post_Level_3[15];    //Address 0xE0-FD
	0x00,0x00,				//index 0
	0x00,0x00,				//index 1
	0x00,0x00,				//index 2
	0x00,0x00,				//index 3
	0x00,0x00,				//index 4
	0x00,0x00,				//index 5
	0x00,0x00,				//index 6
	0x00,0x00,				//index 7
	0x00,0x00,				//index 8
	0x00,0x00,				//index 9
	0x00,0x00,				//index10
	0x00,0x00,				//index11
	0x00,0x00,				//index12
	0x00,0x00,				//index13
	0x00,0x00,				//index14
	/************************Rx Post-tap****************************/
};
const uint8_t DSP_LTX_MAIN_LUT_DEFAULTS[8][128] __attribute__((section(".FLASH_DSP_LTX_MAIN_LUT"))) =	//page 0xE9 Bank 0-7
{
	//DSP_LTX_MAIN_LUT_DEFAULTS[0] - LTX1
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF

	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[1] - LTX2
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[2] - LTX3
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[3] - LTX4
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[4] - LTX5
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[5] - LTX6
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[6] - LTX7
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	},
	//DSP_LTX_MAIN_LUT_DEFAULTS[7] - LTX8
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 71, 72, 72, 73,	//0x80~0x8F
		 73, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 81, 81, 82, 83, 83,	//0x90~0x9F
		 84, 85, 85, 86, 87, 87, 88, 88, 89, 90, 90, 91, 92, 92, 93, 94,	//0xA0~0xAF
		 94, 95, 96, 96, 97, 98, 98, 99,100,100,101,102,102,103,104,104,	//0xB0~0xBF
		105,106,106,107,108,108,109,110,110,110,110,110,110,110,110,110,	//0xC0~0xCF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xD0~0xDF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xE0~0xEF
		110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,110,	//0xF0~0xFF
	}
};

const int8_t DSP_LTX_PRE_LUT_DEFAULTS[8][128] __attribute__((section(".FLASH_DSP_LTX_PRE_LUT"))) =	//page 0xEA Bank 0-7
{
	//DSP_LTX_PRE_LUT_DEFAULTS[0] - LTX1
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF

	},
	//DSP_LTX_PRE_LUT_DEFAULTS[1] - LTX2
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[2] - LTX3
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[3] - LTX4
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[4] - LTX5
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[5] - LTX6
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[6] - LTX7
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	},
	//DSP_LTX_PRE_LUT_DEFAULTS[7] - LTX8
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 -5, -6, -6, -6, -6, -6, -7, -7, -7, -7, -7, -7, -8, -8, -8, -8,	//0x80~0x8F
		 -8, -8, -9, -9, -9, -9, -9, -9,-10,-10,-10,-10,-10,-11,-11,-11,	//0x90~0x9F
		-11,-11,-11,-12,-12,-12,-12,-12,-12,-13,-13,-13,-13,-13,-13,-14,	//0xA0~0xAF
		-14,-14,-14,-15,-15,-16,-16,-17,-17,-18,-18,-19,-19,-20,-20,-21,	//0xB0~0xBF
		-21,-21,-22,-22,-23,-23,-24,-24,-25,-25,-25,-25,-25,-25,-25,-25,	//0xC0~0xCF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xD0~0xDF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xE0~0xEF
		-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,-25,	//0xF0~0xFF
	}
};

const int8_t DSP_LTX_POST_LUT_DEFAULTS[8][128] __attribute__((section(".FLASH_DSP_LTX_POST_LUT"))) =	//page 0xEB Bank 0-7
{
	//DSP_LTX_POST_LUT_DEFAULTS[0] - LTX1
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF

	},
	//DSP_LTX_POST_LUT_DEFAULTS[1] - LTX2
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[2] - LTX3
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[3] - LTX4
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[4] - LTX5
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[5] - LTX6
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[6] - LTX7
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	},
	//DSP_LTX_POST_LUT_DEFAULTS[7] - LTX8
	{
	//	  0   1   2   3   4   5   6   7   8   9   A   B   C   D   E   F
		 40, 40, 40, 40, 40, 40, 39, 39, 39, 39, 38, 38, 38, 38, 38, 37,	//0x80~0x8F
		 37, 37, 37, 37, 36, 36, 36, 36, 35, 35, 35, 35, 35, 34, 34, 34,	//0x90~0x9F
		 34, 33, 33, 33, 33, 33, 32, 32, 32, 32, 32, 31, 31, 31, 31, 30,	//0xA0~0xAF
		 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 32, 32, 32,	//0xB0~0xBF
		 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34,	//0xC0~0xCF
		 34, 34, 34, 35, 35, 35, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36,	//0xD0~0xDF
		 36, 36, 37, 37, 37, 37, 37, 37, 37, 37, 38, 38, 38, 38, 38, 38,	//0xE0~0xEF
		 38, 39, 39, 39, 39, 39, 39, 39, 40, 40, 40, 40, 40, 40, 40, 40,	//0xF0~0xFF
	}
};

const uint8_t TEMP_DEFAULT[128] __attribute__((section(".FLASH_TEMP"))) =	//page 0xEC
{
	0x00, 0x08,		//		uint16_t	AD5593R1_CH0_DAC_Code;		//Address 0x80-0x81
	0x00, 0x08,		//		uint16_t	AD5593R1_CH1_DAC_Code;		//Address 0x82-0x83
	0x00, 0x08,		//		uint16_t	AD5593R1_CH2_DAC_Code;		//Address 0x84-0x85
	0x00, 0x08,		//		uint16_t	AD5593R1_CH3_DAC_Code;		//Address 0x86-0x87
	0x00, 0x08,		//		uint16_t	AD5593R1_CH4_DAC_Code;		//Address 0x88-0x89
	0x00, 0x08,		//		uint16_t	AD5593R1_CH5_DAC_Code;		//Address 0x8A-0x8B
	0x00, 0x08,		//		uint16_t	AD5593R1_CH6_DAC_Code;		//Address 0x8C-0x8D
	0x00, 0x08,		//		uint16_t	AD5593R1_CH7_DAC_Code;		//Address 0x8E-0x8F
					//
	0x00, 0x08,		//		uint16_t	AD5593R2_CH0_DAC_Code;		//Address 0x90-0x91
	0x00, 0x08,		//		uint16_t	AD5593R2_CH1_DAC_Code;		//Address 0x92-0x93
	0x00, 0x08,		//		uint16_t	AD5593R2_CH2_DAC_Code;		//Address 0x94-0x95
	0x00, 0x08,		//		uint16_t	AD5593R2_CH3_DAC_Code;		//Address 0x96-0x97
	0x00, 0x08,		//		uint16_t	AD5593R2_CH4_DAC_Code;		//Address 0x98-0x99
	0x00, 0x08,		//		uint16_t	AD5593R2_CH5_DAC_Code;		//Address 0x9A-0x9B
	0x00, 0x08,		//		uint16_t	AD5593R2_CH6_DAC_Code;		//Address 0x9C-0x9D
	0x00, 0x08,		//		uint16_t	AD5593R2_CH7_DAC_Code;		//Address 0x9E-0x9F
					//
	0xE8, 0x03,		//		uint16_t	LDD_ID0_Current_Code;		//Address 0xA0-0xA1
	0xE8, 0x03,		//		uint16_t	LDD_ID1_Current_Code;		//Address 0xA2-0xA3
	0xE8, 0x03,		//		uint16_t	LDD_ID2_Current_Code;		//Address 0xA4-0xA5
	0xE8, 0x03,		//		uint16_t	LDD_ID3_Current_Code;		//Address 0xA6-0xA7
	[0x28 ... 0x7F] = 0		//		uint8_t		RESERVED_0xA8_0xFF[88];		//Address 0xA8-0xFF
};

const uint8_t TEMP_DEFAULT2[128] __attribute__((section(".FLASH_TEMP2"))) =	//page 0xEC
{
	0x00, 0x08,		//		uint16_t	AD5593R1_CH0_DAC_Code;		//Address 0x80-0x81
	0x00, 0x08,		//		uint16_t	AD5593R1_CH1_DAC_Code;		//Address 0x82-0x83
	0x00, 0x08,		//		uint16_t	AD5593R1_CH2_DAC_Code;		//Address 0x84-0x85
	0x00, 0x08,		//		uint16_t	AD5593R1_CH3_DAC_Code;		//Address 0x86-0x87
	0x00, 0x08,		//		uint16_t	AD5593R1_CH4_DAC_Code;		//Address 0x88-0x89
	0x00, 0x08,		//		uint16_t	AD5593R1_CH5_DAC_Code;		//Address 0x8A-0x8B
	0x00, 0x08,		//		uint16_t	AD5593R1_CH6_DAC_Code;		//Address 0x8C-0x8D
	0x00, 0x08,		//		uint16_t	AD5593R1_CH7_DAC_Code;		//Address 0x8E-0x8F
					//
	0x00, 0x08,		//		uint16_t	AD5593R2_CH0_DAC_Code;		//Address 0x90-0x91
	0x00, 0x08,		//		uint16_t	AD5593R2_CH1_DAC_Code;		//Address 0x92-0x93
	0x00, 0x08,		//		uint16_t	AD5593R2_CH2_DAC_Code;		//Address 0x94-0x95
	0x00, 0x08,		//		uint16_t	AD5593R2_CH3_DAC_Code;		//Address 0x96-0x97
	0x00, 0x08,		//		uint16_t	AD5593R2_CH4_DAC_Code;		//Address 0x98-0x99
	0x00, 0x08,		//		uint16_t	AD5593R2_CH5_DAC_Code;		//Address 0x9A-0x9B
	0x00, 0x08,		//		uint16_t	AD5593R2_CH6_DAC_Code;		//Address 0x9C-0x9D
	0x00, 0x08,		//		uint16_t	AD5593R2_CH7_DAC_Code;		//Address 0x9E-0x9F
					//
	0xE8, 0x03,		//		uint16_t	LDD_ID0_Current_Code;		//Address 0xA0-0xA1
	0xE8, 0x03,		//		uint16_t	LDD_ID1_Current_Code;		//Address 0xA2-0xA3
	0xE8, 0x03,		//		uint16_t	LDD_ID2_Current_Code;		//Address 0xA4-0xA5
	0xE8, 0x03,		//		uint16_t	LDD_ID3_Current_Code;		//Address 0xA6-0xA7
	[0x28 ... 0x7F] = 0		//		uint8_t		RESERVED_0xA8_0xFF[88];		//Address 0xA8-0xFF
};

