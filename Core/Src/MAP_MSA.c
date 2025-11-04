/*
 * MAP_MSA.c
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */

#include "main.h"
#include "MAP_MSA.h"

LOWER_MEMORY_MAP	LOWER_MEMORY 	__attribute__((section(".LOWER_MEMORY")));
LOWER_DDMI_MAP		LOWER_DDMI;
uint8_t				UPPER_MEMORY[128];
uint8_t				PAGE00_MEMORY[128]__attribute__((section(".PAGE00_MEMORY")));
PAGE01_MEMORY_MAP	PAGE01_MEMORY	__attribute__((section(".PAGE01_MEMORY")));
PAGE02_MEMORY_MAP	PAGE02_MEMORY	__attribute__((section(".PAGE02_MEMORY")));
uint8_t				PAGE03_MEMORY[128];
PAGE10_MEMORY_MAP	PAGE10_MEMORY	__attribute__((section(".PAGE10_MEMORY")));
PAGE11_MEMORY_MAP	PAGE11_MEMORY	__attribute__((section(".PAGE11_MEMORY")));
PAGE11_DDMI_MAP		PAGE11_DDMI;
PAGE13_MEMORY_MAP	PAGE13_MEMORY	__attribute__((section(".PAGE13_MEMORY")));
PAGE14_MEMORY_MAP	PAGE14_MEMORY 	__attribute__((section(".PAGE14_MEMORY")));//Assign two page for data update coherence
PAGE14_DIAGNOSTIC_MAP	PAGE14_DIAGNOSTIC[4];//PAGE14_DIAGNOSTIC[0] for host side,
                                             //PAGE14_DIAGNOSTIC[1] for line side,
											 //PAGE14_DIAGNOSTIC[2] for BER
											 //PAGE14_DIAGNOSTIC[3] for SNR
PAGE14_DIAGNOSTIC_MAP	LATCHED_PAGE14_DIAGNOSTIC[3];
PAGE15_MEMORY_MAP	PAGE15_MEMORY;


