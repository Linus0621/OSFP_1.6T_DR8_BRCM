/*
 * MAP_SRAM.h
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_MAP_SRAM_H_
#define INC_MAP_SRAM_H_

#include "main.h"
#include "OptionFunction.h"

typedef struct
{
/***********************Password Enable***************************/
		uint8_t PWD_EN;                    //Address 0x80
		uint8_t RSV1[3];                   //Address 0x81-83
/***********************Password Enable***************************/


/**************************Password*******************************/
		uint8_t hostPassword[4];           //Address 0x84-87	//if [0x80].b0 is enable
		uint8_t user1Password[4];          //Address 0x88-8B	//if [0x80].b1 is enable
		uint8_t user2Password[4];          //Address 0x8C-8F	//if [0x80].b2 is enable
		uint8_t user3Password[4];          //Address 0x90-93	//if [0x80].b3 is enable
		uint8_t user4Password[4];          //Address 0x94-97	//if [0x80].b4 is enable
		uint8_t user5Password[4];          //Address 0x98-9B	//if [0x80].b5 is enable
		uint8_t user6Password[4];          //Address 0x9C-9F	//if [0x80].b6 is enable
/**************************Password*******************************/
		uint8_t RSV2[86];                  //Address 0xA0-F5

/*************************Access Area*****************************/
		uint8_t user6AccessArea;           //Address 0xF6
		uint8_t user5AccessArea;           //Address 0xF7
		uint8_t user4AccessArea;           //Address 0xF8
		uint8_t user3AccessArea;           //Address 0xF9
		uint8_t user2AccessArea;           //Address 0xFA
		uint8_t user1AccessArea;           //Address 0xFB
		uint8_t hostAccessArea;            //Address 0xFC
/*************************Access Area*****************************/

		uint8_t checkSum;                  //Address 0xFD
		uint8_t RSV3[2];                   //Address 0xFE-FF

} PASSWORD_PAGE_MAP;


typedef struct
{
	int16_t Compare_Level[16];   //Address 0x80-9F
	int16_t Level[16];           //Address 0xA0-BF

	uint8_t Implement;           //Address 0xC0
	uint8_t RSVD;				 //Address 0xC1

	int16_t Level_2[15];         //Address 0xC2-DF	//For pre2, post2
	int16_t Level_3[15];         //Address 0xE0-FD	//For post3

	uint8_t RSVD2[2];
} CTLE_MAP;

typedef struct
{
	int16_t Compare_Level[64];   //Address 0x80-9F
} MxL_CTLE_MAP;

typedef struct //Table 0xE4 Flash mapping
{
	//Voltage__0x80-0x93
		//MCU 3.3V
		int16_t MCU_VCC_OFFSET;				//Address 0x80-81
		uint8_t MCU_VCC_SCALEM;				//Address 0x82
		uint8_t MCU_VCC_SCALED;				//Address 0x83

		//TRX 3.3V	-- no use anymore
		int16_t TRX_VCC_OFFSET;				//Address 0x84-85
		uint8_t TRX_VCC_SCALEM;				//Address 0x86
		uint8_t TRX_VCC_SCALED;				//Address 0x87

		//3.875V	-- no use anymore
		int16_t VDD_OFFSET;					//Address 0x88-89
		uint8_t VDD_SCALEM;					//Address 0x8A
		uint8_t VDD_SCALED;					//Address 0x8B

		//1.6V   	-- no use anymor
		int16_t TX_VCCL_OFFSET;				//Address 0x8C-8D
		uint8_t TX_VCCL_SCALEM;				//Address 0x8E
		uint8_t TX_VCCL_SCALED;				//Address 0x8F

		//1.6V	-- no use anymore
		int16_t RX_VCCL_OFFSET;				//Address 0x90-91
		uint8_t RX_VCCL_SCALEM;				//Address 0x92
		uint8_t RX_VCCL_SCALED;				//Address 0x93

	//Temp__0x94-0xA7
		uint8_t TempSelect;					//Address 0x94
											//bit0 : 0 = Ext_Thermistor, 1 = Inter_MCU.
											//bit1 : 0 = One slope, 1 = Three slope

		//for GUI use, FW no use this
		//These 3 temp. are used by BIAS & MOD LUT
		int8_t LowTemp;						//Address 0x95
		int8_t NormalTemp;					//Address 0x96
		int8_t HighTemp;					//Address 0x97

		//These 3 temp. are used by different calibration value
		int16_t TEMP_OFFSET1;				//Address 0x98-99		//low Temp slope
		uint8_t TEMP_SCALE1M;				//Address 0x9A
		uint8_t TEMP_SCALE1D;				//Address 0x9B
		int16_t TEMP_OFFSET2;				//Address 0x9C-9D		//room Temp slope
		uint8_t TEMP_SCALE2M;				//Address 0x9E
		uint8_t TEMP_SCALE2D;				//Address 0x9F
		int16_t TEMP_OFFSET3;				//Address 0xA0-A1		//high Temp slope
		uint8_t TEMP_SCALE3M;				//Address 0xA2
		uint8_t TEMP_SCALE3D;				//Address 0xA3

		int16_t NegativeThreshold;			//Address 0xA4-A5
		int16_t UpperThreshold;				//Address 0xA6-A7

	//Rx LOS__0xA8-C8
		uint16_t  LOSAssert[8];            //Address 0xA8-B7
		uint16_t  LOSDeAssert[8];          //Address 0xB8-C7

		uint8_t LOSSelect;                 //Address 0xC8
		//LOSSelect => 0 Read From Device (Default), LOSSelect => 1 Compare ADC Result

	//tag__0xC9
		uint8_t tag;                       //Address 0xC9

	//Reservede_0xCA-CB
		uint16_t RSVD_0xCA;					//Address 0xCA-CB

	//Initmode + PMIC Control__0xCC-D9
	uint32_t InitMode_PIN;				//Address 0xCC~0xCF
	uint32_t InitMode_PIN_Threshould;	//Address 0xD0~0xD3
	uint16_t PMIC_0p9V;					//Address 0xD4-D5
	uint16_t PMIC_0p75V;				//Address 0xD6-D7
	uint16_t PMIC_1p8V;					//Address 0xD8-D9
	uint16_t PMIC_RSVD;					//Address 0xDA-DB


	//DAC__0xDA-DD  , for control TIA OP Voltage
	uint16_t AmpCtrl_1;					//Address 0xDC-DD
	uint16_t AmpCtrl_2;                 //Address 0xDE-DF

	union //Address 0xE0-E3
	{
		uint32_t BOD33_Data;
		struct
		{
			/* word 0*/
			uint32_t BOD33_DIS:1;       /* bit: 0 */
			uint32_t BOD33USERLEVEL:8;  /* bit: 8:1 */
			uint32_t BOD33_ACTION:2;    /* bit: 10:9 */
			uint32_t BOD33_HYST:4;      /* bit: 14:11 */
			uint32_t :17;
		};
	}BOD33_SET;

	uint16_t R_current_ICC1;			//Address 0xE4-E5
	uint8_t PMIC_CGF[4];				//Address 0xE6-E9
	uint16_t R_current_ICC2;			//Address 0xEA-EB
	//for GUI use, FW no use this
	//These 3 temp. are used by VGA1 & VGA2 LUT
	int8_t VGA_LowTemp;						//Address 0xEC
	int8_t VGA_NormalTemp;					//Address 0xED
	int8_t VGA_HighTemp;					//Address 0xEE
	//These 3 temp. are used for GUI by TxEq LUT
	int8_t TxEq_LowTemp;					//Address 0xEF
	int8_t TxEq_NormalTemp;					//Address 0xF0
	int8_t TxEq_HighTemp;					//Address 0xF1
	uint8_t RSVD_E4_FF[14];					//Address 0xF2-FF

} CALIB_GLOBAL_MAP;

