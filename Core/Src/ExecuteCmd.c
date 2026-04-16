/*
 * ExecuteCmd.c
 *
 *  Created on: Mar 29, 2023
 *      Author: Eric_Lu
 */

#include "All_Include.h"


typedef union
{
	uint32_t U32_data;
	uint8_t  U8_data[4];
}U32_buffer;




//B1 Command from Host, Go back to Bootloader
void GoBackToBootloader(void)
{
	uint8_t writeBuf = 0x00;

#ifdef _ExtEEPROM_
	EEPROM_PAGE_WRITE(BOOTLOADER_FLAG, &writeBuf, 1);
#else
	mcu_flash_write(BOOTLOADER_FLAG, &writeBuf, 1);	//v00.11 revise for Bootloader Flag address shift
#endif
	NVIC_SystemReset();

}

//receive i2c write command from host, and write this value to lower memory
//write Lower memory from addr 26~127
void ExecuteCmdLowerMemory(uint8_t Address)
{
	uint8_t *Data, ucCount, *uiAddrToBeWritten;//, changeFlag = 0;
	uint16_t dataEnd;
    
    Data = &i2c_rx_buffer[0];
    
    uiAddrToBeWritten = (uint8_t*)&LOWER_MEMORY + Address;
    
    dataEnd = Address + rx_count;
    if(dataEnd > 128)
		dataEnd = 128;
      
    ucCount = dataEnd - Address;
    
    for(; Address < dataEnd; Address++){
		switch(Address)
		{
			case 0x1A://Reset & LPmode
				if(*Data & 0x08)
				{
					NVIC_SystemReset();
				}
					             
				//CMIS4.0_190516, If Host Set Module with OMA/PAVE mode, raise the flag                                    
				if((*Data ^ LOWER_MEMORY.SOFTWARE_RESET) & BIT5)
					SM_Reg.Pave_OMA = 0xFF;
                          
				break;
                          
			case 0x1F://Module Mask 
			case 0x20:
			case 0x21:
			case 0x22:
				MSA_FLAG.maskStatus[0] |= (1 << (Address - 0x1F));
				break;
                          
			case 0x76://Password Change Entry//Jaster 要求先關掉改密碼功能 20210329
			case 0x77:
			case 0x78:
			case 0x79:
				#if password_change_En
				if((HostPwd || TablePwd) && (rx_count == 4)){
					if(Address == 0x76)//bit[7] in byte0x76 should be zero.
						ChangePASSWORD[0] = *Data & 0x7F;
					else
						ChangePASSWORD[Address - 0x76] = *Data;
					changeFlag |= (0x01 << (Address - 0x76));
				}
				#endif
				*Data = 0;//These bytes are write only, so clean the value.
				break;
                          
			case 0x7A://Password Entry
			case 0x7B:
			case 0x7C:
			case 0x7D://不要限制客戶的輸入方式比較保險
// 				HostPASSWORD[Address - 0x7A] = 0;
// 				if((start_address == 0x7A) && (rx_count == 4))
// 				{
					HostPASSWORD[Address - 0x7A] = *Data;
// 				}
				*Data = 0;//These bytes are write only, so clean the value.
				break;
				
				
#if !ONLY_ONE_BYTE_PAGE_SELECT
			case 0x7E://Bank Select
// 				*Data = 0;
				break;
                          
			case 0x7F://Page Select
				//Upload Tables Select in the common memory
				//If Valid Table, then update the table select
				CheckPassword();
                				
				if(ReadTables(*Data)){
					TableAddr = (uint8_t*)PAGE00_MEMORY;
					*Data = 0;
				}
				break;
#endif
			default://Other address is read only
				*Data = *((uint8_t*)&LOWER_MEMORY + Address);
				break;
		}
        
		Data++;
    }
    
    memcpy(uiAddrToBeWritten, &i2c_rx_buffer[0], ucCount);


//	if(changeFlag == 0x0F){
//		for(ucCount=0;ucCount<4;ucCount++)
//			if(changeFlag & (0x01 << ucCount))
//				PASSWORD_PAGE.hostPassword[ucCount] = ChangePASSWORD[ucCount];
//
//		PASSWORD_PAGE.checkSum = CheckSumArithmatic_8t(&PASSWORD_PAGE.PWD_EN, &PASSWORD_PAGE.hostAccessArea);
//
//		//if(DEBUG_MEMORY.flash_area & PASSWORD_AREA)
//		//	memcpy(FLASH_BUFFER[2], PAGE_SELECT_BACKUP, 128);
//		//else
//			memcpy(FLASH_BUFFER[2], PAGE_SELECT_DEFAULTS, 128);
//
//		UpdateFlashWithBackup(PASSWORD_AREA);
//
//    }

    //Check Passwords
    CheckPassword();
}

void ExecuteCmdPage10(uint16_t Address)
{
	uint8_t *Data, ucCount = rx_count;
	uint8_t bufOffsetAddr = 0, dataCount, overRollWrite = 0, writeLength, memOffsetAddr;
	U32_buffer check_config = {0};//For apply config
	U32_buffer config_temp = {0};//For apply config
	U32_buffer datapath_temp = {0};//For apply config
	uint8_t accept_channel = 0;//For apply config
	
	
	memcpy(&datapath_temp.U8_data[0], &PAGE11_MEMORY.DATAPATH_STATE[0], 4);
	
    //Avoid Roll Over process
    if(rx_count > 128){
		Address += rx_count;
		Address |= BIT7;
		Address &= 0x00FF;
      
		bufOffsetAddr = rx_count - 128;
      
		overRollWrite |= BIT0;
      
		ucCount = 128;
    }else if((Address + rx_count) > 256){
		overRollWrite |= BIT0;
    }
    
    Data = &i2c_rx_buffer[0];
    
    memOffsetAddr = Address - 128;
    writeLength = MIN(ucCount, 128 - memOffsetAddr);
    writeLength = MIN(writeLength, 256 - bufOffsetAddr);
    dataCount = bufOffsetAddr;
    
    for(uint16_t iCount=0; iCount < ucCount; iCount++){
		switch(Address)
		{
			case 0x80:	//P10-128
				break;
                        
#if TX_POLARITY_FLIP_ON
			case 0x81://129
	#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[27] & BIT0)){//Implement when Page01h Byte155 bit[0] is 1.
					Data[dataCount] = PAGE10_MEMORY.TX_POLARITY_FLIP;
					break;
                }
	#endif
                        
                SW_Flag.MODIFY_TX_POLARITY_FLIP |= Data[dataCount] ^ PAGE10_MEMORY.TX_POLARITY_FLIP;
                break;
#endif
                        
            case 0x82://130
#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[27] & BIT1)){//Implement when Page01h Byte155 bit[1] is 1.
					Data[dataCount] = PAGE10_MEMORY.TX_DISABLE;
					break;
                }
#endif

				//CMIS4.0_190516, Record the lanes when TX_DISABLE command accepted	
				SW_Flag.MODIFY_TX_DIS |= Data[dataCount] ^ PAGE10_MEMORY.TX_DISABLE;						
				break;
                        
#if TXSQ_ON
            case 0x83://131
// 	#if !CUSTOMIZABLE_A0 //RW byte can be wrote if not support
//                 if(!(PAGE01_MEMORY.PAGE1_MEMORY[27] & BIT2)){//Implement when Page01h Byte155 bit[2] is 1.
// 					Data[dataCount] = PAGE10_MEMORY.TX_SQUELCH_DISABLE;
// 					break;
//                 }
// 	#endif
                
                //SW_Flag.MODIFY_TX_SQ |= Data[dataCount] ^ PAGE10_MEMORY.TX_SQUELCH_DISABLE;
                break;
#endif
                             
#if TXFORCESQ_ON
            case 0x84://132
	#if !CUSTOMIZABLE_A0
				if(!(PAGE01_MEMORY.PAGE1_MEMORY[27] & BIT3)){//Implement when Page01h Byte155 bit[3] is 1.
					Data[dataCount] = PAGE10_MEMORY.TX_FORCE_SQUELCH;
					break;
				}
	#endif
                        
				//CMIS4.0_190516, Record the lanes when TX_FORCE_SQUELCH command accepted
                SW_Flag.MODIFY_TX_FORCE_SQ |= Data[dataCount] ^ PAGE10_MEMORY.TX_FORCE_SQUELCH;
                break;
#endif
			case 0x86://134	//Tx Input Eq Adaptation Freeze
				if(!(PAGE01_MEMORY.PAGE1_MEMORY[33] & BIT4)){//Implement when Page01h Byte161 bit[4] is 1.
					Data[dataCount] = PAGE10_MEMORY.TX_EQ_ADAPTION_FREEZE;	//v00.05 2020.10.31 add for request , but Tx adapt only support freeze
					break;
				}
				SW_Flag.MODIFY_TX_EQ_ADAPTION_FREEZE |= Data[dataCount] ^ PAGE10_MEMORY.TX_EQ_ADAPTION_FREEZE;
				break;  
			case 0x87://135	//Tx Input Eq Adaptation Store
				Data[dataCount] = 0x00;	//v11.33 add, 2020.02.19  (WO)
				break;
			case 0x88://136  //Tx Input Eq Adaptation Store  
				Data[dataCount] = 0x00;	//v11.33 add, 2020.02.19  (WO)
				break;
#if RX_POLARITY_FLIP_ON           
            case 0x89://137
	#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[28] & BIT0)){//Implement when Page01h Byte156 bit[0] is 1.
					Data[dataCount] = PAGE10_MEMORY.RX_POLARITY_FLIP;
					break;
                }
	#endif
                        
                SW_Flag.MODIFY_RX_POLARITY_FLIP |= Data[dataCount] ^ PAGE10_MEMORY.RX_POLARITY_FLIP;
                break;
#endif
                        
            case 0x8A://138
