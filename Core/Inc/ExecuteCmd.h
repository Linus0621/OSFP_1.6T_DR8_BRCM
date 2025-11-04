/*
 * ExecuteCmd.h
 *
 *  Created on: Mar 29, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_EXECUTECMD_H_
#define INC_EXECUTECMD_H_

//refer CMIS4.0 Table_8-58
#define Encoding_Reserved				0x00
#define Encoding_DataPathDeactivated	0x01
#define Encoding_DataPathInit			0x02
#define Encoding_DataPathDeinit			0x03
#define Encoding_DataPathActivated		0x04
#define Encoding_DataPathTxTurnOn		0x05
#define Encoding_DataPathTxTurnOff		0x06
#define Encoding_DataPathInitialized	0x07

//For Page 13/14
#define Host_PRBS_Mode			0x01
#define Media_PRBS_Mode			0x02
#define PRBS_Mode_Assert		0x03
#define Host_Input_Loopback		0x04
#define Host_Input_AND_PRBS		0x05
#define Media_Input_Loopback	0x08
#define Media_Input_AND_PRBS	0x09
#define Input_Loop_Back_Assert	0x0C

#define Host_PRBS_DeAssert		0xFE //~0x01
#define Media_PRBS_DeAssert		0xFD //~0x02
#define PRBS_Mode_DeAssert  	0xFC //~0x03
#define Host_Input_DeAssert 	0xFB //~0x04
#define Media_Input_DeAssert 	0xF7 //~0x08

#define	CHECK_PAGE13_PRBS		if( (SW_Flag.MODIFY_PRBS_FROM_MSAPAGE & IN_PRBS) || \
									(PAGE13_MEMORY.HostChecker.Enable | PAGE13_MEMORY.MediaChecker.Enable))\
								{\
									PRBSTemp[0] |= PAGE13_MEMORY.HostGenerator.Enable;\
									PRBSTemp[1] |= PAGE13_MEMORY.MediaGenerator.Enable;\
									PRBSTemp[2] |= PAGE13_MEMORY.HostChecker.Enable;\
									PRBSTemp[4] |= PAGE13_MEMORY.HostChecker.Enable;\
									PRBSTemp[3] |= PAGE13_MEMORY.MediaChecker.Enable;\
									PRBSTemp[5] |= PAGE13_MEMORY.MediaChecker.Enable;\
								}


void GoBackToBootloader(void);

void ExecuteCmdLowerMemory(uint8_t Address);
void ExecuteCmdPage10(uint16_t Address);
uint8_t ExecuteCmdPage13(uint16_t Address);
void ExecuteCmdUpperPage2D(uint16_t Address);
void ExecuteCmdUpperPage2F(uint16_t Address);

void I2C_CommsState(void);

uint8_t setActiveControl(uint8_t acceptCh);
void writeActiveSetToDevice(uint8_t modifyCh, uint8_t reconfigDSPFlag);
void writeActiveSetToDevice_direct(uint8_t modifyCh);


#endif /* INC_EXECUTECMD_H_ */
