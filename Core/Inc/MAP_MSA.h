/*
 * MAP_MSA.h
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_MAP_MSA_H_
#define INC_MAP_MSA_H_

#include "main.h"

typedef struct
{
	uint8_t HostInterfaceID;
	uint8_t MediaInterfaceID;
	uint8_t LaneCount;
	uint8_t HostLaneAssignmentOptions;
}App_Advertising;

// Lower Memory Map
typedef struct
{
	//Identifier (2 Bytes) Read Only
	uint8_t IDENTIFIER;							//Address 0x00
	uint8_t VERSION_ID;							//Address 0x01
	//Status (2 Byte) Read Only
	uint8_t STATUS[2];							//Address 0x02-03

	//Channel Flag Summary
	uint8_t BankLane[4];						//Address 0x04-07

	//Module Level Interrupt Flags
	uint8_t L_ModuleStateChange;				//Address 0x08		//v1.16 add CDB L-flag in bit7-6
	uint8_t L_VCC_TEMP;							//Address 0x09
	uint8_t L_AUX[2];							//Address 0x0A-0B
	uint8_t RSVD1[2];							//Address 0x0C-0D

	//Module Monitors
	int16_t   TEMPERATURE;						//Address 0x0E-0F
	uint16_t  VCC;								//Address 0x10-11
	uint16_t  AUX[3];							//Address 0x12-17
	uint16_t  RSVD2;							//Address 0x18-19

	//Module Global Controls
	uint8_t SOFTWARE_RESET;						//Address 0x1A
	uint8_t RSVD3[4];							//Address 0x1B-1E

	//Module Masks
	uint8_t M_ModuleStateChange;				//Address 0x1F		//v1.16 add CDB M-flag in bit7-6
	uint8_t M_VCC_TEMP;							//Address 0x20
	uint8_t M_AUX[2];							//Address 0x21-22
	uint8_t RSVD4[2];							//Address 0x23-24

	//CMIS4.0_190517, New Define Register
	uint8_t CDB_BLOCK1_STATUS;					//Address 0x25		//v1.16 CDB
	uint8_t CDB_BLOCK2_STATUS;					//Address 0x26		//v1.16 CDB
	uint8_t Module_Firmware_Version[2];		  //Address 0x27-28
	//Custom 48->44
	uint8_t RSVD5[44];                        //Address 0x29-52
												//Address 0x53-53 for ARISTA is in-active FW Version

	//Cable Host-Media Interfaces Advertising Options
	uint8_t MODULE_TYPE_ADVERTISING_CODE;     //Address 0x55
	App_Advertising MODULE_HOST_INTERFACE_CODE[8]; //Address 0x56-75

	//Password Change Entry Area
	uint8_t PASSWORD_CHANGE_ENTRY_AREA[4];    //Address 0x76-79

	//Password Entry Area
	uint8_t PASSWORD_ENTRY_AREA[4];           //Address 0x7A-7D

	//Bank_Select
	uint8_t Bank_Select;                      //Address 0x7E

	//Page
	uint8_t PAGE;                             //Address 0x7F

}LOWER_MEMORY_MAP;

typedef struct
{
	//Module Monitors
	int16_t   TEMPERATURE;                      //Address 0x0E-0F
	uint16_t  VCC;                              //Address 0x10-11
	uint16_t  AUX[3];                           //Address 0x12-17
	uint16_t  RSVD2;                            //Address 0x18-19
}LOWER_DDMI_MAP;



//Page 0 Memory Map
typedef struct
{
	uint8_t PAGE0_MEMORY[128];                //Address 0x80-FF
}PAGE0_MEMORY_MAP;

// Page 1 Memory Map
typedef struct
{
	uint8_t PAGE1_MEMORY[48];                 //Address 0x80-AF

	uint8_t MEDIA_LANE_ASSIGNMENT[15];        //Address 0xB0-BE

	uint8_t RSVD1[32];                        //Address 0xBF-DE

	App_Advertising MODULE_HOST_INTERFACE_CODE[7]; //Address 0xDF-FA

	uint8_t RSVD2[4];                         //Address 0xFB-FE

	uint8_t CC_BASE;                          //Address 0xFF

}PAGE01_MEMORY_MAP;

// Page 2 Memory Map
typedef struct
{
	//Temperature Alarms and Warnings
	uint16_t T_TEMP_H_ALARM;                    //Address 0x80-81
	uint16_t T_TEMP_L_ALARM;                    //Address 0x82-83
	uint16_t T_TEMP_H_WARN;                     //Address 0x84-85
	uint16_t T_TEMP_L_WARN;                     //Address 0x86-87

	//Vcc Alarms and Warnings
	uint16_t T_VCC_H_ALARM;                     //Address 0x88-89
	uint16_t T_VCC_L_ALARM;                     //Address 0x8A-8B
	uint16_t T_VCC_H_WARN;                      //Address 0x8C-8D
	uint16_t T_VCC_L_WARN;                      //Address 0x8E-8F

	//TEC Alarms
	uint16_t T_AUX1_H_ALARM;                    //Address 0x90-91
	uint16_t T_AUX1_L_ALARM;                    //Address 0x92-93
	uint16_t T_AUX1_H_WARN;                     //Address 0x94-95
	uint16_t T_AUX1_L_WARN;                     //Address 0x96-97
	uint16_t T_AUX2_H_ALARM;                    //Address 0x98-99
	uint16_t T_AUX2_L_ALARM;                    //Address 0x9A-9B
	uint16_t T_AUX2_H_WARN;                     //Address 0x9C-9D
	uint16_t T_AUX2_L_WARN;                     //Address 0x9E-9F
	uint16_t T_AUX3_H_ALARM;                    //Address 0xA0-A1
	uint16_t T_AUX3_L_ALARM;                    //Address 0xA2-A3
	uint16_t T_AUX3_H_WARN;                     //Address 0xA4-A5
	uint16_t T_AUX3_L_WARN;                     //Address 0xA6-A7
	uint16_t T_CUSTOM_H_ALARM;                  //Address 0xA8-A9
	uint16_t T_CUSTOM_L_ALARM;                  //Address 0xAA-AB
	uint16_t T_CUSTOM_H_WARN;                   //Address 0xAC-AD
	uint16_t T_CUSTOM_L_WARN;                   //Address 0xAE-AF

	//Tx Power Alarms and Warnings
	uint16_t T_TX_POWER_H_ALARM;                //Address 0xB0-B1
	uint16_t T_TX_POWER_L_ALARM;                //Address 0xB2-B3
	uint16_t T_TX_POWER_H_WARN;                 //Address 0xB4-B5
	uint16_t T_TX_POWER_L_WARN;                 //Address 0xB6-B7

	//Tx Bias Current  Alarms and Warnings
	uint16_t T_TX_BIAS_H_ALARM;                 //Address 0xB8-B9
	uint16_t T_TX_BIAS_L_ALARM;                 //Address 0xBA-BB
	uint16_t T_TX_BIAS_H_WARN;                  //Address 0xBC-BD
	uint16_t T_TX_BIAS_L_WARN;                  //Address 0xBE-BF

	//Rx Power Alarms and Warnings
	uint16_t T_RX_POWER_H_ALARM;                //Address 0xC0-C1
	uint16_t T_RX_POWER_L_ALARM;                //Address 0xC2-C3
	uint16_t T_RX_POWER_H_WARN;                 //Address 0xC4-C5
	uint16_t T_RX_POWER_L_WARN;                 //Address 0xC6-C7

	uint8_t RSVD[55];                         //Address 0xC8-FE

	uint8_t CC_THRESH;                        //Address 0xFF

}PAGE02_MEMORY_MAP;


// Page3 Memory Map
typedef struct
{
	//R/W - Read and Write Allowed
	uint8_t PAGE3_MEMORY[128];                //Address 0x80-0xFF
}PAGE3_MEMORY_MAP;


//Page 10h Memory Map
typedef struct
{
	//Control Bytes
	uint8_t TRX_DATAPATH_ENABLE;          //Address 0x80

	uint8_t TX_POLARITY_FLIP;             //Address 0x81
	uint8_t TX_DISABLE;                   //Address 0x82
	uint8_t TX_SQUELCH_DISABLE;           //Address 0x83
	uint8_t TX_FORCE_SQUELCH;             //Address 0x84
	uint8_t RSVD;                         //Address 0x85
	uint8_t TX_EQ_ADAPTION_FREEZE;        //Address 0x86
	uint8_t TX_EQ_ADAPTION_STORE[2];      //Address 0x87-88

	uint8_t RX_POLARITY_FLIP;             //Address 0x89
	uint8_t RX_DISABLE;                   //Address 0x8A
	uint8_t RX_SQUELCH_DISABLE;           //Address 0x8B

	uint8_t RSVD1[3];                     //Address 0x8C-8E

	uint8_t S0_DATAPATHINIT;              //Address 0x8F
	uint8_t S0_IMMEDIATE;                 //Address 0x90

	uint8_t S0_APPLICATION_SELECT[8];     //Address 0x91-98

	uint8_t S0_TX_ADAPTIVE_EQ_ENABLE;     //Address 0x99
	uint8_t S0_TX_ADAPTIVE_EQ_RECALL[2];  //Address 0x9A-9B
	uint8_t S0_TX_EQ[4];                  //Address 0x9C-9F
	uint8_t S0_TX_CDR_CONTROL;            //Address 0xA0
	uint8_t S0_RX_CDR_CONTROL;            //Address 0xA1
	uint8_t S0_RX_PRE_EQ[4];              //Address 0xA2-A5
	uint8_t S0_RX_POST_EQ[4];             //Address 0xA6-A9
	uint8_t S0_RX_AMPLITUDE[4];           //Address 0xAA-AD
	uint8_t RSVD2[4];                     //Address 0xAE-B1

	uint8_t S1_DATAPATHINIT;              //Address 0xB2
	uint8_t S1_IMMEDIATE;                 //Address 0xB3

	uint8_t S1_APPLICATION_SELECT[8];     //Address 0xB4-BB

	uint8_t S1_TX_ADAPTIVE_EQ_ENABLE;     //Address 0xBC
	uint8_t S1_TX_ADAPTIVE_EQ_RECALL[2];  //Address 0xBD-BE
	uint8_t S1_TX_EQ[4];                  //Address 0xBF-C2
	uint8_t S1_TX_CDR_CONTROL;             //Address 0xC3
	uint8_t S1_RX_CDR_CONTROL;             //Address 0xC4
	uint8_t S1_RX_PRE_EQ[4];              //Address 0xC5-C8
	uint8_t S1_RX_POST_EQ[4];             //Address 0xC9-CC
	uint8_t S1_RX_AMPLITUDE[4];           //Address 0xCD-D0
	uint8_t RSVD3[4];                     //Address 0xD1-D4

	//Channel Masks
	uint8_t M_LANE_STATE_CHANGE;          //Address 0xD5
	uint8_t M_TX_FAULT;                   //Address 0xD6
	uint8_t M_TX_LOS;                     //Address 0xD7
	uint8_t M_TX_CDRLOL;                  //Address 0xD8
	uint8_t M_TX_ADAPTIVE_EQ_FAULT;       //Address 0xD9

	uint8_t M_TX_POWER_H_ALARM;             //Address 0xDA
	uint8_t M_TX_POWER_L_ALARM;             //Address 0xDB
	uint8_t M_TX_POWER_H_WARN;              //Address 0xDC
	uint8_t M_TX_POWER_L_WARN;              //Address 0xDD

	uint8_t M_TX_BIAS_H_ALARM;            //Address 0xDE
	uint8_t M_TX_BIAS_L_ALARM;            //Address 0xDF
	uint8_t M_TX_BIAS_H_WARN;             //Address 0xE0
	uint8_t M_TX_BIAS_L_WARN;             //Address 0xE1

	uint8_t M_RX_LOS;                     //Address 0xE2
	uint8_t M_RX_CDRLOL;                  //Address 0xE3

	uint8_t M_RX_POWER_H_ALARM;             //Address 0xE4
	uint8_t M_RX_POWER_L_ALARM;             //Address 0xE5
	uint8_t M_RX_POWER_H_WARN;              //Address 0xE6
	uint8_t M_RX_POWER_L_WARN;              //Address 0xE7

	//CMIS4.1 Rx output status
	uint8_t M_RX_OUTPUT_STATUS_CHANGED;		//Address 0xE8  //v00.21 add

	uint8_t RSVD4[23];                    //Address 0xE9-FF

}PAGE10_MEMORY_MAP;

//Page 11h Memory Map
typedef struct
{
	//State Indicators
	uint8_t DATAPATH_STATE[4];            //Address 0x80-83

	//CMIS4.1 Rx output status
	uint8_t OutputStatusRx;				  //Address 0x84
#if CMIS5_0
	uint8_t OutputStatusTx;				  //Address 0x85
#else
	uint8_t OutputStatusChangedFlagRx;      //Address 0x85
#endif
	//Channel Status Interrupt Flags
	uint8_t L_LANE_STATE_CHANGE;          //Address 0x86
	uint8_t L_TX_FAULT;                   //Address 0x87
	uint8_t L_TX_LOS;                     //Address 0x88
	uint8_t L_TX_CDRLOL;                  //Address 0x89
	uint8_t L_TX_ADAPTIVE_EQ_FAULT;       //Address 0x8A

	uint8_t L_TX_POWER_H_ALARM;             //Address 0x8B
	uint8_t L_TX_POWER_L_ALARM;             //Address 0x8C
	uint8_t L_TX_POWER_H_WARN;              //Address 0x8D
	uint8_t L_TX_POWER_L_WARN;              //Address 0x8E

	uint8_t L_TX_BIAS_H_ALARM;            //Address 0x8F
	uint8_t L_TX_BIAS_L_ALARM;            //Address 0x90
	uint8_t L_TX_BIAS_H_WARN;             //Address 0x91
	uint8_t L_TX_BIAS_L_WARN;             //Address 0x92

	uint8_t L_RX_LOS;                     //Address 0x93
	uint8_t L_RX_CDRLOL;                  //Address 0x94

	uint8_t L_RX_POWER_H_ALARM;             //Address 0x95
	uint8_t L_RX_POWER_L_ALARM;             //Address 0x96
	uint8_t L_RX_POWER_H_WARN;              //Address 0x97
	uint8_t L_RX_POWER_L_WARN;              //Address 0x98

#if CMIS5_0
	uint8_t OutputStatusChangedFlagRx;     //Address 0x99
#else
	uint8_t RSVD2;							//Address 0x99
#endif

	//Channel Monitoring Values
	uint16_t  TX_POWER[8];                  //Address 0x9A-A9
	uint16_t  TX_BIAS_CURR[8];              //Address 0xAA-B9
	uint16_t  RX_POWER[8];                  //Address 0xBA-C9

	uint8_t CONFIG_ERROR[4];              //Address 0xCA-CD


	uint8_t ACTIVE_CONTROL[8];            //Address 0xCE-D5	//b7-4=ApSel code,
															//b3-1=Data Path ID,
															//b0 = Explicit Control

	uint8_t TX_ADAPTIVE_EQ_ENABLE;        //Address 0xD6
	uint8_t TX_ADAPTIVE_EQ_RECALL[2];     //Address 0xD7-D8
	uint8_t TX_EQ[4];                     //Address 0xD9-DC
	uint8_t TX_CDR_CONTROL;                //Address 0xDD
	uint8_t RX_CDR_CONTROL;                //Address 0xDE
	uint8_t RX_PRE_EQ[4];                 //Address 0xDF-E2
	uint8_t RX_POST_EQ[4];                //Address 0xE3-E6
	uint8_t RX_AMPLITUDE[4];              //Address 0xE7-EA

	uint8_t DPInitPendingLane;			  //Address 0xEB
	uint8_t RSVD3[4];                     //Address 0xEC-EF

	uint8_t HOST_LANE_MAPPING[8];         //Address 0xF0-F7
	uint8_t MODULE_LANE_MAPPING[8];       //Address 0xF8-FF

}PAGE11_MEMORY_MAP;

typedef struct
{
	//Channel Monitoring Values
	uint16_t  TX_POWER[8];                  //Address 0x9A-A9
	uint16_t  TX_BIAS_CURR[8];              //Address 0xAA-B9
	uint16_t  RX_POWER[8];                  //Address 0xBA-C9
}PAGE11_DDMI_MAP;


typedef struct //for
{
	uint8_t Enable;				//Host/Media Side Generator Enable Lane1~8
	uint8_t Invert;				//Host/Media Side Generator DataInvert Lane1~8
	uint8_t ByteSwap;			//Host/Media Side Generator ByteSwap Lane1~8
	uint8_t FECEnable;			//Host/Media Side Generator PreFECEnable Lane1~8
	uint8_t SelectControls[4];	//Host/Media SelectControls[0] = HostSideGeneratorPatternSelectLane1(bit0-3) and HostSideGeneratorPatternSelectLane2(bit4-7)
}PRBS_CONTROL_MAP;

//page 13/14 =======================================================
typedef struct
{
	uint8_t LoopbackCapabilities;			//Address 0x80
	uint8_t GeneralPatternCapabilities;		//Address 0x81
	uint8_t DiagnosticReportingCapabilities;//Address 0x82
	uint8_t PatternGenChkLocations;			//Address 0x83

	uint8_t HostGenerationCapabilities[2];	//Address 0x84-85
	uint8_t MediaGenerationCapabilities[2];	//Address 0x86-87
	uint8_t HostCheckingCapabilities[2];	//Address 0x88-89
	uint8_t MediaCheckingCapabilities[2];	//Address 0x8A-8B

	uint8_t AdditionalPatternCapabilities[3];//Address 0x8C-8E	//140~143
	uint8_t RSVD1;							//Address 0x8F

	PRBS_CONTROL_MAP HostGenerator;			//Address 0x90-97
	PRBS_CONTROL_MAP MediaGenerator;		//Address 0x98-9F
	PRBS_CONTROL_MAP HostChecker;			//Address 0xA0-A7
	PRBS_CONTROL_MAP MediaChecker;			//Address 0xA8-AF

	uint8_t GeneralPRBSControls[4];			//Address 0xB0-B3

	uint8_t MediaOutputLoopbackEn;			//Address 0xB4
	uint8_t MediaInputLoopbackEn;			//Address 0xB5
	uint8_t HostOutputLoopbackEn;			//Address 0xB6
	uint8_t HostInputLoopbackEn;			//Address 0xB7
	uint8_t RSVD2[22];						//Address 0xB8-CD

	uint8_t M_LossReferenceClock;			//Address 0xCE
	uint8_t RSVD3;							//Address 0xCF
	uint8_t M_HostChkGatingComplete;		//Address 0xD0
	uint8_t M_MediaChkGatingComplete;		//Address 0xD1
	uint8_t M_HostGen_LOL;					//Address 0xD2
	uint8_t M_MediaGen_LOL;					//Address 0xD3
	uint8_t M_HostChk_LOL;					//Address 0xD4
	uint8_t M_MediaChk_LOL;					//Address 0xD5

	uint8_t RSVD4[10];						//Address 0xD6-DF
	uint16_t fixed0_pat[4];					//Address 0xE0-E7
	uint16_t fixed1_pat[4];					//Address 0xE8-EF
	uint8_t RSVD5[16];						//Address 0xF0-FF

}PAGE13_MEMORY_MAP;


typedef struct
{
	uint64_t ErrorCount;
	uint64_t TotalBitsCount;
}PRBS_COUNT_MAP;

typedef struct
{
	uint8_t DiagnosticsSelector;			//Address 0x80	128
	uint8_t RSVD1[3];						//Address 0x81-83	129-131
	uint8_t L_LossReferenceClock;			//Address 0x84	132
	uint8_t RSVD2;							//Address 0x85	133
	uint8_t L_HostChkGatingComplete;		//Address 0x86	134
	uint8_t L_MediaChkGatingComplete;		//Address 0x87	135
	uint8_t L_HostGen_LOL;					//Address 0x88	136
	uint8_t L_MediaGen_LOL;					//Address 0x89	137
	uint8_t L_HostChk_LOL;					//Address 0x8A	138
	uint8_t L_MediaChk_LOL;					//Address 0x8B	139

	uint8_t RSVD3[52];						//Address 0x8C-BF


	union{
		//This union area include 64bytes.
		uint8_t	ErrInformationRegisters[64];//Address 0xC0-FF

		struct{//DiagnosticsSelector = 01h
			//Big endian, Value = m * 10^(s-24)
			//bit[15:11] = Exponent(s), bit[10:0] = Mantissa(m)
			//If HostBER = 0x0001(s=0, m=1), Value = 1 * 10^(-24) = 1E-24
			//If HostBER = 0xFFFF(s=31, m=2047), Value = 2047 * 10^(31-24) = 2.047E+10
			uint16_t HostBER[8];			//Address 0xC0-CF
			uint16_t MediaBER[8];			//Address 0xD0-DF
		};

		struct{//DiagnosticsSelector = 02h ~ 05h
			PRBS_COUNT_MAP PRBSCount[4];	//Address 0xC0-FF
		};
		struct{//DiagnosticsSelector = 02h & 03h
			PRBS_COUNT_MAP HostSide[4];		//Address 0xC0-FF
		};
		struct{//DiagnosticsSelector = 04h & 05h
			PRBS_COUNT_MAP MediaSide[4];	//Address 0xC0-FF
		};

		struct{//DiagnosticsSelector = 06h
			uint16_t HostPeakDetect[8];		//Address 0xC0-CF	//not support
			uint16_t HostSNR[8];			//Address 0xD0-DF	//not support
			uint16_t MediaPeakDetect[8];	//Address 0xE0-EF
			uint16_t MediaSNR[8];			//Address 0xF0-FF
		};

		struct{//DiagnosticsSelector = 11h
			//Big endian, Value = m * 10^(s-24)
			//bit[15:11] = Exponent(s), bit[10:0] = Mantissa(m)
			//If HostBER = 0x0001(s=0, m=1), Value = 1 * 10^(-24) = 1E-24
			//If HostBER = 0xFFFF(s=31, m=2047), Value = 2047 * 10^(31-24) = 2.047E+10
			uint16_t LatchedHostBER[8];		//Address 0xC0-CF
			uint16_t LatchedMediaBER[8];	//Address 0xD0-DF
		};

		struct{//DiagnosticsSelector = 12h & 13h
			PRBS_COUNT_MAP LatchedHostSide[4];		//Address 0xC0-FF
		};
		struct{//DiagnosticsSelector = 14h & 15h
			PRBS_COUNT_MAP LatchedMediaSide[4];	//Address 0xC0-FF
		};
	};

}PAGE14_MEMORY_MAP;

typedef struct
{
	union{
		//This union area include 128bytes.
		uint8_t	ErrInformationRegisters[128];//Address 0x80-FF

		struct{
			PRBS_COUNT_MAP PRBSCount[8];	//Address 0x80-FF
		};
		struct{
			PRBS_COUNT_MAP HostSide[8];		//Address 0x80-FF
		};
		struct{
			PRBS_COUNT_MAP MediaSide[8];	//Address 0x80-FF
		};

		struct{
			//Big endian, Value = m * 10^(s-24)
			//bit[15:11] = Exponent(s), bit[10:0] = Mantissa(m)
			//If HostBER = 0x0001(s=0, m=1), Value = 1 * 10^(-24) = 1E-24
			//If HostBER = 0xFFFF(s=31, m=2047), Value = 2047 * 10^(31-24) = 2.047E+10
			uint16_t HostBER[8];			//Address 0x80-8F
			uint16_t MediaBER[8];			//Address 0x90-9F
		};

		//For SNR
		struct{
			//Little Endian
			/*SNR is encoded as a 16-bit unsigned integer in units of 1/256 dB.
			For example, a value of 1380h will be interpreted as an SNR of 19.5 dB.
			*/
			uint16_t HostSNR[8];	//Address 0x80-8F
			uint16_t MediaSNR[8];	//Address 0x90-9F
		};
	};
}PAGE14_DIAGNOSTIC_MAP;