#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[28] & BIT1)){//Implement when Page01h Byte156 bit[1] is 1.
					Data[dataCount] = PAGE10_MEMORY.RX_DISABLE;
					break;
                }
#endif
                        
                SW_Flag.MODIFY_RX_DIS |= Data[dataCount] ^ PAGE10_MEMORY.RX_DISABLE;
                break;  
                          
#if RXSQ_ON
            case 0x8B://139
// 	#if !CUSTOMIZABLE_A0 //RW byte can be wrote if not support
// 				//v01.29d open
// 				if(!(PAGE01_MEMORY.PAGE1_MEMORY[28] & BIT2))//Implement when Page01h Byte156 bit[2] is 1.
// 				{
// 					Data[dataCount] = PAGE10_MEMORY.RX_SQUELCH_DISABLE;
// 					break;
// 				}
// 	#endif
                //CMIS4.0_190531, DSP not support for this feature
                SW_Flag.MODIFY_RX_SQ |= Data[dataCount] ^ PAGE10_MEMORY.RX_SQUELCH_DISABLE;
                break;
#else
			case 0x8B://139		//v11.33 add, 2020.02.19  (RW)
				//Not support by this DSP
				break;
#endif
                            
            case 0x8F://143//Apply DataPathInit	//P10-143
#if ONLY_ONE_BYTE_APPLY
                if(rx_count == 1){
					if(SW_Flag.SET0_APPLY_FLAG)
						SW_Flag.SET0_SET_APPLY_INIT_2 |= Data[dataCount];
					else
						SW_Flag.SET0_SET_APPLY_INIT_1 |= Data[dataCount];
                }
#else
				memcpy(&check_config.U8_data[0], &PAGE11_MEMORY.CONFIG_ERROR[0], sizeof(PAGE11_MEMORY.CONFIG_ERROR));
				for(uint8_t channel = 0; channel < 8; channel++)
				{
					if(Data[dataCount] & (0x01 << channel))
					{
						if((check_config.U32_data & InProgress) != InProgress)
						{
//							if( ((datapath_temp.U32_data & 0x0000000F) == DATA_PATH_ACTIVATED)  ||
//								((datapath_temp.U32_data & 0x0000000F) == DATA_PATH_Initialized)||
//								((datapath_temp.U32_data & 0x0000000F) == DATA_PATH_DEACTIVATED)  )
							{
								accept_channel |= (0x01 << channel);
								config_temp.U32_data |= (InProgress << (channel << 2));
							}
//							else
//							{
//								config_temp.U32_data |= (UNKNOWN << (channel << 2));
//							}
						}
					}
					else//沒下Apply的channel Errorcode 不變
					{
						config_temp.U32_data |= ((check_config.U32_data & 0x0000000F) << (channel << 2));
					}
					datapath_temp.U32_data >>= 4;
					check_config.U32_data >>= 4;
				}
				SW_Flag.SET0_SET_APPLY_INIT_1 |= (Data[dataCount] & accept_channel);
// 				memcpy(&ERRORCODE_BUFFER[0], &config_temp.U8_data[0], sizeof(ERRORCODE_BUFFER));
				memcpy(&PAGE11_MEMORY.CONFIG_ERROR[0], &config_temp.U8_data[0], sizeof(PAGE11_MEMORY.CONFIG_ERROR));
#endif
                Data[dataCount] = 0;	//clean this sram buffer

				memcpy(SW_Flag.pre_DataPath_State,PAGE11_MEMORY.DATAPATH_STATE,4);
                break;
                        
            case 0x90://Apply Immediate	//P10-144
#if ONLY_ONE_BYTE_APPLY
                if(rx_count == 1){
					if(SW_Flag.SET0_APPLY_FLAG)
						SW_Flag.SET0_SET_APPLY_IMME_2 |= Data[dataCount];
					else
						SW_Flag.SET0_SET_APPLY_IMME_1 |= Data[dataCount];
                }
#else
				memcpy(&check_config.U8_data[0], &PAGE11_MEMORY.CONFIG_ERROR[0], sizeof(PAGE11_MEMORY.CONFIG_ERROR));
				for(uint8_t channel = 0; channel < 8; channel++)
				{
					if(Data[dataCount] & (0x01 << channel))
					{
						if(((check_config.U32_data & InProgress) != InProgress))
						{
							if( ((datapath_temp.U32_data & 0x0000000F) == DATA_PATH_ACTIVATED) ||
								((datapath_temp.U32_data & 0x0000000F) == DATA_PATH_Initialized) )
							{
								accept_channel |= (0x01 << channel);
								config_temp.U32_data |= (InProgress << (channel << 2));
							}
							else//不能下immediate情況下channel Errorcode 不變
							{
								config_temp.U32_data |= ((check_config.U32_data & 0x0000000F) << (channel << 2));
							}
						}
					}
					else//沒下Apply的channel Errorcode 不變
					{
						config_temp.U32_data |= ((check_config.U32_data & 0x0000000F) << (channel << 2));
					}
					datapath_temp.U32_data >>= 4;
					check_config.U32_data >>= 4;
				}
				SW_Flag.SET0_SET_APPLY_IMME_1 |= (Data[dataCount] & accept_channel);
				memcpy(&ERRORCODE_BUFFER[0], &config_temp.U8_data[0], sizeof(ERRORCODE_BUFFER));
				memcpy(&PAGE11_MEMORY.CONFIG_ERROR[0], &config_temp.U8_data[0], sizeof(PAGE11_MEMORY.CONFIG_ERROR));
#endif
                Data[dataCount] = 0;	//clean this sram buffer
                break;
                        
            case 0x91://145
            case 0x92://146
            case 0x93://147
            case 0x94://148
            case 0x95://149
            case 0x96://150
            case 0x97://151
            case 0x98://152
                        
                break;
				
#if EQUALIZATION_ADAPTIVE
            case 0x99://153
	#if !CUSTOMIZABLE_A0
				//CMIS4.0_190531, DSP not support for this feature
				//if(!(PAGE01_MEMORY.PAGE1_MEMORY[33] & BIT3)){//Implement when Page01h Byte161 bit[3] is 1.
					//Data[dataCount] = PAGE10_MEMORY.S0_TX_ADAPTIVE_EQ_ENABLE;
					//break;
				//}
	#endif
				break;
#endif
                        
			case 0x9A://154		//Recall stored Tx Eq
			case 0x9B://155		//Recall stored Tx Eq
				break;			//v11.33 add, 2020.02.19  (RW)
                        
            case 0x9C://156
            case 0x9D://157
            case 0x9E://158
            case 0x9F://159
#if !CUSTOMIZABLE_A0
			//CMIS4.0_190531, DSP not support for this feature
			//if(!(PAGE01_MEMORY.PAGE1_MEMORY[33] & BIT2)){//Implement when Page01h Byte161 bit[2] is 1.
				//Data[dataCount] = PAGE10_MEMORY.S0_TX_EQ[Address - 0x9C];
				//break;
			//}
#endif
           
                break;

			//v1.10			//keep it alway 1, because INPHY DSP's CDR is always on
            case 0xA0://160	//Tx CDR Control
            case 0xA1://161	//Rx CDR Control
				break;

#if EMPHASIS              
            case 0xA2://162
            case 0xA3://163
            case 0xA4://164
            case 0xA5://165
    #if !CUSTOMIZABLE_A0
				if(!(PAGE01_MEMORY.PAGE1_MEMORY[34] & BIT3)){//Implement when Page01h Byte162 bit[3] is 1.
					Data[dataCount] = PAGE10_MEMORY.S0_RX_PRE_EQ[Address - 0xA2];
					break;
				}
    #endif
				break;
				
            case 0xA6://166
            case 0xA7://167
            case 0xA8://168
            case 0xA9://169
	#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[34] & BIT4)){//Implement when Page01h Byte162 bit[4] is 1.
					Data[dataCount] = PAGE10_MEMORY.S0_RX_POST_EQ[Address - 0xA6];
					break;
                }
	#endif
                      
                break;
#endif

#if AMPLITUDE                      
            case 0xAA://170
            case 0xAB://171
            case 0xAC://172
            case 0xAD://173
	#if !CUSTOMIZABLE_A0
                if(!(PAGE01_MEMORY.PAGE1_MEMORY[34] & BIT2)){//Implement when Page01h Byte162 bit[2] is 1.
					Data[dataCount] = PAGE10_MEMORY.S0_RX_AMPLITUDE[Address - 0xAA];
					break;
				}
	#endif
                        
                break;
