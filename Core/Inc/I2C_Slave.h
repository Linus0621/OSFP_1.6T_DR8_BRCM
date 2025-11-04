/*
 * I2C_Slave.h
 *
 *  Created on: Mar 10, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_I2C_SLAVE_H_
#define INC_I2C_SLAVE_H_

#include "main.h"

#define RX_MAX_SIZE 2049
#define TX_MAX_SIZE 2049

#define CHECK_CUSTOMIZABLE_PAGE	1
#define CHECK_AWS_RPC_PAGE		2

#define LINE_SIDE	0
#define HOST_SIDE	1
#define gateTimer_VDM 2

#define NOT_WORK			0
#define PAGE00_TO_PAGE02	1
#define PAGE03				2
#define COMMON_FLASH		3
#define CUSTOM_FALSH		4
#define CDB_FLAG_FLASH		5
#define BOOT_INFO_FLASH		6

extern uint8_t* volatile TableAddr;
extern uint8_t i2c_rx_buffer[RX_MAX_SIZE];
extern uint8_t i2c_tx_buffer[TX_MAX_SIZE];
extern uint16_t rx_count;

extern uint8_t HostPASSWORD[4];
extern uint8_t HostPwd;

uint8_t CheckPwdEN(uint8_t checkBit, uint8_t passwordPtr[]);
void CheckPassword(void);
uint8_t MSAPageAccess(uint8_t checkBit);
uint8_t ReadTables(uint8_t TableSelectByte);

void I2C_slave_init(void);

//======Maxlinear DSP Use Start======//
//#define DATA_LENGTH 3073
#define MAX_HOST_BUFFER 3072
#define MAX_HIST_BUFFER 768
//#define MAX_HOST_BUFFER 512
extern uint8_t SPI_BUFFER[MAX_HOST_BUFFER];
extern volatile uint32_t DSP_file_NUM;

typedef enum
{
	DSP_Download_INIT = 0,
	DSP_Download_NOW,
	DSP_Download_SUCCESS,
	DSP_Download_FAILURE,
	DSP_DPDupdate_NOW,
	DSP_SSPRQEXT_NOW,
	DSP_GFWupdate_NOW,
	DSP_NORMAL_INIT,
	DSP_FLASHLOADER_FAILURE,
	DSP_CFG_FAILURE,
	HEART_BEAT_FAILURE,
	SOC_FAILURE,
} DSP_Download_STATUS;

extern volatile DSP_Download_STATUS  DSP_STATUS;
extern volatile int16_t DSP_count;
//======Maxlinear DSP Use End======//

extern uint8_t loopback_buf[4],polarity_buf[4];

#endif /* INC_I2C_SLAVE_H_ */