//VDM======================================================================
//v11.16 VDM
typedef struct
{
	uint8_t Cfg_Data[128];
}_VDM_CONFIG;	//Page 20h-23h, Parameter implement define

typedef struct
{
	uint16_t RT_Value[64];
}_VDM_REAL_TIME;//Page 24h-27h, Real time Parameter

typedef struct
{
	uint16_t VDM_TH[16][4];
}_VDM_THRESHOLD;//Page 28h-2Bh

typedef struct
{
	uint8_t VDM_Flag[128];
}_VDM_AW;//Page 2Ch

typedef struct
{
	uint8_t VDM_Mask[128];
}_VDM_MASK;//Page 2Dh

typedef struct
{
	unsigned char Page_Support;				//128 / 0x80
	unsigned char Fine_Interval_Length_MSB;	//129 / 0x81
	unsigned char Fine_Interval_Length_LSB;	//130 / 0x82
	unsigned char Reserved_Data1[13];		//131-143 / 0x83-0x8F
	unsigned char Latch_Request;			//144 / 0x90
	unsigned char Latch_Done_or_Clear;		//145 / 0x91
	unsigned char Reserved_Data2[110];		//146-255 / 0x92-0xFF
}_VDM_CONTROL;//Page 2Fh

// typedef struct
// {
// 	unsigned char VDM_Page_support;			//128 / 0x80
// 	unsigned char Interval_Length_MSB;		//129 / 0x81
// 	unsigned char Interval_Length_LSB;		//130 / 0x82
// 	unsigned char RESERVED1[13];			//131-143 / 0x83-8F
// 	unsigned char Latch_Request;			//144 / 0x90
// 	unsigned char Latch_operate;			//145 / 0x91
// 	unsigned char RESERVED2[110];			//146-255 / 0x92-0xFF
// }PAGE2F_MEMORY_MAP;//Page 28-2B