#endif
			//v11.33 add, 2020.02.19
			//P10-180~208 all change to RW
            case 0xB4://180
			case 0xB5://181
			case 0xB6://182
			case 0xB7://183
			case 0xB8://184
			case 0xB9://185
			case 0xBA://186
			case 0xBB://187
			case 0xBC://188
			case 0xBD://189
			case 0xBE://190
			case 0xBF://191
			case 0xC0://192
			case 0xC1://193
			case 0xC2://194
			case 0xC3://195
			case 0xC4://196
			case 0xC5://197
			case 0xC6://198
			case 0xC7://199
			case 0xC8://200
			case 0xC9://201
			case 0xCA://202
			case 0xCB://203
			case 0xCC://204
			case 0xCD://205
			case 0xCE://206
			case 0xCF://207
			case 0xD0://208
			break;
			
			//case 0xD1://209
			//case 0xD2://210
			//case 0xD3://211
			//case 0xD4://212
                        
            case 0xD5://213
            case 0xD6:
            case 0xD7:
            case 0xD8:
            case 0xD9:
				//CMIS4.0_190531, DSP not support for this feature
                MSA_FLAG.maskStatus[0] |= (1 << (Address - 0xD1/*0xD5 - 0x04*/));
                break;
                        
            case 0xDA:
            case 0xDB:
            case 0xDC:
            case 0xDD:
            case 0xDE:
            case 0xDF:
            case 0xE0:
            case 0xE1:
                MSA_FLAG.maskStatus[1] |= (1 << (Address - 0xDA));
                break;
                        
            case 0xE2:
            case 0xE3:
                MSA_FLAG.maskStatus[0] |= (1 << (Address - 0xD9/*0xE2 - 0x09*/));
                break;
                        
            case 0xE4:
            case 0xE5:
            case 0xE6:
            case 0xE7:
                MSA_FLAG.maskStatus[1] |= (1 << (Address - 0xDC/*0xE4 - 0x08*/));
                break;
                        
			case 0xE8://CMIS4.1 Rx output status
				MSA_FLAG.maskStatus[0] |= RX_OUTPUT_STATUS_CHANGED_INT;
				break;
                        
            case 0xFF://Not used but need to judge roll over.
                Data[dataCount] = *((uint8_t*)&PAGE10_MEMORY + Address - 128);
                Address = 0x7F;
                break;
                        
            default://Other address isn't provided
                Data[dataCount] = *((uint8_t*)&PAGE10_MEMORY + Address - 128);
                break;
        }
        
		Address++;
		dataCount++;
	}

    
    memcpy((uint8_t*)&PAGE10_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength); 
    if(overRollWrite & BIT0){
		ucCount -= writeLength;
      
		bufOffsetAddr += writeLength;
		memOffsetAddr += writeLength;
		memOffsetAddr &= INV_BIT7;
      
		writeLength = MIN(ucCount, 128 - memOffsetAddr);
		writeLength = MIN(writeLength, 256 - bufOffsetAddr);
      
		memcpy((uint8_t*)&PAGE10_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
      
		if(ucCount > writeLength){
			bufOffsetAddr += writeLength;
			memOffsetAddr += writeLength;
			memOffsetAddr &= INV_BIT7;
			writeLength = ucCount - writeLength;
			memcpy((uint8_t*)&PAGE10_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		}
    } 
	//2020.02.04 add command, v11.32, copy Application to SRAM:SET0_BUFFERx
    if(SW_Flag.SET0_APPLY_FLAG)
		memcpy((uint8_t*)&SET0_BUFFER2, PAGE10_MEMORY.S0_APPLICATION_SELECT, 29);
    else
		memcpy((uint8_t*)&SET0_BUFFER1, PAGE10_MEMORY.S0_APPLICATION_SELECT, 29);

}

uint8_t ExecuteCmdPage13(uint16_t Address)
{
	uint8_t access, WriteEnable = 0, modifyValue;
	uint8_t *Data, ucCount = rx_count;
	uint8_t bufOffsetAddr = 0, dataCount, overRollWrite = 0, iCount, writeLength, memOffsetAddr;
	
	//Used to clear page14 lane by lane
	uint8_t i, checkbit = 0, RST_ERR_Info = 0;
	
	//This flag is used to configure during PRBS Assert, HOST/LINE/DUAL PRBS Mode Switch
	uint8_t reconfig_PRBS = 0;
	
	//v11.20 fix if write with 128 byte in once, then the chkPolling will not get the latest check 
	//add this byte to update the latest setting for byte 0xB1(177) 
	//To get the latest I2C Checker State
	static uint8_t checker_enable_line = 0, checker_enable_host = 0;
	
	//Vv01.31a add for check the pattern is vaild or not.
	uint16_t pattern_bit_check=0;
	uint8_t pattern_Sel=0;
	uint8_t pattern_Sel_Vaild_L=0,pattern_Sel_Vaild_H=0;
	uint8_t loopback_temporary_set=0;
	
	if(rx_count > 128)
	{
		//Get the starting address of last 128byte in Page
		Address += rx_count;
		Address |= BIT7;
		Address &= 0x00FF;
		
		//Get the starting index of last 128byte in i2c_rx_buffer
		bufOffsetAddr = rx_count - 128;
		
		overRollWrite |= BIT0;
		
		ucCount = 128;
	}
	else if((Address + rx_count) > 256)
	{
		overRollWrite |= BIT0;
	}
	
	Data = i2c_rx_buffer;
	
	memOffsetAddr = Address - 128;
	writeLength = MIN(ucCount, 128 - memOffsetAddr);
	writeLength = MIN(writeLength, 256 - bufOffsetAddr);
	dataCount = bufOffsetAddr;

	
	access = MSAPageAccess(0);//Protect flash section
	//access = TablePwd;


	for(iCount=0; iCount < ucCount; iCount++){
		switch(Address)
		{
			//Host side generator start 0x90~0x97 =====================================================================================
			case 0x90:	//P13:B144
// 						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.HostGenerator)[Address - 0x90]);
// 						SW_Flag.MODIFY_HOST_SIDE_GEN |= modifyValue;
// 						break;
						//Do not Enable PRBS if input loop back assert
// 						Data[dataCount] = (SW_Flag.DSP_Mode_Verify & Input_Loop_Back_Assert)?0x00:Data[dataCount];
						
						modifyValue = (Data[dataCount] ^ PAGE13_MEMORY.HostGenerator.Enable );
						if(modifyValue)
						{
							SW_Flag.DSP_Mode_Verify &= PRBS_Mode_Assert;
							//if PRBS assert, set flag, otherwise keep origin value
							if (Data[dataCount])
							{
								SW_Flag.DSP_Mode_Verify |= Host_PRBS_Mode;
								PAGE13_MEMORY.HostInputLoopbackEn = 0;
								PAGE13_MEMORY.MediaInputLoopbackEn = 0;
							}
							else
								SW_Flag.DSP_Mode_Verify &= Host_PRBS_DeAssert;
								
// 							SW_Flag.DSP_Mode_Verify |= (Data[dataCount])?Host_PRBS_Mode:(SW_Flag.DSP_Mode_Verify & Host_PRBS_DeAssert);
							
							SW_Flag.MODIFY_HOST_SIDE_GEN |= modifyValue;
							//HOST PRBS just Asserted, if HostGenerator.Enable is already assert, don't need reconfig PRBS
							reconfig_PRBS = (PAGE13_MEMORY.HostGenerator.Enable)?0:1;
							//Host PRBS just Closed, if I2C command is 0x00, don't need reconfig PRBS
							reconfig_PRBS |= (Data[dataCount])?0:1;
						}
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			#if Page13_TRx_POLARITY_Invert_On
			case 0x91:	//Host Generator invert support
			case 0x92:	//Host Generator invert support
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.HostGenerator)[Address - 0x91]);
//						SW_Flag.MODIFY_RX_POLARITY_FLIP |= modifyValue;
						if(modifyValue)
							SW_Flag.MODIFY_HOST_SIDE_GEN |= modifyValue;
						break;
			#else
			case 0x91:	//Host Generator swap not support
			case 0x92:	//Host Generator swap not support
						break; //v01.31 add, do nothing
			#endif //Page13_TRx_POLARITY_Invert_On

			case 0x93:	//Host Generator pre-FEC not support
						break; //v01.31 add, do nothing
						
			case 0x94:	//0X94-0X97 =  Host side Pattern Generator Select Controls
			case 0x95:
			case 0x96:
			case 0x97:	//P13:B148-151
			
						//v01.31a add, 如果設定到不支援的Pattern, 則不更新, 支援列表參照 P13:132-133
						pattern_bit_check=0;
						pattern_bit_check = (PAGE13_MEMORY.HostGenerationCapabilities[1] << 8) + PAGE13_MEMORY.HostGenerationCapabilities[0];
						pattern_Sel=0;
						pattern_Sel_Vaild_L=1;	//預設是支援的Pattern
						pattern_Sel_Vaild_H=1;	//預設是支援的Pattern
						//確認前4bit
						pattern_Sel = Data[dataCount] & 0x0F;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0xF0) | (PAGE13_MEMORY.HostGenerator.SelectControls[Address - 0x94] & 0x0F);
							pattern_Sel_Vaild_L = 0;						//標記Pattern 不支援
						//確認後4bit
						pattern_Sel = Data[dataCount] & 0xF0;
						pattern_Sel = pattern_Sel >> 4;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0x0F) | (PAGE13_MEMORY.HostGenerator.SelectControls[Address - 0x94] & 0xF0);
							pattern_Sel_Vaild_H = 0;	
						
			
						modifyValue = (Data[dataCount] ^ PAGE13_MEMORY.HostGenerator.SelectControls[Address - 0x94]);
						if((PAGE13_MEMORY.MediaInputLoopbackEn | PAGE13_MEMORY.HostInputLoopbackEn) == 0x00)
						{
							if((modifyValue & 0x0F) && (pattern_Sel_Vaild_L) )
								SW_Flag.MODIFY_HOST_SIDE_GEN |= BIT0 << ((Address - 0x94) * 2);
							if((modifyValue & 0xF0) && (pattern_Sel_Vaild_H) )
								SW_Flag.MODIFY_HOST_SIDE_GEN |= BIT1 << ((Address - 0x94) * 2);
						}
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Media side generator start 0x98~0x9F =====================================================================================
			//Media side generator
			case 0x98:	//P13:B152
// 						SW_Flag.MODIFY_MEDIA_SIDE_GEN |= (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.MediaGenerator)[Address - 0x98]);
// 						break;
						//Data[dataCount] &= 0x01;
						//Do not Enable PRBS if input loop back assert