//page 0x00
const uint8_t PAGE00_MEMORY_FACTORY_SETTING[128] __attribute__((section(".FLASH_PAGE00"))) =
{
		0x19,  // IDENTIFER,   OSFP 8x Pluggable Transceiver, Addr 0x80
		0x20,  // Vendor Name[0], Addr 0x81
		0x20,  // Vendor Name[1], Addr 0x82
		0x20,  // Vendor Name[2], Addr 0x83
		0x20,  // Vendor Name[3], Addr 0x84
		0x20,  // Vendor Name[4], Addr 0x85
		0x20,  // Vendor Name[5], Addr 0x86
		0x20,  // Vendor Name[6], Addr 0x87
		0x20,  // Vendor Name[7], Addr 0x88
		0x20,  // Vendor Name[8], Addr 0x89
		0x20,  // Vendor Name[9], Addr 0x8A
		0x20,  // Vendor Name[10], Addr 0x8B
		0x20,  // Vendor Name[11], Addr 0x8C
		0x20,  // Vendor Name[12], Addr 0x8D
		0x20,  // Vendor Name[13], Addr 0x8E
		0x20,  // Vendor Name[14], Addr 0x8F
		0x20,  // Vendor Name[15], Addr 0x90
		0x00,  // Vendor OUI[0], Addr 0x91
		0x00,  // Vendor OUI[1], Addr 0x92
		0x00,  // Vendor OUI[2], Addr 0x93
		0x20,  // Vendor PN[0], Addr 0x94
		0x20,  // Vendor PN[1], Addr 0x95
		0x20,  // Vendor PN[2], Addr 0x96
		0x20,  // Vendor PN[3], Addr 0x97
		0x20,  // Vendor PN[4], Addr 0x98
		0x20,  // Vendor PN[5], Addr 0x99
		0x20,  // Vendor PN[6], Addr 0x9A
		0x20,  // Vendor PN[7], Addr 0x9B
		0x20,  // Vendor PN[8], Addr 0x9C
		0x20,  // Vendor PN[9], Addr 0x9D
		0x20,  // Vendor PN[10], Addr 0x9E
		0x20,  // Vendor PN[11], Addr 0x9F
		0x20,  // Vendor PN[12], Addr 0xA0
		0x20,  // Vendor PN[13], Addr 0xA1
		0x20,  // Vendor PN[14], Addr 0xA2
		0x20,  // Vendor PN[15], Addr 0xA3
		0x00,  // Vendor Rev[0], Addr 0xA4
		0x00,  // Vendor Rev[1], Addr 0xA5
		0x20,  // Vendor SN[0], Addr 0xA6
		0x20,  // Vendor SN[1], Addr 0xA7
		0x20,  // Vendor SN[2], Addr 0xA8
		0x20,  // Vendor SN[3], Addr 0xA9
		0x20,  // Vendor SN[4], Addr 0xAA
		0x20,  // Vendor SN[5], Addr 0xAB
		0x20,  // Vendor SN[6], Addr 0xAC
		0x20,  // Vendor SN[7], Addr 0xAD
		0x20,  // Vendor SN[8], Addr 0xAE
		0x20,  // Vendor SN[9], Addr 0xAF
		0x20,  // Vendor SN[10], Addr 0xB0
		0x20,  // Vendor SN[11], Addr 0xB1
		0x20,  // Vendor SN[12], Addr 0xB2
		0x20,  // Vendor SN[13], Addr 0xB3
		0x20,  // Vendor SN[14], Addr 0xB4
		0x20,  // Vendor SN[15], Addr 0xB5
		0x20,  // DATECODE[0], Addr 0xB6
		0x20,  // DATECODE[1], Addr 0xB7
		0x20,  // DATECODE[2], Addr 0xB8
		0x20,  // DATECODE[3], Addr 0xB9
		0x20,  // DATECODE[4], Addr 0xBA
		0x20,  // DATECODE[5], Addr 0xBB
		0x20,  // DATECODE[6], Addr 0xBC
		0x20,  // DATECODE[7], Addr 0xBD
		0x20,  // CLEICODE[0], Addr 0xBE
		0x20,  // CLEICODE[1], Addr 0xBF
		0x20,  // CLEICODE[2], Addr 0xC0
		0x20,  // CLEICODE[3], Addr 0xC1
		0x20,  // CLEICODE[4], Addr 0xC2
		0x20,  // CLEICODE[5], Addr 0xC3
		0x20,  // CLEICODE[6], Addr 0xC4
		0x20,  // CLEICODE[7], Addr 0xC5
		0x20,  // CLEICODE[8], Addr 0xC6
		0x20,  // CLEICODE[9], Addr 0xC7
		0x80,  // PowerClass, Addr 0xC8
		0x28,  // MaxPower, Addr 0xC9
		0x00,  // Length(Copper or active cable), Addr 0xCA
		0x00,  // Connector type, Addr 0xCB
		0x00,  // Copper Cable Attenuation[0], Addr 0xCC
		0x00,  // Copper Cable Attenuation[1], Addr 0xCD
		0x00,  // Copper Cable Attenuation[2], Addr 0xCE
		0x00,  // Copper Cable Attenuation[3], Addr 0xCF
		0x00,  // Copper Cable Attenuation[4], Addr 0xD0
		0x00,  // Reserved, Addr 0xD1
		0x00,  // Breakout, Addr 0xD2
		0x00,  // Breakout, Addr 0xD3
		0x00,  // Media Interface Technology, Addr 0xD4
		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,// Reserved, Addr 0xD5-DC
		0x00,  // Custom, Addr 0xDD
		0xC0,  // CheckSum, Addr 0xDE

		//User Custom Info, Addr 0xDF-FF
		[0x5F ... 0x7F] = 0x00,
};

