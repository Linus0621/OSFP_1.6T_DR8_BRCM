/*
 * OptionFunction.h
 *
 *  Created on: 2023年7月14日
 *      Author: Andy_Chiu
 */

#ifndef INC_OPTIONFUNCTION_H_
#define INC_OPTIONFUNCTION_H_

#define PCBA_Test_USE 0

//Version
#define CMIS4_1					1	//CMIS 4.1 Function Implement,0:CMIS4_0;
#define CMIS5_0					1	//CMIS 5.0 Function Implement

#if CMIS5_0
	#define REFER_MSA_VER		0x52
#else
	#if CMIS4_1
		#define REFER_MSA_VER	0x41
	#else
		#define REFER_MSA_VER	0x40
	#endif
#endif

#define MSB_MSA_VERSION 		0x01	//normal active FW Version
#define LSB_MSA_VERSION 		0x00	//normal active FW Version
#define MSB_INTERNAL_VERSION 	0x00
#define LSB_INTERNAL_VERSION 	0x02

//#define MSB_DSP_API_VERSION		0x01
//#define LSB_DSP_API_VERSION		0x31


#define MPO           0x01
#define AOC           0x02
#define BREAK_OUT     0x10
#define BREAK_8x50G   0x13
#define BREAK_2x200G  0x14
#define BREAK_8x25G   0x15
#define BREAK_2x100G  0x16
#define MODULE_TYPE   MPO   //To switch setting for different type.

#define STANDARD	0x00	//Standard //default
#define ALIBABA		0x01	//for now on is standard
#define DELL		0x02
#define ARISTA		0x03	//2020.02 add for Arista Customer
#define ZTE			0x04	//2020.09.14 add for ZTE ask customized
#define CUSTOMER	STANDARD	//To switch setting for different customer.


#define IN_COBO_PCBA	  1 //on use in COBO PCBA debug use
#define ONLY_POWERON_DRV  2	//for COB use		//<-----------COB
#define ALL_POWER_DOWN    3 //for EVB debug use
#define NORMAL			  4	//for normal use
#define POWER_STATUS	  NORMAL	//   <<<<<<<------------------change here COB or normal use

//Application Implement
#define CHANNEL_NUM				8
#define DSP_FUNC_EN				1
#define DSP_FEC_Monitor 		0		//2020.05.08
#define FEC_query_data_size 	2000	//2020.05.15 add
#define DSP_FEC_Message_no_show 0		//2020.05.13
#define FFE_EN 					1
#define MOVING_AVERAGE			1
#define I2C_M_En				1
#define Ext_Thermistor_USE 		1
#define DDMI_DEASSERT_VALUE 	0x0001
#define DSP_LANE_SWAP_EN		1
#define FW_RXLOS				1
#define NEW_GAIN_LUT			1
#define NEW_TIA_AGC_LUT			0

//MSA Application Implement
#define MOD_SEL_EN				0
#define EQUALIZATION			0	//Set 1 to open TxEqualization(CTLE)
#define EQUALIZATION_ADAPTIVE	1	//Set 1 to open TxEqualization Adaptive(CTLE)
#define RX_POLARITY_FLIP_ON		1	//define 1 to open Polarity Flip function in 10h:129
#define TX_POLARITY_FLIP_ON		1	//define 1 to open Polarity Flip function in 10h:137
#define AMPLITUDE				1	//Set 1 to open RxAmplitude(CTLE)
#define EMPHASIS				1	//Set 1 to open RxEmphasis(CTLE)
#define RXSQ_ON					0	//Set 1 to open Rx Squelch function
#define TXSQ_ON					1	//Set 1 to open Tx Squelch function, Set 0 Auto SQ.
#define TXSQ_DISABLE_ON			0	//Set 1 to open Tx Squelch disable function
#define TXFORCESQ_ON			1	//Set 1 to open Tx Force Squelch function
#define Page13_14 				1
#define CDB_Function 			1
#define CDB_EN					CDB_Function
#define CDB_hitless_En 			1
#define CDB_CMD_290_SAVE_DATA 	0
#define VDM_Funtion 			1
#define SNR_EN 					1
#define LTP_EN					0
#define DEFAULT_TX_SQ_PAVE		1
#define DSP_FFETAP_TP4_EN   	1  //0:disable/1:Enable(EE-Hank Wu要求此功能要讓客戶測TP4時可以切CTLE RXAMP(使用RSV-4與RSV-5)設定值。)

#define	Page13_TRx_POLARITY_Invert_On 1

#define CMIS_TWO_BYTE_PROTECTION	1	//Default 1, Based on 2022.09.01 400G-DR4 feedback from Arista
                                        //Applied on U11h only, save the 2nd byte data of single 16-bit info for return
										//Refresh the 2nd byte info when page changes
#define ARISTA_ERROR_CODE_CFG	1	//Return Error code value based on Arista rules (2022.09.01)

/********************************For DSP Function define Start********************************/
#define POWER_DOWN_DSP		0  //Set 1 to return failed for all i2c.master (MCU->DSP Not Available)
#define DSP_USE_SPI2		0  //如果是用STM32nucleo開發版的話要SET 1，因為開發板沒有SPI2，只有SPI3，如果要用在PCBA上的話要SET 0。
#define DSP_USE_GPIO		0  //如果是用STM32nucleo開發版的話要SET 1，因為開發板沒有PG13，所以先借PA07來研發時使用，如果要用在PCBA上的話要SET 0。
#define DSP_DL_Test			0  //因為要測試DSP的download功能，所以要關掉一些會干擾的code.
#define DSP_DVS_Ctrl		1  //DVS Ctrl function;0:close,1:open
#define DSP_Temperature_Mon 0  //Read temperature;0:disable,1:enable.
#define DSP_ORX_SNR_Set     1  //Enable/disble decrease ORX SNR threshold from 18dB to 15.8dB.
#define DSP_BER_MON_EN		0  //0:disable/1:Enable
/********************************For DSP Function define End********************************/

/********************************For Manual mode Identify Start********************************/
//add your define here number : 0 ~ 127
#define _400G_SR8_16nm		0
#define _400G_SR8_ATLAS		1
#define _800G_DR8_EML		2
#define _800G_DR8_SIP		3
#define	_800G_BRCM			4
#define	_400G_SR4_BRCM		5
#define	_800G_AOC_CREDO		6	//Use Credo DSP
#define	_800G_AOC_MxL		7	//Use MaxLinear DSP


#define Manual_Mode_ID (_800G_AOC_MxL << 1)

/********************************For Manual mode Identify End********************************/

#endif /* INC_OPTIONFUNCTION_H_ */