// 						Data[dataCount] = (SW_Flag.DSP_Mode_Verify & Input_Loop_Back_Assert)?0x00:Data[dataCount];
						
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.MediaGenerator)[Address - 0x98]);
						if(modifyValue)
						{
							//if PRBS assert, set flag, otherwise keep origin value
							SW_Flag.DSP_Mode_Verify &= PRBS_Mode_Assert;
							if (Data[dataCount])
							{
								SW_Flag.DSP_Mode_Verify |= Media_PRBS_Mode;
								PAGE13_MEMORY.HostInputLoopbackEn = 0;
								PAGE13_MEMORY.MediaInputLoopbackEn = 0;
							}
							else
								SW_Flag.DSP_Mode_Verify &= Media_PRBS_DeAssert;
// 							SW_Flag.DSP_Mode_Verify |= (Data[dataCount])?Media_PRBS_Mode:(SW_Flag.DSP_Mode_Verify & Media_PRBS_DeAssert);
							
							SW_Flag.MODIFY_MEDIA_SIDE_GEN |= modifyValue;
							//HOST PRBS just Asserted, if HostGenerator.Enable is already assert, don't need reconfig PRBS
							reconfig_PRBS = (PAGE13_MEMORY.MediaGenerator.Enable)?0:1;
							//Host PRBS just Closed, if I2C command is 0x00, don't need reconfig PRBS
							reconfig_PRBS |= (Data[dataCount])?0:1;
						}
// 						if(modifyValue)
// 						{
// 							SW_Flag.MODIFY_MEDIA_SIDE_GEN |= modifyValue;
// 							//LINE PRBS Assert/Deassert
// 							reconfig_PRBS = 1;
// 						}
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			#if Page13_TRx_POLARITY_Invert_On						
			case 0x99:	//Media Generator invert supported
			case 0x9A:	//Media Generator swap supported
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.MediaGenerator)[Address - 0x99]);
//						SW_Flag.MODIFY_RX_POLARITY_FLIP |= modifyValue;
						if(modifyValue)
							SW_Flag.MODIFY_MEDIA_SIDE_GEN |= modifyValue;
						break;
			#else
			case 0x99:	//Media Generator swap not support
			case 0x9A:	//Media Generator swap not support
						break;
			#endif //Page13_TRx_POLARITY_Invert_On
 			case 0x9B:	//Media Generator pre-FEC not support
						break;	 //v01.31 add, do nothing
			case 0x9C:	//0X9C-0X9F =  Host side Pattern Generator Select Controls
			case 0x9D:
			case 0x9E:
			case 0x9F:	//P13:B156-159
			
						//v01.31a add, 如果設定到不支援的Pattern, 則不更新, 支援列表參照 P13:134-135
						pattern_bit_check=0;
						pattern_bit_check = (PAGE13_MEMORY.MediaGenerationCapabilities[1] << 8) + PAGE13_MEMORY.MediaGenerationCapabilities[0];
						pattern_Sel=0;
						pattern_Sel_Vaild_L=1;	//預設是支援的Pattern
						pattern_Sel_Vaild_H=1;	//預設是支援的Pattern
						//確認前4bit
						pattern_Sel = Data[dataCount] & 0x0F;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0xF0) | (PAGE13_MEMORY.MediaGenerator.SelectControls[Address - 0x9C] & 0x0F);
							pattern_Sel_Vaild_L = 0;						//標記Pattern 不支援
						//確認後4bit
						pattern_Sel = Data[dataCount] & 0xF0;
						pattern_Sel = pattern_Sel >> 4;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0x0F) | (PAGE13_MEMORY.MediaGenerator.SelectControls[Address - 0x9C] & 0xF0);
							pattern_Sel_Vaild_H = 0;						//標記Pattern 不支援
			
						modifyValue = (Data[dataCount] ^ PAGE13_MEMORY.MediaGenerator.SelectControls[Address - 0x9C]);
						if((PAGE13_MEMORY.MediaInputLoopbackEn | PAGE13_MEMORY.HostInputLoopbackEn) == 0x00)
						{
							if((modifyValue & 0x0F) && (pattern_Sel_Vaild_L) )
								SW_Flag.MODIFY_MEDIA_SIDE_GEN |= BIT0 << ((Address - 0x9C) * 2);
							if((modifyValue & 0xF0) && (pattern_Sel_Vaild_H) )
								SW_Flag.MODIFY_MEDIA_SIDE_GEN |= BIT1 << ((Address - 0x9C) * 2);
						}
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Host side checker start 0xA0~0xA7 =========================================================================================
			//Host side checker
			case 0xA0:	//P13:B160
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.HostChecker)[Address - 0xA0]);
						if(modifyValue)
						{
//							DEBUG_MEMORY.chkPolling &= ~HOST_POLLING;	// [Linus] DSP相關，後續再加
							SW_Flag.MODIFY_HOST_SIDE_CHK |= modifyValue;
							//From 0 -> 1
							SW_Flag.Host_PRBS_Clear = (modifyValue & (Data[dataCount]));
							//From 1 -> 0
							SW_Flag.Host_PRBS_Latch = (modifyValue & (~Data[dataCount]));
						}
						
						checker_enable_host = Data[dataCount];
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			#if Page13_TRx_POLARITY_Invert_On
			case 0xA1:	//Host Checker invert support
			case 0xA2:	//Host Checker swap support
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.HostChecker)[Address - 0xA1]);
//						SW_Flag.MODIFY_TX_POLARITY_FLIP |= modifyValue;
						if(modifyValue)
						 	SW_Flag.MODIFY_HOST_SIDE_CHK |= modifyValue;
						break;
			#else
			case 0xA1:	//Host Checker invert not support
			case 0xA2:	//Host Checker swap not support
						break;
			#endif //Page13_TRx_POLARITY_Invert_On

 			case 0xA3:	//Host Checker post-FEC not support
						break;	//v01.31 add, do nothing
			case 0xA4:
			case 0xA5:
			case 0xA6:
			case 0xA7:	//P13:B1164-167
			
						//v01.31a add, 如果設定到不支援的Pattern, 則不更新, 支援列表參照 P13:134-135
						pattern_bit_check=0;
						pattern_bit_check = (PAGE13_MEMORY.HostCheckingCapabilities[1] << 8) + PAGE13_MEMORY.HostCheckingCapabilities[0];
						pattern_Sel=0;
						pattern_Sel_Vaild_L=1;	//預設是支援的Pattern
						pattern_Sel_Vaild_H=1;	//預設是支援的Pattern
						//確認前4bit
						pattern_Sel = Data[dataCount] & 0x0F;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0xF0) | (PAGE13_MEMORY.HostChecker.SelectControls[Address - 0xA4] & 0x0F);
							pattern_Sel_Vaild_L = 0;						//標記Pattern 不支援
						//確認後4bit
						pattern_Sel = Data[dataCount] & 0xF0;
						pattern_Sel = pattern_Sel >> 4;
						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
							//Data[dataCount] = (Data[dataCount] & 0x0F) | (PAGE13_MEMORY.HostChecker.SelectControls[Address - 0xA4] & 0xF0);
							pattern_Sel_Vaild_H = 0;						//標記Pattern 不支援
			
						modifyValue = (Data[dataCount] ^ PAGE13_MEMORY.HostChecker.SelectControls[Address - 0xA4]);
						if((modifyValue & 0x0F) && (pattern_Sel_Vaild_L) )
						{
//							DEBUG_MEMORY.chkPolling &= ~HOST_POLLING;	// [Linus] DSP相關，後續再加
							SW_Flag.MODIFY_HOST_SIDE_CHK |= BIT0 << ((Address - 0xA4) * 2);
						}
						if((modifyValue & 0xF0) && (pattern_Sel_Vaild_H) )
						{
//							DEBUG_MEMORY.chkPolling &= ~HOST_POLLING;	// [Linus] DSP相關，後續再加
							SW_Flag.MODIFY_HOST_SIDE_CHK |= BIT1 << ((Address - 0xA4) * 2);
						}
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Media side checker start 0xA8~0xAF ========================================================================================
			//Media side checker
			case 0xA8:	//P13:B168
						modifyValue = (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.MediaChecker)[Address - 0xA8]);
						if(modifyValue){
//							DEBUG_MEMORY.chkPolling &= ~LINE_POLLING;	// [Linus] DSP相關，後續再加
							SW_Flag.MODIFY_MEDIA_SIDE_CHK |= modifyValue;
							//From 0 -> 1
							SW_Flag.Line_PRBS_Clear = (modifyValue & Data[dataCount]);
							//From 1 -> 0
							SW_Flag.Line_PRBS_Latch = (modifyValue & (~Data[dataCount]) );
						}
						
						checker_enable_line = Data[dataCount];
						
						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			#if Page13_TRx_POLARITY_Invert_On
			case 0xA9:  //Media Checker invert support
			case 0xAA:	//Media Checker swap support
 						modifyValue |= (Data[dataCount] ^ ((uint8_t*)&PAGE13_MEMORY.MediaChecker)[Address - 0xA9]);
 						if(modifyValue)
 							SW_Flag.MODIFY_MEDIA_SIDE_CHK |= modifyValue;
 						break;
			#else
			case 0xA9:	//Media Checker invert not support
			case 0xAA:	//Media Checker swap not support
						break;	//v01.31 add, do nothing
			#endif //Page13_TRx_POLARITY_Invert_On
 			case 0xAB:	//Media Checker post-FEC not support
			 			break;	//v01.31 add, do nothing
			case 0xAC:
			case 0xAD:
			case 0xAE:
			case 0xAF:	//P13:B172
				// [Linus] DSP相關，後續再加