//page 0x01
const uint8_t PAGE01_MEMORY_FACTORY_SETTING[128] __attribute__((section(".FLASH_PAGE01"))) =
{

		//CMIS4.0_190517, InActive Fw Version
		0xFF,  // InActive Fw Version MSB, for first time bootloader , this is 0xFF , Addr 0x80
		0xFF,  // InActive Fw Version LSB, for first time bootloader , this is 0xFF , Addr 0x81
		0x01,  // HW rev, Addr 0x82
		0x00,  // HW rev, Addr 0x83
		0x00,  // Lenghth (SMF), Addr 0x84
		0x00,  // Lenghth (OM3 50um), Addr 0x85
		0x00,  // Lenghth (OM2 50um), Addr 0x86
		0x00,  // Lenghth (OM1 62. um), Addr 0x87
		0x00,  // Lenghth (Copper), Addr 0x88
		0x00,  // Reserved, Addr 0x89
		0x42,0x68,  // Wavelength nominal, Addr 0x8A-8B
		0x07,0xD0,  // Wavelength Tolerance, Addr 0x8C-8D
		0x04,  // Implemented Management, Addr 0x8E
		0x59,  // Implemented Management, Addr 0x8F

		//CMIS4.0_190517, Need to Re-Measure
		0x77,  // DataPath DeInit/Init Max Duration, Addr 0x90
		0x60,  // Module Characteristics, Addr 0x91
		0x46,  // Module Characteristics, Addr 0x92
		0x00,  // Module Characteristics, Addr 0x93
		0x00,  // Module Characteristics, Addr 0x94
		0x00,  // Module Characteristics, Addr 0x95
		0x9D,  // Module Characteristics, Addr 0x96
		0x18,  // Module Characteristics, Addr 0x97
		0x00,  // Module Characteristics, Addr 0x98
		0xFA,  // Module Characteristics, Addr 0x99
		0x77,  // Module Characteristics, Addr 0x9A

		0x3F,  // Implemented Controls, Addr 0x9B
		0x03,  // Implemented Controls, Addr 0x9C
		0x07,  // Implemented Controls, Addr 0x9D
		0x06,  // Implemented Controls, Addr 0x9E
		0x03,  // Implemented Controls, Addr 0x9F
		0x07,  // Implemented Controls, Addr 0xA0

		0x19,  // Implemented Signal Integrity Controls, Addr 0xA1	//v00.02 add for Tx adapt Freeze
		0x1D,  // Implemented Signal Integrity Controls, Addr 0xA2

		//CMIS4.0_190517, New Defintion of Addr A3~A8
		0x00,  // CDB Advertisement Addr 0xA3
		0x00,  // CDB Advertisement Addr 0xA4
		0x00,  // CDB Advertisement Addr 0xA5
		0xEF,  // tNack for CDB and Module, less than 1ms; Addr 0xA6

		0x00,  //ModulePwrDn_MaxDuration,ModulePwrUp_MaxDuration; Addr 0xA7
		0x00,  //DataPathTxTurnOff_MaxDuration, DataPathTxTurnOn_MaxDuration; Addr 0xA8

		//CMIS4.0_190517, 0xA9~0xAF = 0x00;
		[0x29 ... 0x2F] = 0x00,
		#if CUSTOMER == ARISTA
		0x01,                 // Media_Lane_Assignment[1] , Addr 0xB0
		0x11,                 // Media_Lane_Assignment[2] , Addr 0xB1
		0x11,                 // Media_Lane_Assignment[3] , Addr 0xB2
		0x11,                 // Media_Lane_Assignment[4] , Addr 0xB3
		0x00,                 // Media_Lane_Assignment[5] , Addr 0xB4
		#else	//standard
		0x01,                 // Media_Lane_Assignment[1] , Addr 0xB0
		0x11,                 // Media_Lane_Assignment[2] , Addr 0xB1
		0x00,                 // Media_Lane_Assignment[3] , Addr 0xB2
		0x00,                 // Media_Lane_Assignment[4] , Addr 0xB3
		0x00,                 // Media_Lane_Assignment[5] , Addr 0xB4
		#endif
		0x00,                 // Media_Lane_Assignment[5] , Addr 0xB4
		0x00,                 // Media_Lane_Assignment[6] , Addr 0xB5
		0x00,                 // Media_Lane_Assignment[7] , Addr 0xB6
		0x00,                 // Media_Lane_Assignment[8] , Addr 0xB7
		0x00,                 // Media_Lane_Assignment[9] , Addr 0xB8
		0x00,                 // Media_Lane_Assignment[A] , Addr 0xB9
		0x00,                 // Media_Lane_Assignment[B] , Addr 0xBA
		0x00,                 // Media_Lane_Assignment[C] , Addr 0xBB
		0x00,                 // Media_Lane_Assignment[D] , Addr 0xBC
		0x00,                 // Media_Lane_Assignment[E] , Addr 0xBD
		0x00,                 // Media_Lane_Assignment[F] , Addr 0xBE

		// Reserved, Addr 0xBF-DE                         //ten byte per line
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//10
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//20
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//30
// 		0x00,0x00,                                        //32
		[0x3F ... 0x5E] = 0x00,

		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[9], Addr 0xDF-E2
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[A], Addr 0xE3-E6
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[B], Addr 0xE7-EA
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[C], Addr 0xEB-EE
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[D], Addr 0xEF-F2
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[E], Addr 0xF3-F6
		0x00,0x00,0x00,0x00,  // ModuleHostMediaInterfacesCodes[F], Addr 0xF7-FA

// 		0x00,0x00,0x00,0x00,  // Reserved, Addr 0xFB-FE
		[0x7B ... 0x7E] = 0x00,// Reserved, Addr 0xFB-FE

		//CMIS4.0_190517, 04
		0x05             //CC-Base, Addr 0xFF


};