typedef struct
{
/************************TX CALIB***************************/
		uint32_t TXP_OFFSET[8];             //Address 0x80-9F

		int8_t   TXP_SCALEM[8];             //Address 0xA0-A7
		uint8_t TXP_SCALED[8];              //Address 0xA8-AF
/************************TX CALIB***************************/

/***********************BIAS CALIB**************************/
		int16_t BMON_OFFSET[8];             //Address 0xB0-BF

		uint8_t BMON_SCALEM[8];             //Address 0xC0-C7
		uint8_t BMON_SCALED[8];             //Address 0xC8-CF
/***********************BIAS CALIB**************************/

/************************RX CALIB***************************/
		int16_t RX_OFFSET[8];               //Address 0xD0-DF

		uint8_t RX_SCALEM[8];               //Address 0xE0-E7
		uint8_t RX_SCALED[8];               //Address 0xE8-EF
/************************RX CALIB***************************/

		uint8_t RSVD_F0_FF[16];				//Address 0xF0-FF

} CALIB_CHANNEL_MAP;
typedef struct
{
/**********************TXP LOW CALIB************************/
		uint32_t TXP_LOW_OFFSET[8];         //Address 0x80-9F

		int8_t   TXP_LOW_SCALEM[8];         //Address 0xA0-A7
		uint8_t  TXP_LOW_SCALED[8];         //Address 0xA8-AF
/**********************TXP LOW CALIB************************/

/**********************TXP HIGH CALIB***********************/
		uint32_t TXP_HIGH_OFFSET[8];        //Address 0xB0-CF

		int8_t   TXP_HIGH_SCALEM[8];        //Address 0xD0-D7
		uint8_t  TXP_HIGH_SCALED[8];        //Address 0xD8-DF
/**********************TXP HIGH CALIB***********************/

		int16_t  NegativeThreshold;         //Address 0xE0-E1
		int16_t  UpperThreshold;            //Address 0xE2-E3

		uint8_t  TXPSelect;                 //Address 0xE4
		uint8_t	 RSVD_E5_EF[11];			//Address 0xE5-EF
/************************TXP CONST***************************/
		//變更TxP Calibration?��?，新增Const變數?��??�Calibration?��?修改?? y = ax + b + (MPD_ADC * Const).
		uint8_t TXP_CONST_SCALEM[8];         //Address 0xF0-F7
		uint8_t TXP_CONST_SCALED[8];         //Address 0xF8-FF
/************************TXP CONST***************************/
} CALIB_TXP_MAP;

typedef struct //page_0xE2 Flash mapping
{
	//W - Write and Read
	uint8_t	TINTEX;					//Address 0x80
	#if LUT_separate_for_1DAC
	uint8_t TINTEX_odd;				//Address 0x81
	#else
	uint8_t RSVD_81;				//Address 0x81
	#endif //LUT_separate_for_1DAC
	uint16_t P1V8_LDD_monitor;		//Address 0x82-83
	uint16_t VCC_DIG_monitor;		//Address 0x84-85
	uint16_t ExternalTemp_ADC;		//Address 0x86-87
	uint16_t RSSI_VALUE[8];			//Address 0x88-97
	int16_t	unCalTemperature;		//Address 0x98-99
	uint16_t TXMON_VALUE[8];		//Address 0x9A-A9

	uint8_t	PinControl[3];			//Address 0xAA-AB

	//uint8_t	Boot_DSP;				//Address 0xAC
	uint8_t	Manual;					//Address 0xAD

	uint8_t	I2C_disable;			//Address 0xAE
	uint8_t	DSP_API_EN;				//Address 0xAF

	uint8_t	cBIAS[8];				//Address 0xB0-B7
	uint8_t	cMOD[8];				//Address 0xB8-BF

	uint16_t DSP_P0V9;				//Address 0xC0-C1
	uint16_t DSP_P1V8;				//Address 0xC2-C3
	uint16_t DSP_P0V75;				//Address 0xC4-C5

	uint16_t MCU_VCC;				//Address 0xC6-C7
	uint8_t	DSP_I2C_FAIL;			//Address 0xC8
	uint8_t LDD_I2C_FAIL;			//Address 0xC9
	uint16_t MCheckSumApp;			//Address 0xCA-CB
	uint16_t LCheckSumApp;			//Address 0xCC-CD
	uint16_t MCheckSumAll;			//Address 0xCE-CF
	uint16_t LCheckSumAll;			//Address 0xD0-D1

	//0 = not change, 0x01 = Page0 change, 0x02 = Page1 change, 0x04 = Page2 change, 0x10 = code change
	uint8_t	ReadOrCalculated;		//Address 0xD2
	uint8_t	Now_State;				//Address 0xD3
									/*
										bit7 empty
										bit6 empty
										bit5 FlagSetting
										bit4 EXE_CMD

										bit3 MODULE_PWRDN_STATE
										bit2 MODULE_PWRUP_STATE
										bit1 MODULE_LOWPOWER_STATE
										bit0 MANUAL
									*/
	uint8_t POWERON_MODE;			//v00.11 add Address 0xD4	debug power on mode
	uint8_t	Keep_ModuleState;		//Address 0xD5	//no use

	//This is based on current channel selected by GUI.
	uint16_t Current_monitor_DSP;				//Address 0xD6-D7
	uint16_t P3V63_LDD_monitor;		//Address 0xD8-D9
	uint16_t P3V3_DC_monitor;		//Address 0xDA-DB
	uint8_t	VGA1_GAIN[8];			//Address 0xDC-E3
	uint8_t	VGA2_GAIN[8];			//Address 0xE4-EB
	uint16_t Current_monitor;		//Address 0xEC-ED
	uint16_t Current_monitor_ADC;	//Address 0xEE-EF	//no use
	uint8_t	TXD_STATUS;				//Address 0xF0

	uint8_t	flash_area;				//Address 0xF1

	uint8_t	OneRoundDone;			//Address 0xF2

	uint8_t  chkPolling;			//Address 0xF3		//v1.15 for page13
	uint32_t gateTimer[3];			//Address 0xF4-FF	//v1.15 for page13	 //v11.16 add

} DEBUG_MEMORY_MAP;



typedef struct
{
		uint8_t ACTIVE_CONTROL[8];

		uint8_t TX_ADAPTIVE_EQ_ENABLE;
		uint8_t TX_ADAPTIVE_EQ_RECALL[2];
		uint8_t TX_EQ[4];
		uint8_t TX_CDR_CONTROL;
		uint8_t RX_CDR_CONTROL;
		uint8_t RX_PRE_EQ[4];
		uint8_t RX_POST_EQ[4];
		uint8_t RX_AMPLITUDE[4];
} SI_SETTING_MAP;


typedef struct
{
		//These are real time status(without latch).
		uint16_t   allLatchSum[4];		//intL       [13:0]
										//intL(Power)[11:0]
										//intL(PRBS) [7:0]
										//intL(VDM)  [0]
		uint16_t   maskStatus[4];		//Mask       [13:0]
										//Mask(Power)[11:0]
										//Mask(PRBS) [7:0]	//page 13 0xCE~0xD5
										//Mask(VDM)  [7:0]	//8 parameter
		uint16_t   stateChangeStatus;	//CDB[15-14]  &  Module State change[8]    & Lane State change[7:0]
		uint8_t    VccTempStatus;		//VCC[7:4]                  & Temperature[3:0]
		uint8_t    AuxStatus[2];		//Aux2[7:4]                 & Aux1[3:0]
										//Vendor Defined[7:4]       & Aux3[3:0]
		uint8_t    TxFaultStatus;		//TX Fault[7:0]
		uint8_t	   TxEqFaultStatus;		//TX Adaptive EQ Fault[7:0]
		uint8_t    RxLosStatus;			//RXLOS[7:0]
		uint8_t    TxLosStatus;			//TXLOS[7:0]
		uint8_t    RxLolStatus;			//RXLOL[7:0]
		uint8_t    TxLolStatus;			//TXLOL[7:0]

		uint8_t    HTxStatus;
		uint8_t    LTxStatus;


		uint8_t	   TxPowerStatus[4];	//TX Power Low Alarm[1]  & TX Power High Alarm[0]
										//TX Power Low Warn[3]   & TX Power High Warn[2]
		uint8_t    TxBiasStatus[4];		//TX Bias Low Alarm[1]   & TX Bias High Alarm[0]
										//TX Bias Low Warn[3]    & TX Bias High Warn[2]
		uint8_t    RxPowerStatus[4];	//RX Power Low Alarm[1]  & RX Power High Alarm[0]
										//RX Power Low Warn[3]   & RX Power High Warn[2]

		//CMIS4.1 Rx output status
		uint8_t	   OutputStatusRx;
		uint8_t	   RxOutputStatusChanged;

		uint8_t LossReferenceClockStatus;		//Loss[7]
		uint8_t HostChkGatingStatus;			//Host side checker gating complete[7:0]
		uint8_t MediaChkGatingStatus;			//Media side checker gating complete[7:0]
		uint8_t HostGenLOLStatus;				//Host side generator LOL[7:0]
		uint8_t MediaGenLOLStatus;				//Media side generator LOL[7:0]
		uint8_t HostChkLOLStatus;				//Host side checker LOL[7:0]
		uint8_t MediaChkLOLStatus;				//Media side checker LOL[7:0]

		//For VDM page 0x2C A/W Flag			//v11.16 add
		uint8_t Parm_AW[12];					//Additional Monitor Alarm/Warning

} MSA_FLAG_MAP;