//						//v01.31a add, 如果設定到不支援的Pattern, 則不更新, 支援列表參照 P13:134-135
//						pattern_bit_check=0;
//						pattern_bit_check = (PAGE13_MEMORY.MediaCheckingCapabilities[1] << 8) + PAGE13_MEMORY.MediaCheckingCapabilities[0];
//						pattern_Sel=0;
//						pattern_Sel_Vaild_L=1;	//預設是支援的Pattern
//						pattern_Sel_Vaild_H=1;	//預設是支援的Pattern
//						//確認前4bit
//						pattern_Sel = Data[dataCount] & 0x0F;
//						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
//							//Data[dataCount] = (Data[dataCount] & 0xF0) | (PAGE13_MEMORY.MediaChecker.SelectControls[Address - 0xAC] & 0x0F);
//							pattern_Sel_Vaild_L = 0;						//標記Pattern 不支援
//						//確認後4bit
//						pattern_Sel = Data[dataCount] & 0xF0;
//						pattern_Sel = pattern_Sel >> 4;
//						if(!(pattern_bit_check & (0x01 << pattern_Sel)))	//如果無值.代表不支援, 則還原成原本得設定
//							//Data[dataCount] = (Data[dataCount] & 0x0F) | (PAGE13_MEMORY.MediaChecker.SelectControls[Address - 0xAC] & 0xF0);
//							pattern_Sel_Vaild_H = 0;						//標記Pattern 不支援
//
//						modifyValue = (Data[dataCount] ^ PAGE13_MEMORY.MediaChecker.SelectControls[Address - 0xAC]);
//						if((modifyValue & 0x0F) && (pattern_Sel_Vaild_L == 1) )
//						{
//							DEBUG_MEMORY.chkPolling &= ~LINE_POLLING;
//							SW_Flag.MODIFY_MEDIA_SIDE_CHK |= BIT0 << ((Address - 0xAC) * 2);
//						}
//						if((modifyValue & 0xF0) && (pattern_Sel_Vaild_H == 1) )
//						{
//							DEBUG_MEMORY.chkPolling &= ~LINE_POLLING;
//							SW_Flag.MODIFY_MEDIA_SIDE_CHK |= BIT1 << ((Address - 0xAC) * 2);
//						}
//
//						SW_Flag.if_reconfigDSP_has_I2C_interrupt = 1;//2020.01.10 add, v11.29
						break;
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Byte 176 ~ 179 Controls start 0xB0~0xB3 ==================================================================================
			case 0xB0:  //Byte 176 : Clock source not support
						break;	//v01.31 add, do nothing
			case 0xB1:	//Byte 177 : Reset / Restart / Gate time
				// [Linus] DSP相關，後續再加
//						DEBUG_MEMORY.chkPolling = 0;
//
//						if(Data[dataCount] & BIT0)
//							UpdateTime = 5;//Update BER every 5s.
//						else
//							UpdateTime = 1;//Update BER every 1s.
//
//						modifyValue = Data[dataCount] ^ PAGE13_MEMORY.GeneralPRBSControls[1];
//
//						if( Data[dataCount] & BIT5)//if bit 5 = 1
//						{
//							//Set Byte177.Bit5 to 1b, the gate timers are stopped.
//							memcpy((uint8_t*)LATCHED_PAGE14_DIAGNOSTIC, (uint8_t*)PAGE14_DIAGNOSTIC, sizeof(LATCHED_PAGE14_DIAGNOSTIC));
//						}
//						else if(modifyValue & BIT5)	//if bit 5 from 1->0
//						{
//							//SetByte177.Bit5 to 0b, enabled the gate timers are restarted from 0 and the error information are reset and a new error accumulation gate period is restarted.
//							SW_Flag.pastTimer[HOST_SIDE] = 0;//Gate timers restarted from 0
//							DEBUG_MEMORY.gateTimer[HOST_SIDE] = 0;
//							SW_Flag.pastTimer[LINE_SIDE] = 0;
//							DEBUG_MEMORY.gateTimer[LINE_SIDE] = 0;
//							SW_Flag.MODIFY_HOST_SIDE_CHK |= PAGE13_MEMORY.HostChecker.Enable;
//							SW_Flag.MODIFY_MEDIA_SIDE_CHK |= PAGE13_MEMORY.MediaChecker.Enable;
//							SW_Flag.PRBS_Reset_Err_Inf_Host = 1;
//							SW_Flag.PRBS_Reset_Err_Inf_Media = 1;
//							//New error accumulation gate period is restarted
//							//memset((uint8_t*)PAGE14_DIAGNOSTIC, 0x00, sizeof(PAGE14_DIAGNOSTIC));
//							RST_ERR_Info = 1;
//						}
//						else//if bit 5 =0 and I2C write with 0
//						{
//							SW_Flag.pastTimer[HOST_SIDE] = 0;//Gate timers restarted from 0
//							DEBUG_MEMORY.gateTimer[HOST_SIDE] = 0;
//							SW_Flag.pastTimer[LINE_SIDE] = 0;
//							DEBUG_MEMORY.gateTimer[LINE_SIDE] = 0;
//							//Check the polling request from legacy checker state
//							DEBUG_MEMORY.chkPolling |= (PAGE13_MEMORY.HostChecker.Enable )?HOST_POLLING:0x00;
//
//							DEBUG_MEMORY.chkPolling |= (PAGE13_MEMORY.MediaChecker.Enable )?LINE_POLLING:0x00;
//
//							//If all checker is disable in this I2C Command, cancel the polling
//							if(SW_Flag.MODIFY_MEDIA_SIDE_CHK)
//								DEBUG_MEMORY.chkPolling = (checker_enable_line)?(DEBUG_MEMORY.chkPolling | HOST_POLLING):(DEBUG_MEMORY.chkPolling & (~LINE_POLLING));
//
//							if(SW_Flag.MODIFY_HOST_SIDE_CHK)
//								DEBUG_MEMORY.chkPolling = (checker_enable_host)?(DEBUG_MEMORY.chkPolling | LINE_POLLING):(DEBUG_MEMORY.chkPolling & (~HOST_POLLING));
//						}
						
						//SW_Flag.if_Reset_Error_info_B177_b5_has_I2C_interrupt = 1;	//2020.01.13 add, v11.29 for fix the bug while the reconfigDSP, set this bit will not active	//no use
						break;
			case 0xB2:	//Byte 178 : Clock Source code not support
			case 0xB3:  //Byte 179 : Reserve
						break;	//v01.31 add, do nothing
// 						SW_Flag.MODIFY_PRBS_FROM_MSAPAGE |= 1;
//						break;
			//--------------------------------------------------------------------------------------------------------------------------

			//Byte 180 ~ 183 Loopback Controls start 0xB4~0xB7 =========================================================================
			case 0xB4:	//Byte 180 : Media output loopback not implement
						//SW_Flag.MODIFY_PRBS_FROM_MSAPAGE |= CHECK_PRBS_STATUS;	//<<<<<<<<<<<<<<<<<<-===========
						Data[dataCount] = 0x00;//reject //refer CMIS 4.0 8.10.11	//v01.31 add, do nothing
						break;
			case 0xB6:	//Byte 182 : Host output loopback not implement
						Data[dataCount] = 0x00;//reject //refer CMIS 4.0 8.10.11	//v01.31 add, do nothing
						break;
			case 0xB5:	//Byte 181 : Media input  loopback     implement					
						loopback_temporary_set = Data[dataCount]?0xFF:0x00;	//v01.31 add, 當有任一channel設定, 則全部CH設起
						Data[dataCount] = ((SW_Flag.DSP_Mode_Verify & Host_Input_AND_PRBS))?0x00:loopback_temporary_set;
						SW_Flag.DSP_Mode_Verify = (Data[dataCount])?Media_Input_Loopback:(SW_Flag.DSP_Mode_Verify & Media_Input_DeAssert);

						if(Data[dataCount] ^ PAGE13_MEMORY.MediaInputLoopbackEn)
							SW_Flag.reconfig_LoopBack = 1;
//							reconfig_PRBS = 1;
						
						break;

			case 0xB7:	//Byte 183 : Host input  loopback     implement	
						loopback_temporary_set = Data[dataCount]?0xFF:0x00;	//v01.31 add, 當有任一channel設定, 則全部CH設起
						Data[dataCount] = (SW_Flag.DSP_Mode_Verify & Media_Input_AND_PRBS)?0x00:loopback_temporary_set;	//v01.31 revuse
						SW_Flag.DSP_Mode_Verify = (Data[dataCount])?Host_Input_Loopback:(SW_Flag.DSP_Mode_Verify & Host_Input_DeAssert);
							
						if(Data[dataCount] ^ PAGE13_MEMORY.HostInputLoopbackEn)
							SW_Flag.reconfig_LoopBack = 1;