//page 0x02
const uint8_t PAGE02_MEMORY_FACTORY_SETTING[128] __attribute__((section(".FLASH_PAGE02"))) =
{
		//TEMPERATURE LIMITS
		0x50,0x00,  // TEMP HIGH ALARM, Addr 0x80-81
		0xF6,0x00,  // TEMP LOW ALARM, Addr 0x82-83
		0x4B,0x00,  // TEMP HIGH WARN, Addr 0x84-85
		0xFB,0x00,  // TEMP LOW WARN, Addr 0x86-87

		//VCC LIMITS
		0x8C,0xA0,  // VCC HIGH ALARM, Addr 0x88-89
		0x75,0x30,  // VCC LOW ALARM,  Addr 0x8A-8B
		0x88,0xB8,  // VCC HIGH WARN, Addr 0x8C-8D
		0x79,0x18,  // VCC LOW WARN,  Addr 0x8E-8F

		//AUX LIMITS
		0x00,0x00,  //AUX1 HIGH ALARM, Addr 0x90-91
		0x00,0x00,  //AUX1 LOW ALARM, Addr 0x92-93
		0x00,0x00,  //AUX1 HIGH WARN, Addr 0x94-95
		0x00,0x00,  //AUX1 LOW WARN, Addr 0x96-97
		0x00,0x00,  //AUX2 HIGH ALARM, Addr 0x98-A9
		0x00,0x00,  //AUX2 LOW ALARM, Addr 0x9A-AB
		0x00,0x00,  //AUX2 HIGH WARN, Addr 0x9C-9D
		0x00,0x00,  //AUX2 LOW WARN, Addr 0x9E-9F
		0x00,0x00,  //AUX3 HIGH ALARM, Addr 0xA0-A1
		0x00,0x00,  //AUX3 LOW ALARM, Addr 0xA2-A3
		0x00,0x00,  //AUX3 HIGH WARN, Addr 0xA4-A5
		0x00,0x00,  //AUX3 LOW WARN, Addr 0xA6-A7

		//CUSTOM LIMITS
		0x00,0x00,  //CUSTOM HIGH ALARM, Addr 0xA8-A9
		0x00,0x00,  //CUSTOM LOW ALARM, Addr 0xAA-AB
		0x00,0x00,  //CUSTOM HIGH WARN, Addr 0xAC-AD
		0x00,0x00,  //CUSTOM LOW WARN, Addr 0xAE-AF

		//TX POWER LIMITS
		0x9B,0x83,  // TX POWER HIGH ALARM, Addr 0xB0-B1
		0x06,0x31,  // TX POWER LOW ALARM,  Addr 0xB2-B3
		0x7B,0x87,  // TX POWER HIGH WARN, Addr 0xB4-B5
		0x07,0xCB,  // TX POWER LOW WARN,  Addr 0xB6-B7

		//TX BIAS LIMITS
		0x23,0x28,  // TX BIAS HIGH ALARM, Addr 0xB8-B9
		0x01,0xF4,  // TX BIAS LOW ALARM,  Addr 0xBA-BB
		0x1F,0x40,  // TX BIAS HIGH WARN, Addr 0xBC-BD
		0x03,0xE8,  // TX BIAS LOW WARN,  Addr 0xBE-BF

		//RX POWER LIMITS
		0x9B,0x83,  // RX POWER HIGH ALARM, Addr 0xC0-C1
		0x03,0xFF,  // RX POWER LOW ALARM,  Addr 0xC2-C3
		0x7B,0x87,  // RX POWER HIGH WARN, Addr 0xC4-C5
		0x05,0x08,  // RX POWER LOW WARN,  Addr 0xC6-C7

		//uint8_t RSVD[55];      Address 0xC8-FE    //ten byte per line
		[0x48 ... 0x7E] = 0x00,// Reserved, Addr 0xC8-FE
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//1
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//2
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//3
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//4
// 		0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,//5
// 		0x00,0x00,0x00,0x00,0x00,

		0x10        // CC_THRESH, Addr 0xFF
};

//page 0x03	//user EEPROM default value
const uint8_t PAGE03_MEMORY_FACTORY_SETTING[128] __attribute__((section(".FLASH_PAGE03"))) =
{
	[0x00 ... 0x7F] = 0x00
};