typedef struct
{
		uint8_t AppRate[2];

		uint8_t MODIFY_DATAPATH;
		uint8_t MODIFY_TX_POLARITY_FLIP;

		uint8_t MODIFY_TX_DIS;
		uint8_t MODIFY_TX_SQ;
		uint8_t MODIFY_TX_FORCE_SQ;

		uint8_t MODIFY_RX_POLARITY_FLIP;
		uint8_t MODIFY_RX_DIS;
		uint8_t MODIFY_RX_SQ;

		uint8_t MODIFY_TX_EQ_ADAPTION_FREEZE;	//v00.05 add

		uint8_t SET0_APPLY_FLAG;//此Flag 並未?�CMIS ?�能, ?�FW ?�能, ?��?記�??��? 使用Apply Sram 1/2 ?�??

		uint8_t SET0_SET_APPLY_INIT_1;	//Apply Sram 1/2 ?�??
		uint8_t SET0_SET_APPLY_IMME_1;	//Apply Sram 1/2 ?�??
		uint8_t SET0_SET_APPLY_INIT_2;	//Apply Sram 1/2 ?�??
		uint8_t SET0_SET_APPLY_IMME_2;	//Apply Sram 1/2 ?�??

		uint8_t MODIFY_SET0_APPLICATION;
		uint8_t SET0_SET_CH;

		uint8_t SW_F0;//bit:[1]TxSQ;bit:[0]LPmode

		//for page 13/14
		uint8_t MODIFY_HOST_SIDE_GEN;		//page 13/14 use
		uint8_t MODIFY_MEDIA_SIDE_GEN;		//page 13/14 use
		uint8_t MODIFY_HOST_SIDE_CHK;		//page 13/14 use
		uint8_t MODIFY_MEDIA_SIDE_CHK;		//page 13/14 use
		uint8_t MODIFY_PRBS_FROM_MSAPAGE;	//page 13/14 use

		uint8_t Line_PRBS_Clear;			//page 13/14 use
		uint8_t Host_PRBS_Clear;			//page 13/14 use
		uint8_t Line_PRBS_Latch;			//page 13/14 use
		uint8_t Host_PRBS_Latch;			//page 13/14 use

		uint8_t MODIFY_HOST_SIDE_CHK_delay;	//page 13/14 use
											//while page 13 "HRx" checker enable, set this byte = 1 in PRBSTemp[2]
											//but no use now
		uint8_t MODIFY_MEDIA_SIDE_CHK_delay;//page 13/14 use
											//bit 2~0 is the counter
											//while page 13 "LRx" checker enable, set this byte = 1 in PRBSTemp[3]
											//and auto +1 in App_DSPControl every 1 second

		uint8_t pastTimer[3];//Index0 for media side checker,
		                     //     1 for host side checker
							 //     2 for VDM


		uint8_t Modify_Global_rule;
		uint8_t Modify_LRX_rule;
		uint8_t Modify_HRX_rule;
		uint8_t Modify_LTX_rule;
		uint8_t Modify_HTX_rule;

		uint8_t Reconfig_DSP;

		uint8_t Modify_OperationMode;

		uint8_t DEFAULT_TX_POLARITY;//Host Rx
		uint8_t DEFAULT_RX_POLARITY;//Host Tx
		uint8_t DEFAULT_LTX_POLARITY;
		uint8_t DEFAULT_LRX_POLARITY;

		//V11.16, add flag for SNR Implement
		uint8_t MODIFY_SNR_READ;
		//V11.16,
		//Verify the PRBS Mode(0x01)
		//Host Input Loopback mode(0x02)
		//Media Input Loopback mode(0x04)
		uint8_t DSP_Mode_Verify;


		uint8_t VDM_Latch;				//for CMIS VDM Latch Request P2Fh:B144
		uint8_t VDM_Latch_Modify;		//v00.08 add for record the P2Fh:B144 has been changed

		//for Page 0xE8 Byte 0xEA Combo_use
		uint8_t I2C_DSP_M_STOP;	//v11.16 add to select the DSP debug En?		1 = En (default 0)
 		uint8_t VDM_Update_En;			//v11.16 add to select the VDM En?				0 = En (default 0)
		uint8_t	ZTE_App_En;				//G2 v00.01 add to select the I2C_Stretch En & Gray/precoder En?	1 = En (default 0)
		uint8_t ARISTA_App_En;			//v11.20 add for define ARISATA App function	1 = En (default 0 for standard)
		uint8_t DSP_Operation_mode_load_from_Flash_En;//2020.01.15 add, v11.30		1 = En (default 0 for normal use, 1 = debug)
										//if = 1 indicate this is the debug mode, the setting will load from laost time write
										//if = 0 ,will ignore the last time setting and load the default value

		uint8_t DataPathCheckPostponed;	//if active, enter Checkvalid will be postponed
										//if ApplyInit Assert & DataPath not in Deactivacted
										//?��?修正??Datapath active ?�?��?設�? Apply 要�?往上�??��???DataPathInit, ?�設定此Flag

		uint8_t COB_DSP;				//v00.13 add for COB need enable DSP		1 = En (default 0)
										//this is quick switch to turn on/off DSP after reset/POR

		uint8_t update_DSP_info;

		uint8_t VDM_LRQ_Latch;
		uint8_t VDM_1sec_done;		//2019.09.25, for copy VDM SNR data to 13/14 SNR

		uint8_t RPC_POR_INI_BEFORE_ROUTINE;	//2019.01

		//2020.01.09, v11.27 add, for record the last time Pattern for Page 13
		uint8_t pre_HTx_Pattern[8];
		uint8_t pre_LTx_Pattern[8];
		uint8_t pre_HRx_Pattern[8];
		uint8_t pre_LRx_Pattern[8];
		uint8_t pre_PAGE13_MEMORY_MediaChecker_Enable;
		uint8_t pre_PAGE13_MEMORY_HostChecker_Enable;
		uint8_t pre_AGE13_MEMORY_MediaGenerator_Enable;
		uint8_t pre_PAGE13_MEMORY_HostGenerator_Enable;

		//2020.01.10, v11.29 add
		uint8_t if_reconfigDSP_has_I2C_interrupt;
		//uint8_t if_Reset_Error_info_B177_b5_has_I2C_interrupt;	//no use

		//2020.08 add for PMIC control use
		uint8_t PMIC_Voltage_Change_Flag;
		uint8_t PMIC_Buck_En_channel;

		uint8_t Set_Manual_mode;

		#if DSP_FEC_Monitor
		uint8_t FEC_LRx_En_flag;
		uint8_t FEC_HRx_En_flag;
		#endif	//DSP_FEC_Monitor
#if (CUSTOMER == STANDARD)//?�兩?�flag?�ZTE?��??�拿?��?但是MSFT?��??�拿?��??�影?�live update ??commit，�?以Standard?��?�?
		//2020.09.14, G2_v00.01 add for ZTE setting and reconfig DSP
		//2021.05.12 for new customer request, no more use
		uint8_t ZTE_App_reconfigDSP;	//force DSP reconfig if ZTE setting has changed
		uint8_t ZTE_App_pre_setting;	//record the last time setting
#endif

		uint8_t CDB_Live_update_reset_Flag; //0x01 for live update, 0x02 for full reset update.

		uint8_t CDB_DSP_Reset_Flag;			//2020.10.18 ?��?�?CMD_010A使用, ?�為1, ?��??�相?�flag

		uint8_t pre_DataPath_State[4];		//2020.10.22 ?�P10:143 DataPathInit ?��??? ?��??��??��??��???  ?��?�?SI per channel error 辨別使用

		uint8_t I2C_M_STOP;

		uint8_t	CDB_0109_Modify_Flag;			//v00.09 add if CDB_0109 has been call, then need back to main routine execute
		uint8_t CDB_0109_back_up[128];			//v00.09 add for back up command

		uint8_t VDM_Latch_clean_Done_for_CDB_PM_clear_all_Flag;	//v00.10 add for record if the VDM Latch has clear, then CDB_PM also need clear if the MODE in link
		uint8_t CDB_PM_clean_for_VDM_clear_all_Flag[128];	//v00.10 add for record if the CDB_PM is in link mode and reset , then need clear the mapping VDM item

		//v00.06 add
		uint32_t Init_Buffer;		//temp buffer to save AND result
		uint32_t Init_Threshould;	//temp buffer to save Threshold
		uint8_t pre_Init_PIN;		//Save previous PIN Level

		//uint8_t PMIC_CFG3_MODIFT;	//v00.13 add for debug

		uint8_t TxControl_pre_txDisBuf14;	//v00.21 add for record the pre TxP Turn on status, 0 = on,  1 = tx enable
		uint8_t TxControl_pre_txDisBuf58;

		//uint8_t check_dsp_work_counter;		//debug

		int16_t cMOD_change_counter[8];		//v00.21 add for counter the cBias want to change loop times
		int16_t cBIAS_change_counter[8];	//v00.21 add for counter the cBias want to change loop times

		uint32_t Sum_RSSI[8];				//v00.21 add for RSSI moving average, must save here for live update data backup
		uint16_t RSSI_Array[8][8];			//v00.21 add for RSSI moving average

		uint8_t I2C_M_En_debug;					//v00.17 add for check if I2C_M will effect BER or not
		uint8_t tracking_code_for_DSP_Status;	//v00.17 add for tracking DSP Status for link down use
		uint8_t EEPROM_EN;                   //For EEPROM use

		uint8_t i2c_lower_mark;				//v00.25a add for solve the lower page roller over without send addre in second command

		uint8_t PRBS_timer_flag[2];

		uint8_t HostPRBSGen_En;
		uint8_t MediaPRBSGen_En;
		//======MaxLinear DSP Use Start======//
		uint8_t reconfig_LoopBack;
		uint8_t PRBS_Reset_Err_Inf_Host;
		uint8_t PRBS_Reset_Err_Inf_Media;
		//======MaxLinear DSP Use End======//
		uint8_t ReInitLDD;
		uint8_t TIA_Read_All;	//bit 0: TIA1(die 0) / bit 1: TIA2(die 1)
		uint8_t TIA_Initial;	//bit 0: TIA1(die 0) / bit 1: TIA2(die 1)
		uint8_t AD5593R_1_Act;
		uint8_t AD5593R_2_Act;
		uint8_t LDD_Act;
} USER_INT_MAP;