typedef struct
{
	unsigned char alarm_data[128];
}Alarm_VDM;//Page 2Ch

typedef struct
{
	unsigned char Mask_Alarm_data[128];
}Mask_VDM;//Page 2Dh


//CDB======================================================================
//v1.16 CDB
typedef struct
{
	uint16_t CMD_Code;		//Address:128-129 0x80-0x81
	uint16_t EPL_Len;		//Address:130-131 0x82-0x83
	uint8_t LPL_Len;		//Address:132	0x84
	uint8_t CdbChkCode;		//Address:133	0x85
	uint8_t RLPL_Len;		//Address:134	0x86
	uint8_t RLPLChkCode;	//Address:135	0x87
	uint8_t LPL_Data[120];	//Address:136-255	0x88-FF
}PAGE9F_MEMORY_MAP;//Page 28-2B and Bank 0-3

typedef struct
{
	uint8_t EPL_Data[128];
}PAGEA0_AF_MEMORY_MAP;


//Page 15==================================================================
//CMIS4.1 page15 Timing Characteristics
typedef struct
{
	uint8_t RSVD[96];
	uint16_t Data_Path_Rx_Latency[8];
	uint16_t Data_Path_Tx_Latency[8];

}PAGE15_MEMORY_MAP;




extern LOWER_MEMORY_MAP		LOWER_MEMORY;
extern LOWER_DDMI_MAP		LOWER_DDMI;
extern uint8_t				UPPER_MEMORY[128];
extern uint8_t				PAGE00_MEMORY[128];
extern PAGE01_MEMORY_MAP	PAGE01_MEMORY;
extern PAGE02_MEMORY_MAP	PAGE02_MEMORY;
extern uint8_t				PAGE03_MEMORY[128];
extern PAGE10_MEMORY_MAP	PAGE10_MEMORY;
extern PAGE11_MEMORY_MAP	PAGE11_MEMORY;
extern PAGE11_DDMI_MAP		PAGE11_DDMI;
extern PAGE13_MEMORY_MAP	PAGE13_MEMORY;
extern PAGE14_MEMORY_MAP	PAGE14_MEMORY;//Assign two page for data update coherency.
extern PAGE14_DIAGNOSTIC_MAP	PAGE14_DIAGNOSTIC[4];//PAGE14_DIAGNOSTIC[0] for host side,
													 //PAGE14_DIAGNOSTIC[1] for line side,
													 //PAGE14_DIAGNOSTIC[2] for BER
													 //PAGE14_DIAGNOSTIC[3] for SNR