//							reconfig_PRBS = 1;
						
						break;
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Byte 184 ~ 205 Reserved 0xB8~0xCB ========================================================================================
			//==========Reserved :  //0xB8~0xC3 ,184~195
			//==========Custom   :  //0xC4~0xCB ,196~205
			case 0xB8:
			case 0xB9:
			case 0xBA:
			case 0xBB:
			case 0xBC:
			case 0xBD:
			case 0xBE:
			case 0xBF:
			case 0xC0:
			case 0xC1:
			case 0xC2:
			case 0xC3:
			case 0xC4:
			case 0xC5:
			case 0xC6:
			case 0xC7:
			case 0xC8:
			case 0xC9:
			case 0xCA:
			case 0xCB:
			case 0xCC:
			case 0xCD:
			//case 0xCE:
			case 0xCF:
						break;	//v01.31 add, do nothing
			//--------------------------------------------------------------------------------------------------------------------------
			
			//Byte 206 ~ 213 Mask start 0xCE~0xD5 ======================================================================================
			case 0xCE:	//M-Loss of reference clock (Bit 7)
						//Data[dataCount] &= BIT7;
						break;	//v01.31 add, do nothing
			//case 0xCF://Reserved
			case 0xD0:	//M-Host Lane Pattern Checker Gating Complete
			case 0xD1:	//M-Media Lane Pattern Checker Gating Complete
			case 0xD2:	//M-Host Lane Pattern Generator LOL
			case 0xD3:	//M-Media Lane Pattern Generator LOL
			case 0xD4:	//M-Host Lane Pattern Checker LOL
			case 0xD5:	//M-Media Lane Pattern Checker LOL
						MSA_FLAG.maskStatus[2] |= (1 << (Address - 0xCE));	//mask the value in operation state
						break;
			//--------------------------------------------------------------------------------------------------------------------------

			//Byte 214 ~ 255 Reserved 0xD6~0xFF ========================================================================================
			//==========Reserved :  //0xD6~0xDF ,214~223
			case 0xD6:
			case 0xD7:
			case 0xD8:
			case 0xD9:
			case 0xDA:
			case 0xDB:
			case 0xDC:
			case 0xDD:
			case 0xDE:
			case 0xDF:
						break;	//v01.31 add, do nothing
			//--------------------------------------------------------------------------------------------------------------------------

			//Byte 224 ~ 240 User Pattern Input 0xE0 ~ 0xEF ========================================================================================
			case 0xE0:
			case 0xE1:
			case 0xE2:
			case 0xE3:
			case 0xE4:
			case 0xE5:
			case 0xE6:
			case 0xE7:
			case 0xE8:
			case 0xE9:
			case 0xEA:
			case 0xEB:
			case 0xEC:
			case 0xED:
			case 0xEE:
			case 0xEF:
						break;	//just update to sram
			//0xF0 ~ 0xFE no use	//v11.21 fix default setting
			case 0xF0:
			case 0xF1:
			case 0xF2:
			case 0xF3:
			case 0xF4:
			case 0xF5:
			case 0xF6:
			case 0xF7:
			case 0xF8:
			case 0xF9:
			case 0xFA:
			case 0xFB:
			case 0xFC:
			case 0xFD:
			case 0xFE:
						break;	//v01.31 add, do nothing
			//--------------------------------------------------------------------------------------------------------------------------
					
			case 0xFF://Not used but need to judge roll over.
 						//Data[dataCount] = *((uint8_t*)&PAGE13_MEMORY + Address - 128); //Return back to default value //v01.31 add, do nothing
						Address = 0x7F;//It will become 0x80 after "Address++", it used for roll over.
						break;
			default:
						if(access && (Address <= 0x8F))//if access and write flash section
							WriteEnable = COMMON_FLASH;
						else
							Data[dataCount] = *((uint8_t*)&PAGE13_MEMORY + Address - 128); //Return back to default value
						break;
		}
		
		Address++;
		dataCount++;
	}
	
	memcpy((uint8_t*)&PAGE13_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
	if(overRollWrite & BIT0)
	{
		ucCount -= writeLength;
		
		bufOffsetAddr += writeLength;
		memOffsetAddr += writeLength;
		memOffsetAddr &= INV_BIT7;
		
		writeLength = MIN(ucCount, 128 - memOffsetAddr);
		writeLength = MIN(writeLength, 256 - bufOffsetAddr);
		
		memcpy((uint8_t*)&PAGE13_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		
		if(ucCount > writeLength)
		{
			bufOffsetAddr += writeLength;
			memOffsetAddr += writeLength;
			memOffsetAddr &= INV_BIT7;
			writeLength = ucCount - writeLength;
			memcpy((uint8_t*)&PAGE13_MEMORY + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		}
	}
	
	//Clear Page14 by reset error information
	if(RST_ERR_Info)
	{
		for(i = 0; i<8; i++)
		{
			checkbit = 0x01 << i;
			if(PAGE13_MEMORY.HostChecker.Enable & checkbit)
			{
				//BER
				memset((uint8_t*)(&PAGE14_DIAGNOSTIC[2].HostBER[i]), 0x00, 2);
				//Host PRBS Count
				memset((uint8_t*)(&PAGE14_DIAGNOSTIC[0].PRBSCount[i]), 0x00, sizeof(PRBS_COUNT_MAP));
			}
			
			if(PAGE13_MEMORY.MediaChecker.Enable & checkbit)
			{
				//BER
				memset((uint8_t*)(&PAGE14_DIAGNOSTIC[2].MediaBER[i]), 0x00, 2);
				//Media PRBS Count
				memset((uint8_t*)(&PAGE14_DIAGNOSTIC[1].PRBSCount[i]), 0x00, sizeof(PRBS_COUNT_MAP));
				//SNR
				memset((uint8_t*)(&PAGE14_DIAGNOSTIC[3].MediaSNR[i]), 0x00, 2);
			}
		}
	}


	return WriteEnable;
}


void ExecuteCmdUpperPage2D(uint16_t Address)
{
// 	uint8_t  modifyValue; // access,WriteEnable = 0,
	uint8_t /**Data,*/ ucCount = rx_count;
	uint8_t bufOffsetAddr = 0, dataCount, overRollWrite = 0, iCount, writeLength, memOffsetAddr;

	if(rx_count > 128)
	{
		//Get the starting address of last 128byte in Page
		Address += rx_count;
		Address |= BIT7;
		Address &= 0x00FF;
		
		//Get the starting index of last 128byte in i2c_rx_buffer
		bufOffsetAddr = rx_count - 128;
		
		overRollWrite |= BIT0;
		
		ucCount = 128;
		
	}
	else if((Address + rx_count) > 256)
	{
		overRollWrite |= BIT0;
	}
	
// 	Data = i2c_rx_buffer;
	
	memOffsetAddr = Address - 128;
	writeLength = MIN(ucCount, 128 - memOffsetAddr);
	writeLength = MIN(writeLength, 256 - bufOffsetAddr);
	dataCount = bufOffsetAddr;
	
	for(iCount=0; iCount < ucCount; iCount++)
	{
		switch(Address)
		{
			//Mask for Page 2D
			case 0x80:
			case 0x81:
			case 0x82:
			case 0x83:
					MSA_FLAG.maskStatus[3] |= PARAMETER_1;	//indicate there is change
				break;
			
			case 0xFF:	//Not used but need to judge roll over.
					//It will become 0x80 after "Address++", it used for roll over.
					Address = 0x7F;
				break;
			default:
				break;
		}
		Address++;
		dataCount++;
	}

	//Update the new data to PAGE2D SRAM
	memcpy((uint8_t*)&Page2Dh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
	
	if(overRollWrite & BIT0)
	{
		ucCount -= writeLength;
		
		bufOffsetAddr += writeLength;
		memOffsetAddr += writeLength;
		memOffsetAddr &= INV_BIT7;
		
		writeLength = MIN(ucCount, 128 - memOffsetAddr);
		writeLength = MIN(writeLength, 256 - bufOffsetAddr);
		
		memcpy((uint8_t*)&Page2Dh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		
		if(ucCount > writeLength)
		{
			bufOffsetAddr += writeLength;
			memOffsetAddr += writeLength;
			memOffsetAddr &= INV_BIT7;
			writeLength = ucCount - writeLength;
			memcpy((uint8_t*)&Page2Dh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		}
	}
	
	
}

void ExecuteCmdUpperPage2F(uint16_t Address)
{
	//uint8_t  modifyValue; // access,WriteEnable = 0,
	uint8_t *Data;
	uint8_t ucCount = rx_count;
	uint8_t bufOffsetAddr = 0, dataCount, overRollWrite = 0, iCount, writeLength, memOffsetAddr;

	if(rx_count > 128)
	{
		//Get the starting address of last 128byte in Page
		Address += rx_count;
		Address |= BIT7;
		Address &= 0x00FF;
		
		//Get the starting index of last 128byte in i2c_rx_buffer
		bufOffsetAddr = rx_count - 128;
		
		overRollWrite |= BIT0;
		
		ucCount = 128;
		
	}
	else if((Address + rx_count) > 256)
	{
		overRollWrite |= BIT0;
	}
	
	Data = i2c_rx_buffer;
	
	memOffsetAddr = Address - 128;
	writeLength = MIN(ucCount, 128 - memOffsetAddr);
	writeLength = MIN(writeLength, 256 - bufOffsetAddr);
	dataCount = bufOffsetAddr;
	
	for(iCount=0; iCount < ucCount; iCount++)
	{
		switch(Address)
		{
			
			case 0x90:
				//v00.10 revise Latch Request function
				
				//if value change
				if(( Data[dataCount] & 0x80) ^ (Page2Fh_And_bank0.Latch_Request & 0x80) )
				{
					SW_Flag.VDM_Latch_Modify = 0x01;
					if(Data[dataCount] & 0x80)	//if bit 7 = 1, latch // freeze real time update, but still need fetch data!
					{
						SW_Flag.VDM_Latch |= 0x0F;
						Page2Fh_And_bank0.Latch_Done_or_Clear &= ~BIT7;	//clean bit 7 indicate latch on-going
					}
					else //if((Data[dataCount] & 0x80) == 0x00)	//if bit 7 = 0	//normal operation update real time VDM
					{
						SW_Flag.VDM_Latch = 0x00;
						Page2Fh_And_bank0.Latch_Done_or_Clear &= ~BIT6;	//clean bit 7 indicate latch clear and need reset min/avg/max
						
						if(CDB_M.Mode & BIT0)	//if CDB_PM mode in linked state
							SW_Flag.VDM_Latch_clean_Done_for_CDB_PM_clear_all_Flag = 1;
					}
				}

				break;
			
			case 0xFF:	//Not used but need to judge roll over.
				//It will become 0x80 after "Address++", it used for roll over.
				Data[dataCount] = *((uint8_t*)&Page2Fh_And_bank0 + Address - 128);
				Address = 0x7F;
				break;
			default:
				//Return back to default value
				Data[dataCount] = *((uint8_t*)&Page2Fh_And_bank0 + Address - 128);
			break;
		}
		Address++;
		dataCount++;
	}

	//Update the new data to PAGE2F SRAM
	memcpy((uint8_t*)&Page2Fh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
	
	if(overRollWrite & BIT0)
	{
		ucCount -= writeLength;
		
		bufOffsetAddr += writeLength;
		memOffsetAddr += writeLength;
		memOffsetAddr &= INV_BIT7;
		
		writeLength = MIN(ucCount, 128 - memOffsetAddr);
		writeLength = MIN(writeLength, 256 - bufOffsetAddr);
		
		memcpy((uint8_t*)&Page2Fh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		
		if(ucCount > writeLength)
		{
			bufOffsetAddr += writeLength;
			memOffsetAddr += writeLength;
			memOffsetAddr &= INV_BIT7;
			writeLength = ucCount - writeLength;
			memcpy((uint8_t*)&Page2Fh_And_bank0 + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		}
	}
	
}

extern ad5593r_t d0, d1;
extern HAL_StatusTypeDef mp5491_set_current(uint8_t channel_id, float target_current_mA,  uint8_t slew_rate_code,uint8_t bank);
extern HAL_StatusTypeDef mp5491_read_current(uint8_t channel_id, uint16_t *read_back_buf);
extern HAL_StatusTypeDef mp5491_write_all_registers_to_device(uint8_t bank);
void I2C_CommsState(void)
{
	uint8_t temp;
	uint8_t setCh;
	uint16_t acceptCh = 0;
	uint8_t reconfigDSPFlag = 0;
	uint8_t PRBSTemp[6] = {0};
	uint16_t rb1_dac12[8],rb2_dac12[8];
	uint8_t rb1_ch[8],rb2_ch[8];
	float Current_tmp;

//	if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY)//DSP & LDD/TIA CMD execute in MODULE_READY state
	{
		if(SW_Flag.ReInitLDD)
		{
			SW_Flag.ReInitLDD = 0;
//			LDD_INIT();
		}
		//TRX FLIP==================================================================================================
		if(SW_Flag.MODIFY_TX_POLARITY_FLIP)//v1.11 add for fix Polarity //v1.15 check
		{
			SW_Flag.MODIFY_TX_POLARITY_FLIP = 0;

#if TX_POLARITY_FLIP_ON
			//Tx Polarity Flip
//			TxPolarityControl();
#endif
		}
		if(SW_Flag.MODIFY_RX_POLARITY_FLIP)
		{
			SW_Flag.MODIFY_RX_POLARITY_FLIP = 0;

#if RX_POLARITY_FLIP_ON
			//Rx Polarity Flip
//			RxPolarityControl();
#endif
		}
		//TRX FLIP end==============================================================================================
	
		//Tx Adapt Freeze start
		if(SW_Flag.MODIFY_TX_EQ_ADAPTION_FREEZE)//v1.11 add for fix Polarity //v1.15 check
		{
//			reconfigDSPFlag |= TX_EQ_ADAPTION_FREEZE(SW_Flag.MODIFY_TX_EQ_ADAPTION_FREEZE,PAGE10_MEMORY.TX_EQ_ADAPTION_FREEZE);
			SW_Flag.MODIFY_TX_EQ_ADAPTION_FREEZE = 0;
		}
		//Tx Adapt Freeze end


		if(SW_Flag.MODIFY_SNR_READ)	//2019.09.25 original code
			SW_Flag.MODIFY_SNR_READ = 0;

		//page 13/14 start============================================================================================
		//page 13/14
		if(SW_Flag.MODIFY_HOST_SIDE_GEN)
		{
			__disable_irq();
			SW_Flag.MODIFY_HOST_SIDE_GEN = 0;
			PRBSTemp[0] = PAGE13_MEMORY.HostGenerator.Enable;
			__enable_irq();
			// [Linus] DSP相關，後續再加
//			DSP_PRBS_GEN_MON_CMIS_EN(HTX_SIDE,PRBSTemp[0]);
//
//			SW_Flag.MODIFY_PRBS_FROM_MSAPAGE |= IN_PRBS;
		}

		//page 13/14
		if(SW_Flag.MODIFY_MEDIA_SIDE_GEN)
		{
			__disable_irq();
			SW_Flag.MODIFY_MEDIA_SIDE_GEN = 0;
			PRBSTemp[1] = PAGE13_MEMORY.MediaGenerator.Enable;
			__enable_irq();

//			DSP_PRBS_GEN_MON_CMIS_EN(LTX_SIDE,PRBSTemp[1]);	// [Linus] DSP相關，後續再加
			// [Linus] DSP相關，後續再加
//			SW_Flag.MODIFY_PRBS_FROM_MSAPAGE |= IN_PRBS;
//
//			MediaPolarityControl(PRBSTemp[1], LTX_SIDE);
		}


		//page 13/14
		if(SW_Flag.MODIFY_HOST_SIDE_CHK)
		{
			__disable_irq();
			PRBSTemp[2] = SW_Flag.MODIFY_HOST_SIDE_CHK;
			SW_Flag.MODIFY_HOST_SIDE_CHK = 0;
			PRBSTemp[4] = PAGE13_MEMORY.HostChecker.Enable;//Enabling channel in this moment
			__enable_irq();


			//Clear MSA Flag if checker de-assert
			MSA_FLAG.HostChkLOLStatus &= PAGE13_MEMORY.HostChecker.Enable;
		}

		//page 13/14
		if(SW_Flag.MODIFY_MEDIA_SIDE_CHK)
		{
			__disable_irq();
			PRBSTemp[3] = SW_Flag.MODIFY_MEDIA_SIDE_CHK;
			SW_Flag.MODIFY_MEDIA_SIDE_CHK = 0;
			PRBSTemp[5] = PAGE13_MEMORY.MediaChecker.Enable;//Enabling channel in this moment
			__enable_irq();


//			MediaPolarityControl(PRBSTemp[3], LRX_SIDE);	// [Linus] DSP相關，後續再加
			//Clear MSA Flag if checker de-assert
			MSA_FLAG.MediaChkLOLStatus &= PAGE13_MEMORY.MediaChecker.Enable;
		}

		//2020.01.09, v11.27 if Gen or Chk change to all disable , reconfig DSP
		if(	((SW_Flag.pre_PAGE13_MEMORY_MediaChecker_Enable  ^ PAGE13_MEMORY.MediaChecker.Enable)	||\
			 (SW_Flag.pre_PAGE13_MEMORY_HostChecker_Enable   ^ PAGE13_MEMORY.HostChecker.Enable)		||\
			 (SW_Flag.pre_AGE13_MEMORY_MediaGenerator_Enable ^ PAGE13_MEMORY.MediaGenerator.Enable)	||\
			 (SW_Flag.pre_PAGE13_MEMORY_HostGenerator_Enable ^ PAGE13_MEMORY.HostGenerator.Enable)          )	&&\
				((!PAGE13_MEMORY.MediaChecker.Enable) && \
				 (!PAGE13_MEMORY.HostChecker.Enable)  && \
				 (!PAGE13_MEMORY.MediaGenerator.Enable) && \
				 (!PAGE13_MEMORY.HostGenerator.Enable)	   )	\
			)
		{
			SW_Flag.Reconfig_DSP |= 1;
//			SW_Flag.MODIFY_PRBS_FROM_MSAPAGE |= CHECK_PRBS_STATUS;	// [Linus] DSP相關，後續再加
		}
		SW_Flag.pre_PAGE13_MEMORY_MediaChecker_Enable  = PAGE13_MEMORY.MediaChecker.Enable;
		SW_Flag.pre_PAGE13_MEMORY_HostChecker_Enable   = PAGE13_MEMORY.HostChecker.Enable;
		SW_Flag.pre_AGE13_MEMORY_MediaGenerator_Enable = PAGE13_MEMORY.MediaGenerator.Enable;
		SW_Flag.pre_PAGE13_MEMORY_HostGenerator_Enable = PAGE13_MEMORY.HostGenerator.Enable;

		SW_Flag.if_reconfigDSP_has_I2C_interrupt = 0;//2020.01.10 add, v11.29


		if(SW_Flag.MODIFY_RX_DIS)
		{
			__disable_irq();
			temp = SW_Flag.MODIFY_RX_DIS;
			SW_Flag.MODIFY_RX_DIS = 0;
			__enable_irq();

			//Rx Disable
//			RxOutput(temp, PAGE10_MEMORY.RX_DISABLE);
		}

		//V01.29d add for feature use
		if(SW_Flag.MODIFY_RX_SQ)
		{
			__disable_irq();
			temp = SW_Flag.MODIFY_RX_SQ;
			SW_Flag.MODIFY_RX_SQ = 0;
			__enable_irq();

			//Rx SQ Disable
//			RxOutputSquelchDisable(temp, PAGE10_MEMORY.RX_SQUELCH_DISABLE);
		}

		//Copy to Latch if any lane is Frozen
		if(SW_Flag.Line_PRBS_Latch || SW_Flag.Host_PRBS_Latch)
		{	// [Linus] DSP相關，後續再加
//			CopyToLatch(LRX_SIDE, SW_Flag.Line_PRBS_Latch);
//			CopyToLatch(HRX_SIDE, SW_Flag.Host_PRBS_Latch);
		}

		// [Linus] DSP相關，後續再加
//		if(PRBSTemp[2])	//if page13.0xA0 host-chk has changed
//		{
//			//Host side checker
//
//			if(PRBSTemp[4])
//			{
//				//if pre host checker is enable
//				//Clean accumulator
//				SW_Flag.pastTimer[HOST_SIDE] = 0;
//
//				if(!(DEBUG_MEMORY.chkPolling & HOST_POLLING))
//				{
//					//Clean all remained value when "checker polling status" change from disable to enable.
//					DEBUG_MEMORY.gateTimer[HOST_SIDE] = 0;
//					DEBUG_MEMORY.chkPolling |= HOST_POLLING;
//					ClearPRBSCount(SW_Flag.Host_PRBS_Clear, HRX_SIDE);
//					SW_Flag.Host_PRBS_Clear = 0;
//				}
//
//				DSP_PRBS_GEN_MON_CMIS_EN(HRX_SIDE,PRBSTemp[4]);
//
//				CDB_TCC_Flag.F_DSP_CMIS_HOST_PRBS = 0;
//
//				DSP_CLR_HOST_PRBS(PRBSTemp[4]);//Clean DSP checker buffer
//			}
//		}

		// [Linus] DSP相關，後續再加
//		if(PRBSTemp[3])	//if page13.0xA8 line-chk has changed	//SW_Flag.MODIFY_MEDIA_SIDE_CHK
//		{
//			//Media side checker
//
//
//			if(PRBSTemp[5])//page13.0xA8 value	//PAGE13_MEMORY.MediaChecker.Enable
//			{
//				//Clean accumulator
//				SW_Flag.pastTimer[LINE_SIDE] = 0;
//
//				if(!(DEBUG_MEMORY.chkPolling & LINE_POLLING)){
//					//Clean all remained value when "checker polling status" change from disable to enable.
//					DEBUG_MEMORY.gateTimer[LINE_SIDE] = 0;
//					DEBUG_MEMORY.chkPolling |= LINE_POLLING;
//					ClearPRBSCount(SW_Flag.Line_PRBS_Clear, LRX_SIDE);
//					SW_Flag.Line_PRBS_Clear = 0;
//				}
//
//				DSP_PRBS_GEN_MON_CMIS_EN(LRX_SIDE,PRBSTemp[5]);
//
//				CDB_TCC_Flag.F_DSP_CMIS_LINE_PRBS = 0;
//
//				DSP_CLR_LINE_PRBS(PRBSTemp[5]);
//			}
//		}

		if(SW_Flag.PMIC_Voltage_Change_Flag)
		{
			SW_Flag.PMIC_Voltage_Change_Flag= 0;
//			PMIC_voltage_setting();
		}

		if (I2C_S_FLAG.EXECUTE.CMD_IS.DSP)
		{
//			DSP_EXECUTE_CMD_CHECK();
			I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 0;
		}

		if(SW_Flag.TIA_Read_All)
		{
			if(SW_Flag.TIA_Read_All & 0x01)
			{
				SW_Flag.TIA_Read_All &= 0xFE;
				TIA_read_All(0);
			}
			else if(SW_Flag.TIA_Read_All & 0x02)
			{
				SW_Flag.TIA_Read_All &= 0xFD;
				TIA_read_All(1);
			}
		}

		if(SW_Flag.TIA_Initial)
		{
			if(SW_Flag.TIA_Initial & 0x01)
			{
				SW_Flag.TIA_Initial &= 0xFE;
				TIA_Initial(0);
			}
			else if(SW_Flag.TIA_Initial & 0x02)
			{
				SW_Flag.TIA_Initial &= 0xFD;
				TIA_Initial(1);
			}
		}

		HAL_StatusTypeDef st;
		if(SW_Flag.AD5593R_1_Act)
		{
			SW_Flag.AD5593R_1_Act = 0;
			st = AD5593R_Set_CtrlReg(&d0, &DAC[0]);
			for(uint8_t i=0 ; i<8 ; i++)
			{
				st = AD5593R_Set_DAC_Raw(&d0, i, DAC[0].DAC_WR_0_7[i]);
				delay_ms(1);
			}
			st = AD5593R_ReadAllToMap(&d0, &DAC[0]);
		}

		if(SW_Flag.AD5593R_2_Act)
		{
			SW_Flag.AD5593R_2_Act = 0;
			AD5593R_Set_CtrlReg(&d1, &DAC[1]);
			for(uint8_t i=0 ; i<8 ; i++)
			{
				AD5593R_Set_DAC_Raw(&d1, i, DAC[1].DAC_WR_0_7[i]);
			}
			AD5593R_ReadAllToMap(&d1, &DAC[1]);
		}

		if(SW_Flag.LDD_Act)
		{
			SW_Flag.LDD_Act = 0;
			mp5491_write_all_registers_to_device(0);
			mp5491_read_all_registers_to_map(0);
//			for(uint8_t i=0 ; i<4 ; i++)
//			{
//				Current_tmp = (float)Temp.LDD_Current_Code[i] * 0.25f;
//				if(Current_tmp > 250.0f)	Current_tmp = 250.0f;
//				mp5491_set_current(i+1, Current_tmp, 0x00, 0);
//				mp5491_read_current(i+1, &Temp.LDD_Current_Code_Rb[i]);
//			}
		}
	}

	setCh = SW_Flag.SET0_SET_APPLY_INIT_1 | SW_Flag.SET0_SET_APPLY_IMME_1;
	if(setCh)
	{
		if(SW_Flag.SET0_SET_APPLY_INIT_1)
		{
//			acceptCh = Apply_DPInit_CheckSetValid(SW_Flag.SET0_SET_APPLY_INIT_1);
			SW_Flag.SET0_SET_APPLY_INIT_1 = 0;
			if(acceptCh)
			{
				//ApplyInit, Load the setting in DataPathInit State
				SM_Reg.Datapath_Init = acceptCh & 0xFF;
				SM_Reg.Apply_Init	 = (acceptCh >> 8) & 0xFF;
			}
		}
	
		if(SW_Flag.SET0_SET_APPLY_IMME_1)
		{
//			acceptCh = Apply_Immediate_CheckSetValid(SW_Flag.SET0_SET_APPLY_IMME_1);
			SW_Flag.SET0_SET_APPLY_IMME_1 = 0;
		}
		if(acceptCh & 0xFF)
		{
//			setToActiveCTLE(acceptCh);
		}
	
		//write to table
		if(((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_LOWPOWER_STATE) && SM_Reg.Apply_Init)
		{//If LP Mode, direct update Datapath here. 202108013
			SM_Reg.Apply_Init = 0;
//			DataPath_Config();
		}
	
	}
}

uint8_t setActiveControl(uint8_t acceptCh)
{
// [Linus] DSP相關，後續再加
//	uint8_t DP_count = 0;
//	uint8_t protocol_mode;
//
//	for(DP_count=0;DP_count<SM_Reg.Dp_counts;DP_count++)
//	{
//		protocol_mode = SM_Reg.DSP_Protocol[DP_count];
//		if(SM_Reg.Dp_Group[DP_count] == acceptCh)
//		{
//			//Make sure this data path can be modified.
//			switch(protocol_mode)
//			{
//				case CAPI_MODE_400G:
//					DSP_GLOBAL.chip_mode.func_mode				= CAPI_MODE_400G;
//					DSP_GLOBAL.chip_mode.fec_term				= CAPI_LANE_FEC_TERM_BYPASS;
//					DSP_GLOBAL.chip_mode.line_fec_type			= CAPI_LINE_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.host_fec_type			= CAPI_HOST_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.bh_br					= CAPI_BH_BR_106_25;
//					DSP_GLOBAL.chip_mode.lw_br					= CAPI_LW_BR_106_25;
//					DSP_GLOBAL.chip_mode.line_lane.modulation	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.line_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//					DSP_GLOBAL.chip_mode.host_lane.modulation 	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.host_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//				break;
//
//				case CAPI_MODE_200G:
//					DSP_GLOBAL.chip_mode.func_mode				= CAPI_MODE_200G;
//					DSP_GLOBAL.chip_mode.fec_term				= CAPI_LANE_FEC_TERM_BYPASS;
//					DSP_GLOBAL.chip_mode.line_fec_type			= CAPI_LINE_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.host_fec_type			= CAPI_HOST_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.bh_br					= CAPI_BH_BR_106_25;
//					DSP_GLOBAL.chip_mode.lw_br					= CAPI_LW_BR_106_25;
//					DSP_GLOBAL.chip_mode.line_lane.modulation	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.line_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//					DSP_GLOBAL.chip_mode.host_lane.modulation 	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.host_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//				break;
//
//				case CAPI_MODE_100G:
//					DSP_GLOBAL.chip_mode.func_mode				= CAPI_MODE_100G;
//					DSP_GLOBAL.chip_mode.fec_term				= CAPI_LANE_FEC_TERM_BYPASS;
//					DSP_GLOBAL.chip_mode.line_fec_type			= CAPI_LINE_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.host_fec_type			= CAPI_HOST_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.bh_br					= CAPI_BH_BR_106_25;
//					DSP_GLOBAL.chip_mode.lw_br					= CAPI_LW_BR_106_25;
//					DSP_GLOBAL.chip_mode.line_lane.modulation	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.line_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//					DSP_GLOBAL.chip_mode.host_lane.modulation 	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.host_lane.lane_mask  	= SM_Reg.Dp_Group[DP_count];
//					break;
//
//				default :
//					DSP_GLOBAL.chip_mode.func_mode				= CAPI_MODE_100G;
//					DSP_GLOBAL.chip_mode.fec_term				= CAPI_LANE_FEC_TERM_BYPASS;
//					DSP_GLOBAL.chip_mode.line_fec_type			= CAPI_LINE_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.host_fec_type			= CAPI_HOST_FEC_TYPE_NA;
//					DSP_GLOBAL.chip_mode.bh_br					= CAPI_BH_BR_106_25;
//					DSP_GLOBAL.chip_mode.lw_br					= CAPI_LW_BR_106_25;
//					DSP_GLOBAL.chip_mode.line_lane.modulation	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.line_lane.lane_mask  = SM_Reg.Dp_Group[DP_count];
//					DSP_GLOBAL.chip_mode.host_lane.modulation 	= CAPI_MODULATION_PAM4;
//					DSP_GLOBAL.chip_mode.host_lane.lane_mask  = SM_Reg.Dp_Group[DP_count];
//				break;
//			}
//			DSP_Chip_Mode_Config();
//		}
//	}
}

void writeActiveSetToDevice(uint8_t modifyCh, uint8_t reconfigDSPFlag)
{

}

void writeActiveSetToDevice_direct(uint8_t modifyCh)
{

}