typedef struct {
	uint8_t VDAC_CMD;
	union{
		uint8_t CMD;
		struct{
			uint8_t LOWER 			:1;//0x01
			uint8_t DP_STATE 		:1;//0x02
			uint8_t PRBS 			:1;//0x04
			uint8_t VDM 			:1;//0x08
			uint8_t DSP			 	:1;//0x10
			uint8_t EML 			:1;//0x20
			uint8_t TIA 			:2;//0x40
		}CMD_IS;
	}EXECUTE;

	uint8_t B2_MODIFY_TIAX;
	uint8_t B3_MODIFY_TIAY;
	uint8_t B4_MODIFY_TIA_GLOBAL;
	uint8_t B5_MODIFY_LDD1;
	uint8_t B6_MODIFY_LDD2;
	uint8_t B7_MODIFY_LDD_GLOBAL;
	uint8_t E5_SIP_ADC_SENSE;

	union{
		uint16_t CMD;
		struct{
			uint16_t Chip_Mode 		:1;
			uint16_t Polar_HTx 		:1;
			uint16_t Polar_HRx 		:1;
			uint16_t Polar_LTx 		:1;

			uint16_t Polar_LRx 		:1;
			uint16_t Host_Remote 	:1;
			uint16_t Line_Remote 	:1;
			uint16_t Host_Global 	:1;

			uint16_t Line_Global 	:1;
			uint16_t Lane_Swap		:1;
			uint16_t Polar_Loopback :1;
			uint16_t PMIC			:1;

			uint16_t SET_AVS_SLAVE_DISABLE	:1;
			uint16_t SET_AVS_SLAVE_ENABLE	:1;
			uint16_t SET_VDDM_SLAVE			:1;
			uint16_t SET_AVDD_SLAVE			:1;

		}CMD_IS;
	}B8_DSP_GLOBAL;

	union{
		uint8_t CMD;
		struct{
			uint8_t Chip_Mode 			:1;
			uint8_t Chip_Status 		:1;
			uint8_t Host_Lane_Status 	:1;
			uint8_t Line_Lane_Status 	:1;
			uint8_t Host_PRBS_Info		:1;
			uint8_t Line_PRBS_Info 		:1;
			uint8_t Lane_CTRL_Info 		:1;
			uint8_t PMIC		 		:1;
		}CMD_IS;
	}READ_DSP_INFO;

	union{
		uint8_t CMD;
		struct{
			uint8_t Host_Remote		:1;
			uint8_t Line_Remote		:1;
			uint8_t Host_Global 	:1;
			uint8_t Line_Global 	:1;
			uint8_t Polar_HTx		:1;
			uint8_t Polar_HRx		:1;
			uint8_t Polar_LTx		:1;
			uint8_t Polar_LRx		:1;
		}CMD_IS;
	}READ_DSP_POLAR_LPBK;

	union{
		uint8_t CMD;
		struct{
			uint8_t Lane0		:1;
			uint8_t Lane1		:1;
			uint8_t Lane2 		:1;
			uint8_t Lane3 		:1;
			uint8_t Lane4		:1;
			uint8_t Lane5		:1;
			uint8_t Lane6		:1;
			uint8_t Lane7		:1;
		}CMD_IS;
	}READ_DSP_HTX_INFO;

	union{
		uint8_t CMD;
		struct{
			uint8_t Lane0		:1;
			uint8_t Lane1		:1;
			uint8_t Lane2 		:1;
			uint8_t Lane3 		:1;
			uint8_t Lane4		:1;
			uint8_t Lane5		:1;
			uint8_t Lane6		:1;
			uint8_t Lane7		:1;
		}CMD_IS;
	}READ_DSP_HRX_INFO;

	union{
		uint8_t CMD;
		struct{
			uint8_t Lane0		:1;
			uint8_t Lane1		:1;
			uint8_t Lane2 		:1;
			uint8_t Lane3 		:1;
			uint8_t Lane4		:1;
			uint8_t Lane5		:1;
			uint8_t Lane6		:1;
			uint8_t Lane7		:1;
		}CMD_IS;
	}READ_DSP_LTX_INFO;

	union{
		uint8_t CMD;
		struct{
			uint8_t Lane0		:1;
			uint8_t Lane1		:1;
			uint8_t Lane2 		:1;
			uint8_t Lane3 		:1;
			uint8_t Lane4		:1;
			uint8_t Lane5		:1;
			uint8_t Lane6		:1;
			uint8_t Lane7		:1;
		}CMD_IS;
	}READ_DSP_LRX_INFO;
	union{
		uint8_t CMD;
		struct{
			uint8_t READ_HOST_SNR		:1;
			uint8_t READ_LINE_SNR		:1;
			uint8_t HOST_LANE_CTRL 		:1;
			uint8_t LINE_LANE_CTRL 		:1;
			uint8_t RSVD				:4;
		}CMD_IS;
	}B9_DSP_LANE_STATUS;

	struct
	{
		union{
			uint16_t content;
			struct {
				uint16_t serdes_eye_margin_switch   : 1;
				uint16_t ignore_fault               : 1;
				uint16_t tx_afe_power               : 1;
				uint16_t rx_afe_power               : 1;
				uint16_t tx_suspend_resume          : 1;
				uint16_t rx_suspend_resume          : 1;
				uint16_t tx_electric_idle           : 1;

				uint16_t tx_data_path               : 1;
				uint16_t rx_data_path               : 1;
				uint16_t tx_squelch                 : 1;
				uint16_t rx_squelch                 : 1;
				uint16_t tx_lane_cfg_reset          : 1;
				uint16_t rx_lane_cfg_reset          : 1;
				uint16_t tx_datapath_power          : 1;
				uint16_t rx_datapath_power          : 1;
				uint16_t reserved                   : 1;
			}is;
		}host;
		union{
			uint16_t content;
			struct {
				uint16_t serdes_eye_margin_switch   : 1;
				uint16_t ignore_fault               : 1;
				uint16_t tx_afe_power               : 1;
				uint16_t rx_afe_power               : 1;
				uint16_t tx_suspend_resume          : 1;
				uint16_t rx_suspend_resume          : 1;
				uint16_t tx_electric_idle           : 1;

				uint16_t tx_data_path               : 1;
				uint16_t rx_data_path               : 1;
				uint16_t tx_squelch                 : 1;
				uint16_t rx_squelch                 : 1;
				uint16_t tx_lane_cfg_reset          : 1;
				uint16_t rx_lane_cfg_reset          : 1;
				uint16_t tx_datapath_power          : 1;
				uint16_t rx_datapath_power          : 1;
				uint16_t reserved                   : 1;
			}is;
		}line;
	}LANE_CTRL;

	uint8_t BA_DSP_HOST_PRBS;
	uint8_t BB_DSP_LINE_PRBS;

	uint8_t BC_DSP_HISTOGRAM;
	union{
		uint8_t CMD;
		struct{
			uint8_t init	:1;
			uint8_t deinit	:1;
			uint8_t get_info:1;
			uint8_t clear	:1;
			uint8_t rsvd	:3;
			uint8_t fec_flag:1;
		}CMD_IS;
	}BD_FEC_MON;

	uint8_t BF_DSP_BER;
	struct{
		uint8_t RX;
		uint8_t TX;
	}Dx_DSP_HOST_TRX_CONFIG;

	struct{
		uint8_t RX;
		uint8_t TX;
	}Dx_DSP_LINE_TRX_CONFIG;


	struct{
		uint8_t	EX_FLASH		:4;
		uint8_t EX_EEPOROM		:4;
	}WRITE;

	uint8_t FLASH_ITEM;
	uint8_t Clear_ON_Read;
	uint8_t COR_START;
	uint8_t COR_END;

} I2C_S_FLAG_MAP;