extern PAGE14_DIAGNOSTIC_MAP	LATCHED_PAGE14_DIAGNOSTIC[3];

extern PAGE15_MEMORY_MAP PAGE15_MEMORY;//CMIS4.1 page15 Timing Characteristics


//Flash define ============================================================
extern const uint8_t PAGE00_MEMORY_FACTORY_SETTING[128];
extern const uint8_t PAGE01_MEMORY_FACTORY_SETTING[128];
extern const uint8_t PAGE02_MEMORY_FACTORY_SETTING[128];
extern const uint8_t PAGE03_MEMORY_FACTORY_SETTING[128];

extern const uint8_t Flash_PAGE15_Timing_Characteristics[128];

extern const uint8_t PAGE13_MEMORY_DEFAULTS[128];		//v1.16 CDB
extern const uint8_t Flash_PAGE28_VDM_Threshold[128];	//v11.16 VDM
extern const uint8_t Flash_PAGE29_VDM_Threshold[128];	//v11.16 VDM
extern const uint8_t Flash_PAGE2A_VDM_Threshold[128];	//v11.16 VDM
extern const uint8_t Flash_PAGE2B_VDM_Threshold[128];	//v11.16 VDM

//Flash backup define ============================================================
extern const uint8_t PAGE00_MEMORY_BACKUP[128];
extern const uint8_t PAGE01_MEMORY_BACKUP[128];
extern const uint8_t PAGE02_MEMORY_BACKUP[128];
extern const uint8_t PAGE03_MEMORY_BACKUP[128];

//EEPROM Page address
#define PAGE00_EEPROM_DEFAULTS	0x000
#define PAGE01_EEPROM_DEFAULTS	0x080
#define PAGE02_EEPROM_DEFAULTS	0x100
#define PAGE03_EEPROM_DEFAULTS	0x180
#define PAGE15_EEPROM_DEFAULTS	0x200
#define PAGE28_EEPROM_DEFAULTS	0x280

#endif /* INC_MAP_MSA_H_ */