//page 0x13
const uint8_t PAGE13_MEMORY_DEFAULTS[128] __attribute__((section(".FLASH_PAGE13"))) =
{
		//define for read-onlt area, byte 128-143 (0x80-0x8F)
		0x0A,		// uint8_t LoopbackCapabilities;			//Address 0x80	//128
		0xF4,		// uint8_t GeneralPatternCapabilities;		//Address 0x81	//129
		0xF3,		// uint8_t DiagnosticReportingCapabilities;	//Address 0x82	//130
		0x66,		// uint8_t PatternGenChkLocations;			//Address 0x83	//131

					//         Pattern define					//v11.25 revise add no-Q pattern with NRZ
		0x51,0xD0,  // uint8_t HostGenerationCapabilities[2];	//Address 0x84-85	//132-133
		0x51,0xD0,  // uint8_t MediaGenerationCapabilities[2];	//Address 0x86-87	//134-135
		0x01,0xC0,  // uint8_t HostCheckingCapabilities[2];		//Address 0x88-89	//136-137
		0x01,0xC0,  // uint8_t MediaCheckingCapabilities[2];	//Address 0x8A-8B	//138-139

					// uint8_t AdditionalPatternCapabilities[3];//Address 0x8C-8E	//140-142
		0x03,0xDD,0xFF,

		0x00,		// uint8_t RSVD1;							//Address 0x8F		//143

		[0x10 ... 0x7F] = 0x00									//Address 0x90-0xFF	//144-255
};

//page 0x28
const uint8_t Flash_PAGE28_VDM_Threshold[128] __attribute__((section(".FLASH_PAGE28_VDM_THRESHOLD"))) =
{
	//ID1 start from Byte 128
	//SNR LIMITS
	0xFF,0xFF,  // SNR HA, Addr 0x80-81
	0x0A,0x00,  // SNR LA, Addr 0x82-83	, 0x0A00 / 256  is about 10dB
	0xFF,0xFF,  // SNR HW, Addr 0x84-85
	0x0C,0x00,  // SNR LW, Addr 0x86-87	, 0x0C00 / 256  is about 12dB

	0xFF,0xFF,  // SNR HA, Addr 0x88-89
	0x0A,0x00,  // SNR LA, Addr 0x8A-8B	, 0x0A00 / 256  is about 10dB
	0xFF,0xFF,  // SNR HW, Addr 0x8C-8D
	0x0C,0x00,  // SNR LW, Addr 0x8E-8F	, 0x0C00 / 256  is about 12dB

	[0x10 ... 0x7F] = 0x00

};

//CMIS4.1 page15 Timing Characteristics
const uint8_t Flash_PAGE15_Timing_Characteristics[128] __attribute__((section(".FLASH_PAGE15"))) =
{
	[0x00 ... 0x7F] = 0x00
};

//G2_v00.01 add for feature use
const uint8_t Flash_PAGE29_VDM_Threshold[128] __attribute__((section(".FLASH_PAGE29_VDM_THRESHOLD"))) =	//page 0x29
{
	[0x00 ... 0x7F] = 0x00
};
//G2_v00.01 add for feature use
const uint8_t Flash_PAGE2A_VDM_Threshold[128] __attribute__((section(".FLASH_PAGE2A_VDM_THRESHOLD"))) =	//page 0x2A
{
	[0x00 ... 0x7F] = 0x00
};
//G2_v00.01 add for feature use
const uint8_t Flash_PAGE2B_VDM_Threshold[128] __attribute__((section(".FLASH_PAGE2B_VDM_THRESHOLD"))) =	//page 0x2B
{
	[0x00 ... 0x7F] = 0x00
};




//default for EXT EEPROM
//page 0x00
const uint8_t PAGE00_MEMORY_EEPROM_default[128] __attribute__((section(".FLASH_PAGE00_default"))) =
{
	[0x00 ... 0x7F] = 0xFF
};

//page 0x01
const uint8_t PAGE01_MEMORY_EEPROM_default[128] __attribute__((section(".FLASH_PAGE01_default"))) =
{
	[0x00 ... 0x7F] = 0xFF
};

//page 0x02
const uint8_t PAGE02_MEMORY_EEPROM_default[128] __attribute__((section(".FLASH_PAGE02_default"))) =
{
	[0x00 ... 0x7F] = 0xFF
};

//page 0x03	//user EEPROM default value
const uint8_t PAGE03_MEMORY_EEPROM_default[128] __attribute__((section(".FLASH_PAGE03_default"))) =
{
	[0x00 ... 0x7F] = 0xFF
};

//page 0x03	//user EEPROM default value
const uint8_t PAGE15_MEMORY_FACTORY_SETTING[128] __attribute__((section(".FLASH_PAGE15_default"))) =
{
	[0x00 ... 0x7F] = 0xFF
};
