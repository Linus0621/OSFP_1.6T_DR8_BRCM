/***********************************************************************************
 *  Copyright (C) 2015 Applied Optoelectronics, Inc., All Rights Reserved.
 *
 *  This is unpublished proprietary source code of APPLIED OPTOELECTRONICS, INC.
 *  The copyright notice above does not evidence any actual or intended publication
 *  of such source code.
 *  
 *  THIS SOURCE CODE IS THE PROPERTY OF APPLIED OPTOELECTRONICS, INC.-TAIWAN BRANCH
 *  AND SHALL NOT BE REPRODUCED OR USED WITHOUT PERMISSION.
 *
 * FILE NAME:
 *   main.c
 * DESCRIPTION:
 *   This file has the following functions
 *   A. Initialization of 100G SR4 (Beta) module.
 *   B. State Machine for 100G SR4 (Beta) module
 * HISTORY:
 *   2015.5.28        Coffic Liang         Created
 *   2015.5.28        Coffic Liang         Updated
 *   2017.7.27        Clive & Jason        Updated
 *
*************************************************************************************/

#include <stdint.h>
#include "OptionFunction.h"

#ifndef _ALWR_H_
#define _ALWR_H_

//allLatchSum[0]
#define MODULE_STATE_CHANGE_INT   			0x0001  //1<<0
#define VCC_TEMP_INT      							0x0002  //1<<1
#define AUX2_AUX1_INT     							0x0004  //1<<2
#define VENDOR_AUX3_INT       	  			0x0008  //1<<3
#define LANE_STATE_CHANGE_INT     			0x0010  //1<<4
#define TX_FAULT_INT      							0x0020  //1<<5
#define TX_LOS_INT     									0x0040  //1<<6
#define TX_CDRLOL_INT             			0x0080  //1<<7
#define TX_ADAPTIVE_EQ_FAULT_INT  			0x0100  //1<<8
#define RX_LOS_INT     									0x0200  //1<<9
#define RX_CDRLOL_INT             			0x0400  //1<<10
#define CDB_INT													0x0800  //1<<11	//CDB_Complete in bit 7-6
#define RX_OUTPUT_STATUS_CHANGED_INT    0x1000  //1<<12 //CMIS4.1 Rx output status

//allLatchSum[1]
#define TXP_H_A_INT      				0x0001	//1<<0
#define TXP_L_A_INT         	  0x0002	//1<<1
#define TXP_H_W_INT      				0x0004	//1<<2
#define TXP_L_W_INT         	  0x0008	//1<<3
#define TXB_H_A_INT   					0x0010  //1<<4
#define TXB_L_A_INT   					0x0020  //1<<5
#define TXB_H_W_INT      				0x0040	//1<<6
#define TXB_L_W_INT      				0x0080	//1<<7
#define RXP_H_A_INT     				0x0100  //1<<8
#define RXP_L_A_INT     				0x0200  //1<<9
#define RXP_H_W_INT     				0x0400  //1<<10
#define RXP_L_W_INT     				0x0800  //1<<11



//allLatchSum[2]
//CMIS4.0_190516, define allow check numbers
#define ALLOW_ALL                     0xFF
#define ALLOW_DATA_PATH_Initialized   0x40
#define ALLOW_DATA_PATH_Tx_Turn_Off   0x20
#define ALLOW_DATA_PATH_Tx_Turn_On    0x10
#define ALLOW_DATA_PATH_ACTIVATED     0x08
#define ALLOW_DATA_PATH_DEINIT        0x04
#define ALLOW_DATA_PATH_INIT          0x02
#define ALLOW_DATA_PATH_DEACTIVATED   0x01

//allLatchSum[3], for page 20/21
//#define VDM_SNR_INT     			0x0001  //1<<0
#define PARAMETER_1      			0x0001	//1<<0
#define PARAMETER_2      			0x0002	//1<<1
#define PARAMETER_3			        0x0004	//1<<2
#define PARAMETER_4				    0x0008	//1<<3
#define PARAMETER_5			        0x0010  //1<<4
#define PARAMETER_6				   	0x0020  //1<<5
#define PARAMETER_7				   	0x0040	//1<<6
#define PARAMETER_8				    0x0080	//1<<7
#define PARAMETER_9      			0x0100	//1<<0
#define PARAMETER_10      			0x0200	//1<<1
#define PARAMETER_11		        0x0400	//1<<2
#define PARAMETER_12			    0x0800	//1<<3

#define PRBS_LOS_CLOCK_INT      	0x0001	//1<<0
#define PRBS_RSVD_INT      			0x0002	//1<<1
#define PRBS_HOST_CHK_GATE_INT    	0x0004	//1<<2
#define PRBS_MEDIA_CHK_GATE_INT   	0x0008	//1<<3
#define PRBS_HOST_GEN_LOL_INT     	0x0010  //1<<4
#define PRBS_MEDIA_GEN_LOL_INT   	0x0020  //1<<5
#define PRBS_HOST_CHK_LOL_INT   	0x0040	//1<<6
#define PRBS_MEDIA_CHK_LOL_INT   	0x0080	//1<<7


#define READ_FLAG_START      		4 
#define READ_FLAG_END        		11 //As mem address increment after
#define READ_PAGE11_FLAG_START 134
#define READ_PAGE11_FLAG_END   153//CMIS 5.0 add 20210630
#define READ_PAGE14_FLAG_START 132
#define READ_PAGE14_FLAG_END   139
#define READ_PAGE2C_FLAG_END   255

#define FlagsSummaryPage2Ch 0x08
#define FlagsSummaryPage14h 0x04
#define FlagsSummaryPage12h 0x02
#define FlagsSummaryPage11h 0x01

#if CMIS5_0
	#define  OutputStatusChange_addr 153
#else
	#define  OutputStatusChange_addr 133
#endif

void UpdateIntLStatus(void);

uint8_t CheckFlagAllowed(uint8_t allowState);
uint8_t CheckVDMFlagAllowed(uint8_t Channel, uint8_t allowState);

void TempAlarmWarnsCheck(void);
void VccAlarmWarnsCheck(void);
void ReadTXFault(void);

void CheckMask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue);
void CheckPRBSMask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue);
void CheckPowerLatch(uint8_t channel, uint16_t value, uint16_t threshold[]);
void CheckPowerMask(uint8_t NowLatch[], uint16_t setBit, uint8_t maskAddress[]);

void LatchRxPower(uint8_t channel);

void LatchTxPower(uint8_t channel);

void LatchTxBias(uint8_t channel);


void RX_LOS(uint8_t Latch);
void TX_LOS(uint8_t Latch);
void CDR_RX_LOL(uint8_t Latch);
void CDR_TX_LOL(uint8_t Latch);

void LatchRxStatusChanged(void);//CMIS4.1 Rx output status
void TxOutputStatus(uint8_t _channel);//CMIS5.0 Tx output status

void LatchAllSummary(void);
uint8_t LatchPowerSummary(uint8_t Latch[], uint8_t maskAddress[]);
void ClearLowerFlags(uint8_t address, uint8_t *buf);
void ClearPage11Flags(uint8_t address, uint8_t *buf);
void ClearPage14Flags(uint8_t address, uint8_t *buf);
void ClearPage2CFlags(uint8_t address, uint8_t *buf);	//v11.16 add //VDM
void AWCheck(uint16_t Mask);
void AWPowerCheck(uint16_t Mask);
void AWPRBSCheck(uint16_t Mask);
void AW_VDM_Check(uint16_t Mask);

#endif //_ALWR_H_

//end