//CMIS4.0_190515, Set up a new structure for StateMachine(SM)
typedef struct
{
	//Transition Signal for Module State Machine
	uint8_t LowPwrS;
	uint8_t LowPwrExS;
	//Transition Signal for DataPath State Machine
	uint8_t DataPathDeinitS;
	uint8_t DataPathReDeinitS;
	uint8_t DataPathDeactivateS;

	//Buffer to save the datapath number
	uint8_t Dp_counts;
	//Buffer to save the Lane Groups for one DataPath (Max:8 DataPaths)
	uint8_t Dp_Group[8];
	//Buffer to save the Start lane & Host lane Numbers(Bit[7~4]:Start lane ; Bit[3~0]:lane numbers)
	uint8_t Dp_Group_data[8];
	//Buffer to save Baud rate setting. 20210810 Eric add
	uint8_t DSP_Protocol[8];

	//Buffer to record the Tx states(1:Tx on, 0:Tx off)
	uint8_t Tx_temp;
	//Buffer to record the Tx Squelch states(1:Tx Squelch on, 0:Tx Squelch off)
	uint8_t Tx_Sq;
	//Flag Buffer to record Module Mode
	uint8_t Pave_OMA;
	//This Byte is a temp Byte used for Apply Init, record the current Initiated lanes(Accepted)
	uint8_t Datapath_Init;
	//This Byte is a temp Byte used for (Set 0 Apply DataPathInit)Write Only
	uint8_t Apply_Init;
	//Used to record PAVE LOS Mute Channel
	uint8_t Mute_Lanes ;

	//Flag to Verify the Module has been to DataPathActivated or not
	uint8_t Once_Tx_on;

	//lane in deactivated
	uint8_t ChState;

	//For apply unused lane change state to DPDeactivated. 20210701
	uint8_t apply_unused;

	uint8_t DSP_datapath_reconfig;

	uint8_t Apply_Init_CMIS4P0;

}State_Machine_Reg;


//v1.16 CDB
typedef struct
{
	uint8_t CDB_Command[2];		//Address 0x80-81	//CDB Command MSB/LSB
	uint8_t	EPL_Length[2];		//Address 0x82-83	//EPL Length
	uint8_t LPL_Length;			//Address 0x84		//LPL Length
	uint8_t CdbChkCode;			//Address 0x85		//one's complement from byte 128~135+LPL_Length
	uint8_t RLPLLen;			//Address 0x86		//Response LPL/EPL Length from module
	uint8_t RLPLChkCode;		//Address 0x87		//Responses LPL/EPL one's complement from module
	uint8_t LPL[120];			//Address 0x88-FF	//LPL data, max = 120 Byte
}CDB_Messaging_MAP;



//CDB_Flag
typedef struct
{
	uint8_t LIVE_UPDATE_KEY[16];    //Live update reset keywords v00.09
	uint8_t B10_7F[112];			//0x10~7F_Reserved
	uint8_t B80_EF[112];			//0x80~EF_Reserved

	uint8_t FW_CDB_RUN_INFO[5];		//0xF0~F4

	uint8_t BF5_F7[3];				//0xF5~F7 no use

	uint8_t Reset_Hitless_En;		//0xF8, ?��?表示CMD_0109 ?�Run mode reset 模�?, ?�為1, �?�� hitless,
									//?��?機�?始�?完�?�?

	uint8_t DSP_Reset_Mode;			//0xF9, ?��??��????��?DSP ?�?��? reset , ?��? Soft_reset?�種

	uint8_t BF9_FF[2];				//0xFA~FB

	uint8_t Host_PW[4];				//0xFC~FF, ?��?�?CMD_0109 Run mode ?�份密碼使用
}ST_CDB_Reset_Flag;


/******************************************LDD MAP Start***********************************************/
typedef struct
{	//Register Page Broadcast : 0Fh, Channel : 10h-13h
	uint8_t CHANNEL_POWERDOWN;				//Register address : 0x00
	uint8_t	VGA1_Gain_Stg;					//Register address : 0x01
	uint8_t VGA1_Gain_Change;				//Register address : 0x02
	uint8_t	VGA1_Bandwidth;					//Register address : 0x03
	uint8_t	VGA2_Gain_Stg;					//Register address : 0x04
	uint8_t	VGA2_Gain_Change;				//Register address : 0x05
	uint8_t	VGA2_Bandwidth;					//Register address : 0x06
	uint8_t	Input_Differential_Termination; //Register address : 0x07
	uint8_t	VGA_DCD_VCM;					//Register address : 0x08
	uint8_t	LOS_Config;						//Register address : 0x09
	uint8_t	DRIVER_MUTE_CONTROL;			//Register address : 0x0D
	uint8_t	RVCSEL;							//Register address : 0x10
	uint8_t	IBIAS;							//Register address : 0x11
	uint8_t	IBURNIN;						//Register address : 0x12
	uint8_t	OUTPUT_STAGE_TAIL_CURRENT;		//Register address : 0x14
	uint8_t	EQ_VGA_Gain_Range;				//Register address : 0x15
	uint8_t	EQ_Range;						//Register address : 0x16
	uint8_t	DRIVER_PK_AVG_SEL;				//Register address : 0x17
	uint8_t	CHANNEL_TO_ADC;					//Register address : 0x18

}LDD_CHANNEL_MAP;

typedef struct
{
	//No need load from flash default
	uint8_t	LOS_OUT;			//Register address : 0x0C
	uint8_t DRIVER_FAULT_ALARM;	//Register address : 0x0E
	uint8_t	DRIVER_FAULT_CLEAR;	//Register address : 0x0F
}LDD_CHANNEL_READ_MAP;

typedef struct //page_0xB2 define
{
	int8_t	Temperature[11];	//0x80-0x8A	temperature change point
	uint8_t RSVD[5];			//0x8B-0x8F
	uint8_t	LUT_EN;				//0x90			VGA Gain LUT enable
	uint8_t	Temp_point;			//0x91			Number of change point. up to 11 point.
	uint8_t RSVD2[14];			//0x92-0x9F

	uint8_t VGA1_LUT[4][12];	//0xA0-0xCF	VGA1 ch1-4 LUT

	uint8_t VGA2_LUT[4][12];	//0xD0-0xFF	VGA1 ch1-4 LUT


}LDD_VGA_LUT;



/******************************************LDD MAP End***********************************************/
/******************************************TIA MAP Start***********************************************/
typedef struct
{	//Register Page Broadcast : 1Fh, Channel : 20h-23h
	uint8_t OUTPUT_EQUALIZER;		//Register address : 0x00
	uint8_t REFERENCE_SWING;		//Register address : 0x02
	uint8_t HIGH_FREQ_EQ;			//Register address : 0x05
	uint8_t TUNE_REF_SEL_REF_LOW;	//Register address : 0x0A
	uint8_t LOS_THRESH_HYST;		//Register address : 0x19
	uint8_t LOS_THRESH;				//Register address : 0x1A
	uint8_t AGC_VALUE_LOWER_BYTE;	//Register address : 0x90
	uint8_t AGC_VALUE_UPPER_BYTE;	//Register address : 0x91
	uint8_t AGC_FILTER_0;			//Register address : 0x92
	uint8_t AGC_AVERAGED_UP_DN;		//Register address : 0xA6
	uint8_t DCD_VALUE_LOWER_BYTE;	//Register address : 0xB0
	uint8_t DCD_VALUE_UPPER_BYTE;	//Register address : 0xB1
	uint8_t DCD_FILTER_0;			//Register address : 0xB2
	uint8_t DCD_AVERAGED_UP_DN;		//Register address : 0xC6
	uint8_t BIAS_VALUE_LOWER_BYTE;	//Register address : 0xD0
	uint8_t BIAS_VALUE_UPPER_BYTE;	//Register address : 0xD1
	uint8_t BIAS_FILTER_0;			//Register address : 0xD2
	uint8_t BIAS_AVERAGED_UP_DN;	//Register address : 0xE6
	uint8_t FILTER_LOCK_FREEZE;		//Register address : 0xF8
}TIA_CHANNEL_MAP;

//TIA FAE support
typedef struct
{
	uint8_t BW_Set;				//Register address : 0x57
}TIA_BW_Set_MAP;
typedef struct
{
	uint8_t BW_Manual;				//Register address : 0xF4
}TIA_BW_Manual_MAP;
typedef struct
{
	uint8_t AutoMode_AGC_Min_UpperByte;
	uint8_t AutoMode_AGC_Min_LowerByte;
	uint8_t ManualMode_AGC_Min_UpperByte;
	uint8_t ManualMode_AGC_Min_LowerByte;
}TIA_AGC_Min_MAP;
typedef struct
{
	uint8_t Gain_Mode;
	uint8_t Gain_Value;
}TIA_AGC_Gain_MAP;

typedef struct //page_0xB4 define
{
	uint8_t	CHIPID;				//Address 0x80 => Register address : 00h / 0x00
	uint8_t	REVID;				//Address 0x81 => Register address : 00h / 0x01
	uint8_t	RESET; 				//Address 0x82 => Register address : 00h / 0x02
	uint8_t	PIN_MODE;			//Address 0x83 => Register address : 00h / 0x03
	uint8_t	SOFT_PIN;			//Address 0x84 => Register address : 00h / 0x04
	uint8_t	DEVICE_ID_CODE;		//Address 0x85 => Register address : 00h / 0x50
	uint8_t	DEVICE_ID_MODE;		//Address 0x86 => Register address : 00h / 0x51
	uint8_t	DEVICE_ID_VALUE;	//Address 0x87 => Register address : 00h / 0x52
	uint8_t	PAGE_SELECTION;		//Address 0x88 => Register address : 00h / 0xFF

	uint8_t	OTP2;				//Address 0x89 => Register address : 01h / 0x02
	uint8_t	OTP3;				//Address 0x8A => Register address : 01h / 0x03
	uint8_t	OTP4;				//Address 0x8B => Register address : 01h / 0x04
	uint8_t	OTP5;				//Address 0x8C => Register address : 01h / 0x05
	uint8_t	OTP6;				//Address 0x8D => Register address : 01h / 0x06

	uint8_t	DDMI10;				//Address 0x8E => Register address : 11h / 0x1A
	uint8_t	TEMP_SENS;			//Address 0x8F => Register address : 11h / 0x23
	uint8_t	DDMI_OUT_0H;		//Address 0x90 => Register address : 11h / 0x40
	uint8_t	DDMI_OUT_1H;		//Address 0x91 => Register address : 11h / 0x41
	uint8_t	DDMI_OUT_8H;		//Address 0x92 => Register address : 11h / 0x48
	uint8_t	DDMI_OUT_9H;		//Address 0x93 => Register address : 11h / 0x49
	uint8_t	DDMI_OUT_10H;		//Address 0x94 => Register address : 11h / 0x60
	uint8_t	DDMI_OUT_11H;		//Address 0x95 => Register address : 11h / 0x61
	uint8_t	DDMI_OUT_12H;		//Address 0x96 => Register address : 11h / 0x62
	uint8_t	DDMI_OUT_13H;		//Address 0x97 => Register address : 11h / 0x63
	uint8_t	DDMI_OUT_14H;		//Address 0x98 => Register address : 11h / 0x64
	uint8_t	DDMI_OUT_15H;		//Address 0x99 => Register address : 11h / 0x65
	uint8_t	DDMI_OUT_16H;		//Address 0x9A => Register address : 11h / 0x66
	uint8_t	DDMI_OUT_17H;		//Address 0x9B => Register address : 11h / 0x67
	uint8_t	DDMI_OUT_18H;		//Address 0x9C => Register address : 11h / 0x68
	uint8_t	DDMI_OUT_19H;		//Address 0x9D => Register address : 11h / 0x69

	TIA_CHANNEL_MAP SET_CHANNEL[5]; //Address 0x9E - 0xFC

	uint8_t	Reserved_1;			//Address 0xFD
	uint8_t	Reserved_2;			//Address 0xFE
	uint8_t	Reserved_3;			//Address 0xFF
}MACOM_TIA_MAP;

typedef struct
{
	uint8_t	REG_RESET;			//Address 0x80/0xC0 => Register address : 0x00
	uint8_t	INT_SRC;			//Address 0x81/0xC1 => Register address : 0x01
	uint8_t	INT_SRC_M;			//Address 0x82/0xC2 => Register address : 0x02
	uint8_t	TOPSYS_INT;			//Address 0x83/0xC3 => Register address : 0x03
	uint8_t	TOPSYS_INT_M;		//Address 0x84/0xC4 => Register address : 0x04
	uint8_t	TOPSYS_STAT;		//Address 0x85/0xC5 => Register address : 0x05
	uint8_t	EN_CTRL;			//Address 0x86/0xC6 => Register address : 0x06
	uint8_t	STUP_DLY1;			//Address 0x87/0xC7 => Register address : 0x07
	uint8_t	STUP_DLY2;			//Address 0x88/0xC8 => Register address : 0x08
	uint8_t	STUP_DLY3;			//Address 0x89/0xC9 => Register address : 0x09
	uint8_t	SHDN_DLY1;			//Address 0x8A/0xCA => Register address : 0x0A
	uint8_t	SHDN_DLY2;			//Address 0x8B/0xCB => Register address : 0x0B
	uint8_t	SHDN_DLY3;			//Address 0x8C/0xCC => Register address : 0x0C
	uint8_t	SHDN_DLY4;			//Address 0x8D/0xCD => Register address : 0x0D
	uint8_t	WDTRSTB_DEB;		//Address 0x8E/0xCE => Register address : 0x0E
	uint8_t	GPI_FUNC;			//Address 0x8F/0xCF => Register address : 0x0F
	uint8_t	GPI_DEB1;			//Address 0x90/0xD0 => Register address : 0x10
	uint8_t	GPI_DEB2;			//Address 0x91/0xD1 => Register address : 0x11
	uint8_t	GPI_PD_CTRL;		//Address 0x92/0xD2 => Register address : 0x12
	uint8_t	PROT_CFG;			//Address 0x93/0xD3 => Register address : 0x13
	uint8_t	RESERVED_0x94;		//Address 0x94/0xD4
	uint8_t	I2C_CFG;			//Address 0x95/0xD5 => Register address : 0x15
	uint8_t	RESERVED_0x96_0x9F[10];	//Address 0x96-0x9F/0xD6-0xDF
	uint8_t	BUCK_INT;			//Address 0xA0/0xE0 => Register address : 0x20
	uint8_t	BUCK_INT_M;			//Address 0xA1/0xE1 => Register address : 0x21
	uint8_t	BUCK_STAT;			//Address 0xA2/0xE2 => Register address : 0x22
	uint8_t	M1_VOUT;			//Address 0xA3/0xE3 => Register address : 0x23
	uint8_t	M2_VOUT;			//Address 0xA4/0xE4 => Register address : 0x24
	uint8_t	M3_VOUT;			//Address 0xA5/0xE5 => Register address : 0x25
	uint8_t	M4_VOUT;			//Address 0xA6/0xE6 => Register address : 0x26
	uint8_t	M1_VOUT_D;			//Address 0xA7/0xE7 => Register address : 0x27
	uint8_t	M2_VOUT_D;			//Address 0xA8/0xE8 => Register address : 0x28
	uint8_t	M3_VOUT_D;			//Address 0xA9/0xE9 => Register address : 0x29
	uint8_t	M4_VOUT_D;			//Address 0xAA/0xEA => Register address : 0x2A
	uint8_t	M1_VOUT_S;			//Address 0xAB/0xEB => Register address : 0x2B
	uint8_t	M2_VOUT_S;			//Address 0xAC/0xEC => Register address : 0x2C
	uint8_t	M3_VOUT_S;			//Address 0xAD/0xED => Register address : 0x2D
	uint8_t	M4_VOUT_S;			//Address 0xAE/0xEE => Register address : 0x2E
	uint8_t	M1_CGF;				//Address 0xAF/0xEF => Register address : 0x2F
	uint8_t	M2_CGF;				//Address 0xB0/0xF0 => Register address : 0x30
	uint8_t	M3_CGF;				//Address 0xB1/0xF1 => Register address : 0x31
	uint8_t	M4_CGF;				//Address 0xB2/0xF2 => Register address : 0x32
	uint8_t	GLB_CFG1;			//Address 0xB3/0xF3 => Register address : 0x33
	uint8_t	GLB_CFG2;			//Address 0xB4/0xF4 => Register address : 0x34
	uint8_t	GLB_CFG3;			//Address 0xB5/0xF5 => Register address : 0x35
	uint8_t	RESERVED_0xB6_0xBF[10];	//Address 0xB6-0xBF/0xF6-0xFF
}MAX77812_MAP;

typedef struct
{
	MAX77812_MAP MAX77812[2];
}PMIC_MAP;

typedef struct //page_0xB3 define
{											//Byte		Device Addr						Description
	uint8_t		CTL0;						//0x80 		=> Register address : 0x00
	uint8_t		CTL1;						//0x81 		=> Register address : 0x01
	uint8_t		CTL2;						//0x82 		=> Register address : 0x03
	uint8_t		RSVD_0x83;
	uint16_t	LDD_Current_Code[4];		//0x84-0x8B => Register address : 0x07-0x0E
	uint8_t		GPO_CONFIG;					//0x8C 		=> Register address : 0x19
	uint8_t		GPO_PULL_UP;				//0x8D 		=> Register address : 0x1A
	uint8_t		PROTECT;					//0x8E 		=> Register address : 0x29
	uint8_t		CTL3;						//0x8F 		=> Register address : 0x2D
	uint8_t		STATUS1;					//0x90 		=> Register address : 0x2E
	uint8_t		STATUS2;					//0x91 		=> Register address : 0x2F
	uint8_t		STATUS3;					//0x92 		=> Register address : 0x30
	uint8_t		STATUS4;					//0x93 		=> Register address : 0x31
	uint8_t		INT;						//0x94 		=> Register address : 0x32
	uint8_t		MASK;						//0x95 		=> Register address : 0x34
	uint8_t		IADJ;						//0x96 		=> Register address : 0x36

	uint8_t		RESERVED_0x97_0xFF[105];	//0x97-0xFF
}LDD_MAP;

typedef struct //page_0xB4 define
{										//Byte		Device Addr		Description
	uint16_t	ADC_SEQ;				//0x80-81 	0x02 			B0: ADC0, B1: ADC1, B2: ADC2, B3: ADC3, B4: ADC4, B5: ADC5, B6: ADC6, B7: ADC7, B8: TEMP, B9: REP, B10-B15: RSVD
	uint16_t	GEN_CTRL_REG; 			//0x82-83	0x03 			B0-3: RSVD, B4: DAC_RANGE, B5: ADC_RANGE, B6: ALL_DAC, B7: IO_LOCK, B8: ADC_BUF_EN, B9: ADC_BUF_PRECH, B10-B15: RSVD
	uint16_t	ADC_CONFIG;				//0x84-85	0x04			B0: ADC0, B1: ADC1, B2: ADC2, B3: ADC3, B4: ADC4, B5: ADC5, B6: ADC6, B7: ADC7, B8-B15: RSVD
	uint16_t	DAC_CONFIG;				//0x86-87	0x05			B0: DAC0, B1: DAC1, B2: DAC2, B3: DAC3, B4: DAC4, B5: DAC5, B6: DAC6, B7: DAC7, B8-B15: RSVD
	uint16_t	PULLDWN_CONFIG;			//0x88-89	0x06			B0: PULL_DWN_0, B1: PULL_DWN_1, B2: PULL_DWN_2, B3: PULL_DWN_3, B4: PULL_DWN_4, B5: PULL_DWN_5, B6: PULL_DWN_6, B7: PULL_DWN_7, B8-B15: RSVD
	uint16_t	LDAC_MODE;				//0x8A-8B	0x07			B0-1: LDAC_MODE
	uint16_t	GPIO_CONFIG;			//0x8C-8D	0x08			B0: GPIO0, B1: GPIO1, B2: GPIO2, B3: GPIO3, B4: GPIO4, B5: GPIO5, B6: GPIO6, B7: GPIO7, B8-B15: RSVD
	uint16_t	GPIO_OUTPUT;			//0x8E-8F	0x09			B0: GPIO0, B1: GPIO1, B2: GPIO2, B3: GPIO3, B4: GPIO4, B5: GPIO5, B6: GPIO6, B7: GPIO7, B8-B15: RSVD
	uint16_t	GPIO_INPUT;				//0x90-91	0x0A			B0: GPIO0, B1: GPIO1, B2: GPIO2, B3: GPIO3, B4: GPIO4, B5: GPIO5, B6: GPIO6, B7: GPIO7, B8-B15: RSVD
	uint16_t	PD_REF_CTRL;			//0x92-93	0x0B			B0: PD0, B1: PD1, B2: PD2, B3: PD3, B4: PD4, B5: PD5, B6: PD6, B7: PD7, B8: RSVD, B9: EN_REF, B10: PD_ALL, B11-15: RSVD
	uint16_t	GPIO_OPENDRAIN_CONFIG;	//0x94-95	0x0C			B0: GPIO0, B1: GPIO1, B2: GPIO2, B3: GPIO3, B4: GPIO4, B5: GPIO5, B6: GPIO6, B7: GPIO7, B8-B15: RSVD
	uint16_t	IO_TS_CONFIG;			//0x96-97	0x0D			B0: TS0, B1: TS1, B2: TS2, B3: TS3, B4: TS4, B5: TS5, B6: TS6, B7: TS7, B8-B15: RSVD
	uint16_t	SW_RESET;				//0x98-99	0x0F			B0-10: SW_RESET[10:0], B11-B15: RSVD
	uint16_t	DAC_WR_0_7[8];			//0x9A-A9	0x10-0x17		B0-11: DAC_DATA_WR[11:0], B12-B15: RSVD
	uint16_t	ADC_RESULT_0;			//0xAA-AB	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_1;			//0xAC-AD	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_2;			//0xAE-AF	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_3;			//0xB0-B1	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_4;			//0xB2-B3	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_5;			//0xB4-B5	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_6;			//0xB6-B7	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	ADC_RESULT_7;			//0xB8-B9	0x40			B0-11: ADC_DATA_RO[11:0], B12-B14: ADC_address, B15: MSB
	uint16_t	DAC_DATA_RD_0_7[8];		//0xBA-C9	0x50-0x57		B0-11: DAC_DATA_RO[11:0], B12-B14: DAC_address, B15: MSB
	uint16_t	GPIO_RESULT_0;			//0xCA-CB	0x60
	uint16_t	GPIO_RESULT_1;			//0xCC-CD	0x60
	uint16_t	GPIO_RESULT_2;			//0xCE-CF	0x60
	uint16_t	GPIO_RESULT_3;			//0xD0-D1	0x60
	uint16_t	GPIO_RESULT_4;			//0xD2-D3	0x60
	uint16_t	GPIO_RESULT_5;			//0xD4-D5	0x60
	uint16_t	GPIO_RESULT_6;			//0xD6-D7	0x60
	uint16_t	GPIO_RESULT_7;			//0xD8-D9	0x60
	uint16_t	TMP_SENSE_RESULT;		//0xDA-DB	0x80			B0-11: ADC_DATA[11:0], B12-B15: TMPSENSE_ADDR
	uint8_t		RSVD_DC_FFh[36];		//0xDC-FF	0x69-6F
}DAC_MAP;

typedef struct
{
//	uint8_t		AD5593R_1_CH1_DAC_Code_H;
//	uint8_t		AD5593R_1_CH1_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH2_DAC_Code_H;
//	uint8_t		AD5593R_1_CH2_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH3_DAC_Code_H;
//	uint8_t		AD5593R_1_CH3_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH4_DAC_Code_H;
//	uint8_t		AD5593R_1_CH4_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH5_DAC_Code_H;
//	uint8_t		AD5593R_1_CH5_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH6_DAC_Code_H;
//	uint8_t		AD5593R_1_CH6_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH7_DAC_Code_H;
//	uint8_t		AD5593R_1_CH7_DAC_Code_L;
//
//	uint8_t		AD5593R_1_CH8_DAC_Code_H;
//	uint8_t		AD5593R_1_CH8_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH1_DAC_Code_H;
//	uint8_t		AD5593R_2_CH1_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH2_DAC_Code_H;
//	uint8_t		AD5593R_2_CH2_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH3_DAC_Code_H;
//	uint8_t		AD5593R_2_CH3_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH4_DAC_Code_H;
//	uint8_t		AD5593R_2_CH4_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH5_DAC_Code_H;
//	uint8_t		AD5593R_2_CH5_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH6_DAC_Code_H;
//	uint8_t		AD5593R_2_CH6_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH7_DAC_Code_H;
//	uint8_t		AD5593R_2_CH7_DAC_Code_L;
//
//	uint8_t		AD5593R_2_CH8_DAC_Code_H;
//	uint8_t		AD5593R_2_CH8_DAC_Code_L;
//
//	uint16_t	LDD_ID0_Current_Code;		//Address 0xA0-0xA1
//	uint16_t	LDD_ID1_Current_Code;		//Address 0xA2-0xA3
//	uint16_t	LDD_ID2_Current_Code;		//Address 0xA4-0xA5
//	uint16_t	LDD_ID3_Current_Code;		//Address 0xA6-0xA7
//	uint8_t		RESERVED_0xA8_0xFF[88];		//Address 0xA8-0xFF


	uint16_t	AD5593R1_DAC_Code[8];		//Address 0x80-0x8F

	uint16_t	AD5593R2_DAC_Code[8];		//Address 0x90-0x9F

	uint16_t	LDD_Current_Code[4];		//Address 0xA0-0xA7
	uint8_t		RESERVED_0xA8_0xAF[8];		//Address 0xA8-0xAF

	uint16_t	AD5593R1_DAC_Code_Rb[8];	//Address 0xB0-0xBF

	uint16_t	AD5593R2_DAC_Code_Rb[8];	//Address 0xC0-0xCF

	uint16_t	LDD_Current_Code_Rb[4];		//Address 0xD0-0xD7
	uint8_t		RESERVED_0xD8_0xDF[8];		//Address 0xD8-0xDF

	uint8_t		RESERVED_0xE0_0xFF[32];		//Address 0xE0-0xFF
}TEMP_MAP;

/******************************************LDD MAP End***********************************************/



/******************************************Page Number define Start**********************************/
//MSA Page
#define PAGE_00 		0x00
#define PAGE_01 		0x01
#define PAGE_02 		0x02
#define PAGE_03 		0x03
#define PAGE_10 		0x10
#define PAGE_11 		0x11
#define PAGE_13 		0x13
#define PAGE_14			0x14
#define PAGE_15 		0x15
#define PAGE_20 		0x20
#define PAGE_21 		0x21
#define PAGE_22 		0x22
#define PAGE_23 		0x23
#define PAGE_24 		0x24
#define PAGE_25 		0x25
#define PAGE_26 		0x26
#define PAGE_27 		0x27
#define PAGE_28 		0x28
#define PAGE_29 		0x29
#define PAGE_2A 		0x2A
#define PAGE_2B 		0x2B
#define PAGE_2C 		0x2C
#define PAGE_2D 		0x2D
#define PAGE_2E 		0x2E
#define PAGE_2F 		0x2F
#define PAGE_9F 		0x9F
#define PAGE_A0 		0xA0
#define PAGE_A1 		0xA1
#define PAGE_A2 		0xA2
#define PAGE_A3 		0xA3
#define PAGE_A4 		0xA4
#define PAGE_A5 		0xA5
#define PAGE_A6 		0xA6
#define PAGE_A7 		0xA7
#define PAGE_A8 		0xA8
#define PAGE_A9 		0xA9
#define PAGE_AA 		0xAA
#define PAGE_AB 		0xAB
#define PAGE_AC 		0xAC
#define PAGE_AD 		0xAD
#define PAGE_AE 		0xAE
#define PAGE_AF 		0xAF

//Factory Page
#if NEW_GAIN_LUT	//new Gain LUT solution, revise by Eric. 20231011
	#define GAIN1_LUT_Page		0xB0
	#define GAIN2_LUT_Page		0xB1
#else
	#define GAIN_LUT_Page		0xB0 //2 pages
#endif

#define PMIC_Page			0xB0
#define DAC_Page			0xB1 //2 pages
#define LDD_Page			0xB3
#define TIA_Page			0xB4 //2 pages
/*************************** BRCM DSP Start *******************************/
#define DSP_FEC_1_Page		0xB6
#define DSP_FEC_2_Page		0xB7
#define DSP_GLOBAL_Page		0xB8
#define DSP_STATUS_Page		0xB9
#define DSP_HOST_PRBS_Page	0xBA
#define DSP_MEDIA_PRBS_Page 0xBB
#define DSP_HISTOGRAM_Page	0xBC
#define DSP_BER_Page		0xBF

#define DSP_HOST_TRX_Page	0xD0	//0xD0 - 0xD7
#define DSP_MEDIA_TRX_Page	0xD8	//0xD8 - 0xDF
/*************************** BRCM DSP End *********************************/

#define Read_Temp_Page		0xBD //for read interrnal value use.
#define TXEQ_LUT_Page		0xBE


#define BIAS1_Page			0xC0
#define MOD1_Page			0xC8
#define CTLE_TXEQ_Page		0xE0
#define CTLE_RXPRE_Page		0xE1
#define DEBUG_Page			0xE2
#define CTLE_RXAMP_Page		0xE3
#define CALIB_GB_Page		0xE4
#define CTLE_RXPOST_Page	0xE5
#define CALIB_CH_Page		0xE6
#define CALIB_TXP_Page		0xE7
#define SRAM_Default_Page	0xE8
#define DSP_LTX_MAIN_LUT	0xE9
#define DSP_LTX_PRE_LUT		0xEA
#define DSP_LTX_POST_LUT	0xEB

#if NEW_TIA_AGC_LUT
#define TIA_AGC_LUT_Page	0xE9
#define TIA_DCD_LUT_Page	0xEA
#define TIA_BIAS_LUT_Page	0xEB
#endif

#define Temp_Page			0xEC

#define Identify_Page		0xF0
#define Password_Page		0xF4
#define inner_INFO_page		0xFA

/******************************************Page Number define End************************************/
//MONITORING Parameter SIZE
#define SRAM_DATA_SIZE  128//sizeof(SRAMMemoryMap)
#define SRAM_END_ADDR   128
//MONITORING R/W Allowable Address (I2C Memory Map)
#define SRAM_WRITABLE_ADDR  0x1A
#define CALIB_GB_SIZE   sizeof(CALIB_GLOBAL_MAP)
#define CALIB_CH_SIZE   sizeof(CALIB_CHANNEL_MAP)

/******************************************MAP �??**************************************************/












extern CTLE_MAP				CTLE;
extern CTLE_MAP				TxEq_Page;
extern CTLE_MAP				RxPre_Page;
extern CTLE_MAP				RxAmp_Page;
extern CTLE_MAP				RxPost_Page;
extern PASSWORD_PAGE_MAP	PASSWORD_PAGE;
extern CALIB_GLOBAL_MAP		CALIB_GB;
extern CALIB_CHANNEL_MAP	CALIB_CH;
extern CALIB_TXP_MAP		CALIB_TXP;
extern DEBUG_MEMORY_MAP		DEBUG_MEMORY;
extern uint8_t				IDENTIFY_PAGE[128];
extern MSA_FLAG_MAP			MSA_FLAG;
extern USER_INT_MAP			SW_Flag;
extern I2C_S_FLAG_MAP		I2C_S_FLAG;
extern SI_SETTING_MAP		SI_DEFAULT;
extern SI_SETTING_MAP		SET0_BUFFER1;
extern SI_SETTING_MAP		SET0_BUFFER2;
extern uint8_t				ERRORCODE_BUFFER[4];
extern uint8_t				FLASH_BUFFER[3][128];

extern uint8_t				inner_INFO_Backup[128];

extern State_Machine_Reg   SM_Reg;

extern ST_CDB_Reset_Flag	CDB_Reset_Flag;

extern LDD_VGA_LUT			LDD_VGA_SET[2];
extern MACOM_TIA_MAP		MACOM_TIA[2];
extern uint8_t				TIA_data1[128];
extern uint8_t				TIA_data2[128];
extern uint8_t 				Read_Temp[2][128];
extern TEMP_MAP				Temp;
extern PMIC_MAP				PMIC;
extern DAC_MAP				DAC[2];
extern LDD_MAP				LDD;


#endif /* INC_MAP_SRAM_H_ */
