/*
 * App_CDB_CMD_OPT.c
 *
 * Created: 2018/12/26 14:11:39
 *  Author: ZhiWei_Yin
 *  Revise: 2019/08/14
 *  Author: Rick_Chen
 *
 */ 


#include "All_Include.h"

#if CDB_Function


const  char *live_update_key = "LIVE_UPDATE"; //Live update reset keywords v00.09 


const  char *file_info		= "OSFP-800G-SR8-AOC-BRCM";

const  char *file_info_read		= "_READ";	//for CMD_0101 Start Firmware Download use with read command
//2020.10.13 add for DSP loader use via CDB 
const  char *file_info_DSP		= "DSP";	//for CMD_0101 to identify the DSP FW use

	
static uint8_t LPL_WRITE_BUFFER[FLASH_ONE_PAGE_SIZE] = {0xFF};
static uint16_t LPL_BUFFER_COUNT = 0;

//uint8_t temp[FLASH_ONE_PAGE_SIZE] = {0};	//for copy area access

//CMD_0040h return value
const uint8_t module_features_default_value[]=
{
	//B136_CDB flags
	0x00,
	//B137_reserved
	0x00,
	//B138_CMDs 0000h-0007h support
	//8bit
	//b7 = CMD_0007h....
	//b0 = CMD_0000h
	#if !CDB_CMIS4_1	//CMIS 4.0 there is support CMD_0003h
		#if password_change_En
			0x0F,//CMD_0000h En		//<-------------------------------------
				 //CMD_0001h En		//<-------------------------------------
				 //CMD_0002h En		//<-------------------------------------
				 //CMD_0003h En		//<-------------------------------------
				 //CMD_0004h Dis
		#else
				 //remove CMD 0002
			0x0B,//CMD_0000h En		//<-------------------------------------
				 //CMD_0001h En		//<-------------------------------------
				 //CMD_0002h Dis	//<-------------------------------------
				 //CMD_0003h En		//<-------------------------------------
				 //CMD_0004h Dis		
		#endif
	#else				//CMIS 4.1 no support CMI_0003h
		#if password_change_En
			0x07,//CMD_0000h En		//<-------------------------------------
				 //CMD_0001h En		//<-------------------------------------
				 //CMD_0002h En		//<-------------------------------------
				 //CMD_0003h Dis	//<-------------------------------------
				 //CMD_0004h Dis
		#else
				 //remove CMD 0002
			0x03,//CMD_0000h En		//<-------------------------------------
				 //CMD_0001h En		//<-------------------------------------
				 //CMD_0002h Dis	//<-------------------------------------
				 //CMD_0003h Dis	//<-------------------------------------
				 //CMD_0004h Dis
		#endif
	#endif
	//B139_CMDs 0008h-000Fh support
	0x00,
	//B140_CMDs 0010h-0017h support
	0x00,
	//B141_CMDs 0018h-001Fh support
	0x00,
	//B142_CMDs 0020h-0027h support
	0x00,
	//B143_CMDs 0028h-002Fh support
	0x00,
	//B144_CMDs 0030h-0037h support
	0x00,
	//B145_CMDs 0038h-003Fh support
	0x00,
	//B146_CMDs 0040h-0047h support
	0x0F,//CMD_0040h En		//<-------------------------------------
		 //CMD_0041h En		//<-------------------------------------
		 //CMD_0042h En		//<-------------------------------------
		 //CMD_0043h En		//<-------------------------------------
	//B147_CMDs 0048h-004Fh support
	0x00,
	//B148_CMDs 0050h-0057h support
	0x00,
	//B149_CMDs 0058h-005Fh support
	0x00,
	//B150_CMDs 0060h-0067h support
	0x00,
	//B151_CMDs 0068h-006Fh support
	0x00,
	//B152_CMDs 0070h-0077h support
	0x00,
	//B153_CMDs 0078h-007Fh support
	0x00,
	//B154-169_CMDs 0080h-00FFh support
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00,	0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	//B170_Max CDB Cmd Time(MSB) ms
	0x00,
	//B171_Max CDB Cmd Time(LSB) ms
	0x00
	//B172-255_Not returned 172-255
};

//CMD_0041h return value
const uint8_t fw_default_value[]=
{
	#if !CDB_CMIS4_1	//CMIS 4.0
		//B136_Firmware download password type
		0x80,	//download unlocked by standard MSA password
	#else		//CMIS 4.1
		0x00,	//Reserved
	#endif //#if !CDB_CMIS4_1
	//B137_Copy, Abort, Full Image Readback
	0x87 ,	//bit 7		1    : Full Image Readback Supported
			//bit 6-4	000  : Reserved
			//bit 3		0    : max duration multiplier M is 1
			//bit 2		1    : Skipping erased blocks Supported?
			//bit 1		1    : Copy CMD_0108h Support
			//bit 0		1    : Abort CMD_0102h Supported
	//B138_Start command payload size : 0x40 = 64 Byte	//需從header 讀出的資料長度
	0x40,
	//B139_Erased Byte, after erase, will fill with 0xFF
	0xFF,
	//B140_bsize = (bsize + 1)*8	// FF = 2048 Bytes
	0xFF,
	//B141_Write LPL / EPL, 11h = Both
	0x11,
	//B142_Read LPL / EPL, 11h = Both
	0x11,
	#if Ext_Flash
	//B143_Run Image A or B, //00:traffic is affected //01:Module will do it best to maintain traffic	//all this timing is base on SPI 1MHz
	0x01,
	//B144-145_CMD start(CMD_0101h) max time(msb,ms)	//0x1964 =	6.5s	//erase all tire length in 406k, 406k/32k*0.5s=6.34375s (max) _ for APP EEPROM IS25LP016D
	0x19, 0x64,											//		   10.0s	//					   DSP 608K, 608k/32k*0.5s=9.5    s (max) _ for DSP EEPROM , but DSP size may < 200k , so.... actually time will smaller then this max
	//B146-147_CMD abort(CMD_0102h) max time(msb,ms)	//0x001E =  30ms	//max 50ms	(abort)	//polling timing
	0x00, 0x1E,
	//B148-149_CMD write(CMD_0103h) max time(msb,ms)	//0x001E =	30ms	//write lpl 112 Byte, alignment 512byte write to EEPROM < 256 Byte max = 0.8ms
	0x00, 0x1E,																//use polling timing
	//B150-151_CMD complete(CMD_0107h) max time(msb,ms)	//0x2710 =  10s		//need read out the total code fraom EEPROM, SPI transfer timing = 406(k)*1024*10(us) = 4.15744 s
	0x27, 0x10,																//4.1s + Cal crc32 timing -> 4500ms
	//B152-153_CMD copy(CMD_0108h) max time(msb,ms)		//0x7530 =  30s		//erase time refer above B144-145 = 6.5s
	0x75, 0x30																//read time  refer above B150-151 = 4.1s
																			//write time = 406(k)*1024/256*0.8ms = 1.3s, write to MCU's flash
																			//write transfer time = 4.1s
																			//-----need contain CMD_0107 CRC ,CMIS 4.1 p229
																			//CMD_0107 = 4.5s													
																			//Total = 6.5 + 4.1 + 1.3 + 4.1 + 4.5 = 20.5s
	//154-255 not returned													//copy data from flash to sram ~10ms?
	#else
// 	//B143_Run Image A or B, //00:traffic is affected //01:Module will do it best to maintain traffic
// 	0x00,
// 	//B144-145_CMD start(CMD_0101h) max time(msb,ms)	//0x00FF =	  3s	//erase all tire length in 112k, 112*4*6ms=2688ms (max)
// 	0x0B, 0xB8,
// 	//B146-147_CMD abort(CMD_0102h) max time(msb,ms)	//0x00FF =  30ms	//min 10ms	(abort)
// 	0x00, 0x1E,
// 	//B148-149_CMD write(CMD_0103h) max time(msb,ms)	//0x00FF =	30ms	//writh lpl 112 Byte = 2 time of wrtie 64 Byte = 10ms*2
// 	0x00, 0x1E,
// 	//B150-151_CMD complete(CMD_0107h) max time(msb,ms)	//0x00FF =  1s		//min 1s	
// 	0x03, 0xE8,
// 	//B152-153_CMD copy(CMD_0108h) max time(msb,ms)		//0x00FF =  5.5s	//erase 112k = 2688ms
// 	0xD6, 0xD8																//write 112k = 112*10ms*2 = 2240ms //write 4k one time
// 	//154-255 not returned													//copy data from flash to sram < 50ms
	#endif	//#if Outer_Flash

	//154-255 not returned													//
};

//CMD_0042h
const uint8_t pm_features_defalut_value[]=
{
	//B136		CMDs 0200h-0207h support?	//8bit, b7= 0207h/....b0=0200h
	0x03,		//v00.08 add support CMD_0200,0201
	//B137		CMDs 0208h-020Fh support?
	0x00,		//Reserved area
	//B138		CMDs 0210h-0217h support?
	0xFF,		//	0210h-0217h	//v00.10 add support CMD_0210~0217
	
	//B139-151	CMDs 0218h-027Fh support?	//8bit*13Byte
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	
	//B152		CMDs 0280h-0287h support?
	0x00,		//v00.08 
	//B153		CMDs 0288h-028Fh support?
	0x00,		//Reserved area
	//B154		CMDs 0290h-0297h support?
	0x01,		//v00.08 add support CMD_0290
	
	//B155-167	CMDs 0298h-02FFh support? //8bit*13Byte
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	//168-255	NOT returned
};

//CMD_0043h
const uint8_t bert_features_defalut_value[]=
{
	//B136		CMDs 0300h-0307h support	//8bit, b7= 0207h/....b0=0200h
	0x00,
	//B137		CMDs 0308h-030Fh support	//8bit, b7= 020Fh/....b0=0208h
	0x00,
	//B138-151	CMDs 0310h-037Fh support	//8bit*14Byte
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	//B152_CMDs 0380h-0387h
	0x00,
	//B153-167	CMDs 0388h-03FFh support //8bit*14Byte
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	//168-255	NOT returned
};

static bool check_cdb_checkcode_and_lpl_epl_len(uint8_t lpl_standard_len, bool need_check_lpl_len_flag, uint16_t epl_standard_len, bool need_check_epl_len_flag)
{
	//length
	
	if (need_check_lpl_len_flag && (lpl_standard_len != PAGE9F_MEMORY.LPL_Len))//Check LPL length
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		return false;
	}
	if (need_check_epl_len_flag && (epl_standard_len != PAGE9F_MEMORY.EPL_Len))//Check EPL length
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		return false;
	}
	
	////Check CdbChkCode
	check_sum.type_code = Cdb_check_code_mode;
	check_sum.start_address = (uint8_t*)&PAGE9F_MEMORY.CMD_Code;
	check_sum.end_address =	(uint8_t*)(&PAGE9F_MEMORY.LPL_Data[0] + PAGE9F_MEMORY.LPL_Len);
	(void)cdb_check_code(&check_sum);
	//if the checksum is same that the host write to the module and the module calculate
	if(check_sum.value != PAGE9F_MEMORY.CdbChkCode)
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | CdbCheckCode_Error;
		return false;
	}
	return true;
}

/*******************************************************************************
*CDB Module Commands Summary
*0000h:QUERY - Status
*0001h:Enter Password
*0002h:change Password
*0003h: Enable/Disable Password
*0004h:abort current background operation -- no support
*0005h-001Fh: Reserved
**********************************************************************************/
//CMD_0000h
static void cmd_opt_status_return(void)
{
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x02, true, 0x00, true)))//0000h LPL Len = 0x02 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	#if !CDB_CMIS4_1	//CMIS 4.0
		//Length of this message including this byte
		PAGE9F_MEMORY.LPL_Data[0] = 0x03;
		//Unlock level and privileges
		PAGE9F_MEMORY.LPL_Data[1] = CDB_CMD_Status.Unlock_Level;
		//Firmware download allowed
		PAGE9F_MEMORY.LPL_Data[2] = (uint8_t)CDB_CMD_Status.Unlock_FW_Download;
		//return CDB block 1 status
		//Not returned
		memset(&PAGE9F_MEMORY.LPL_Data[3], 0x00, 117);
	#else			//CMIS 4.1
		//Length of this message including this byte
		PAGE9F_MEMORY.LPL_Data[0] = 0x02;
		//Unlock level and privileges
		PAGE9F_MEMORY.LPL_Data[1] = CDB_CMD_Status.Unlock_Level;
		//Firmware download allowed
		//PAGE9F_MEMORY.LPL_Data[2] = (uint8_t)CDB_CMD_Status.Unlock_FW_Download;
		//return CDB block 1 status
		//Not returned
		memset(&PAGE9F_MEMORY.LPL_Data[2], 0x00, 118);
	#endif 

	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = PAGE9F_MEMORY.LPL_Data[0];
	//return CDB BLOCK 1 Status
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
}

//CMD_0001h
static void cmd_opt_enter_password(void)
{
	bool password_accepted_tmp = false;

	if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, true)))//0001h LPL len = 0x04 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	HostPASSWORD[0] = PAGE9F_MEMORY.LPL_Data[0];
	HostPASSWORD[1] = PAGE9F_MEMORY.LPL_Data[1];
	HostPASSWORD[2] = PAGE9F_MEMORY.LPL_Data[2];
	HostPASSWORD[3] = PAGE9F_MEMORY.LPL_Data[3];
	
	if((PAGE9F_MEMORY.LPL_Data[0] == PASSWORD_PAGE.hostPassword[0]) && \
	   (PAGE9F_MEMORY.LPL_Data[1] == PASSWORD_PAGE.hostPassword[1]) && \
	   (PAGE9F_MEMORY.LPL_Data[2] == PASSWORD_PAGE.hostPassword[2]) && \
	   (PAGE9F_MEMORY.LPL_Data[3] == PASSWORD_PAGE.hostPassword[3])     )
	   {
			//Password Accepted
			password_accepted_tmp = true;
			CDB_CMD_Status.Unlock_Level = PASSWORD_ACCEPTED;
			//Firmware download feature is unlock
			CDB_CMD_Status.Unlock_FW_Download = true;
			
			HostPwd = 1; //this is for page3 write protect, if 1 = write access
		}
	else
		{
			password_accepted_tmp = false;
			CDB_CMD_Status.Unlock_Level = PASSWORD_DENIED;
			HostPwd = 0;
					
			//v00.13 add
			#if !CMIS4_1
 				CDB_CMD_Status.Unlock_FW_Download = false;
			#else
				CDB_CMD_Status.Unlock_FW_Download = true;
			#endif
		}

	//return CDB block status
	if (password_accepted_tmp)
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
	else
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
		
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

}

#if password_change_En
//CMD_0002h
static void cmd_opt_change_password(void)
{	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, true)))//0002h LPL len = 0x04 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	//if you want to change password, you must write password first
// 	if (CDB_CMD_Status.Unlock_FW_Download)
	if(CDB_CMD_Status.Unlock_Level == PASSWORD_ACCEPTED)
	{		
		//copy from changeFlag in ExcuteCmd.c
		for(uint8_t ucCount=0;ucCount<4;ucCount++)
			PASSWORD_PAGE.hostPassword[ucCount] = PAGE9F_MEMORY.LPL_Data[ucCount];
		
		//re-calculate the password table's checksum
		PASSWORD_PAGE.checkSum = CheckSumArithmatic_8t(&PASSWORD_PAGE.PWD_EN, &PASSWORD_PAGE.hostAccessArea);
		
		memcpy(FLASH_BUFFER[2], PAGE_SELECT_DEFAULTS, 128);
		
		//save back this new setting
		DSP_ini_not_yet = true;
		UpdateFlashWithBackup(PASSWORD_AREA);
		DSP_ini_not_yet = false;
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	}
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	
}
#endif

#if !CDB_CMIS4_1//only CMIS 4.0 support
//CMD_0003h
static void cmd_opt_password_unlock_status(void)
{	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x01, true, 0x00, true)))//0003h LPL len = 0x01 only CMIS 4.0
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	
	//password protection for writing Page 3 Disable
	//if(CDB_CMD_Status.Unlock_FW_Download == true) //CMIS 4.0 still have no this condition
	if(PAGE9F_MEMORY.LPL_Data[0])
	{
		HostPwd = 1;	//page 3 protect disable
	}
	else
	{
		//Password protection for writing Page 3 Enable
		HostPwd = 0;	//page 3 protect enable
	}
	//return status
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	
}
#endif

//CMD_0004h, not support, due to it is for Background Operation only.
#if 0	//CMD_0004h, not support
// static void cmd_opt_general_abort(void)
// {
// 	//abort the current background operation
// 	CDB_CMD_Status.Abort_CDB_CMD = true;
// 	//Not returned
// 	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
// 	
// 	//set response lpl length
// 	PAGE9F_MEMORY.RLPL_Len = 0;
// 	//This should not be returned by the module.
// 	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
// }
#endif	//CMD_0004h, not support

/*******************************************************************************
*CDB Feature and Capabilities Implemented
*0040h:Module Features
*0041h:FW Update Features
*0042h:Performance Monitoring
*0043h:BERT and Diagnostic features, not suport
*0044h:005Fh: Reserved
**********************************************************************************/
//CMD_0040h, MODULE_FEATURES
static void module_features(void)
{
	uint8_t returnno = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0040h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//number of elements
	returnno = sizeof(module_features_default_value)/sizeof(module_features_default_value[0]);
	//return status
	memcpy(&PAGE9F_MEMORY.LPL_Data[0],module_features_default_value, returnno);
	//return status
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
	//set response lpl length (136-153) 136 to (RLPLen-1)
	PAGE9F_MEMORY.RLPL_Len = returnno;
	//Not returned 154-255
	memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
}

//CMD_0041h, FW_UPDATE_FEATURES
static void firmware_update_features(void)
{
	uint8_t returnno = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0041h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
// 		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START; //Cisco request start from 0101h. 20230911.
		return;
	}
	
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)
	{
		//number of elements
		returnno = sizeof(fw_default_value)/sizeof(fw_default_value[0]);
		//return status
		memcpy(&PAGE9F_MEMORY.LPL_Data[0],fw_default_value, returnno);	//CMIS 4.0, 9.3.2, return 136~153
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
		//Not returned 154-255
		memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
		//set response lpl length (136-153) 136 to (RLPLen-1)
		PAGE9F_MEMORY.RLPL_Len = returnno;
//		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_ERASE; //Cisco request start from 0101h. 20230911.
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;
		//Not returned
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	}
}
//CMD_0042h, PERFORMANCE_MONITORING
static void performance_and_data_monitoring_features(void)
{
	uint8_t returnno = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0042h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//number of elements
	returnno = sizeof(pm_features_defalut_value)/sizeof(pm_features_defalut_value[0]);
	//return data
	memcpy(&PAGE9F_MEMORY.LPL_Data[0],pm_features_defalut_value, returnno);
	//return status
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
	//Not returned 154-255
	memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
	//set response lpl length (136-153) 136 to (RLPLen-1)
	PAGE9F_MEMORY.RLPL_Len = returnno;
}

//CMD_0043h, BERT_DIAGNOSTIC
static void bert_and_diagnostics_features(void)
{
	uint8_t returnno = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0043h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//number of elements
	returnno = sizeof(bert_features_defalut_value)/sizeof(bert_features_defalut_value[0]);
	//return data
	memcpy(&PAGE9F_MEMORY.LPL_Data[0],bert_features_defalut_value, returnno);
	//return status
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
	//Not returned 154-255
	memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
	//set response lpl length (136-153) 136 to (RLPLen-1)
	PAGE9F_MEMORY.RLPL_Len = returnno;
}

/*******************************************************************************
*CDB Firmware Download Commands
*0100h:Get firmware Info
*0101h:Start firmware download
*0102h:Abort firmware download
*0103h:write firmware Image using LPL
*0104h:write firmware Image using EPL
*0105h:read firmware Image using LPL
*0106h:read firmware Image using EPL
*0107h:Complete firmware download
*0108h:copy firmware image
*0109h:run firmware image
*010Ah:commit firmware image
*010Bh-011F:reserved
**********************************************************************************/
//CMD_0100h, Firmware Download
static void get_firmware_info(void)	//CMD_0100h
{
	uint8_t fw_info_tmp[FW_RUN_INFO_size] = {0};
	uint8_t fw_info_flag = 0;	
	//uint8_t tmp[2] = {0};
				
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0100h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}	
		
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)	//if unlock
	{
		//136-245
		/******************************************************************
		*FW status Flags										|CMIS 4.1 Description:
		*bit 0:image A is running								|b0 : BankA Operational Status
		*bit 1:image A is committed, module boots from Image A	|b1 : BankA Administrative Status
		*bit 2:image A is erased/empty							|b2 : BankA Validity Status
		*bit 3:Reserved											|b3 : Reserved
		*bit 4:image B is running								|b4 : BankB Operational Status
		*bit 5:image B is committed, module boots from Image B	|b5 : BankB Administrative Status
		*bit 6:image B is erased/empty							|b6 : BankB Validity Status
		*bit 7:Reserved											|b7 : Reserved
		******************************************************************/
		EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_info_tmp, FW_RUN_INFO_size);

		fw_info_flag = (fw_info_tmp[1] | (fw_info_tmp[2] << 2) | (fw_info_tmp[5] << 4) | fw_info_tmp[6] << 6);
		PAGE9F_MEMORY.LPL_Data[0] = fw_info_flag;
		//Information block, present image A/B, no Factory
		PAGE9F_MEMORY.LPL_Data[1] = 0x03;
		
		//image A  fw revision
		PAGE9F_MEMORY.LPL_Data[2] = fw_info_tmp[3];//major
		PAGE9F_MEMORY.LPL_Data[3] = fw_info_tmp[4];//minor
		memset(&PAGE9F_MEMORY.LPL_Data[4], 0x00, 34);//[4~37]//Image A build number + Extra String

		//image B  fw revision
		PAGE9F_MEMORY.LPL_Data[38] = fw_info_tmp[7];//major
		PAGE9F_MEMORY.LPL_Data[39] = fw_info_tmp[8];//minor
		memset(&PAGE9F_MEMORY.LPL_Data[40], 0x00, 34);//[40~73]//Image B build number + Extra String
		
		//factory or Boot fw revision
		//no more use
		PAGE9F_MEMORY.LPL_Data[74] = 0x00;//major	//factory or Boot
		PAGE9F_MEMORY.LPL_Data[75] = 0x00;//minor
		memset(&PAGE9F_MEMORY.LPL_Data[76], 0x00, 34);//[76=109]//Factory build number + Extra String
		
		//LPL[110-119] 10 Byte not return
		
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		//Not returned 246-255
		memset(&PAGE9F_MEMORY.LPL_Data[110], 0x00, 10);
		//set response lpl length (136-153) 136 to (RLPLen-1)
		PAGE9F_MEMORY.RLPL_Len = 110;
	}
	else//Unlock_FW_Download = 0, access denied
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
		//Not returned
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	}

}

//CMD_0101h, Start FW Download
//load header information from bin file
//compare the final 32 Bytes char
//erase Flash / EEPROM
static void start_firmware_download(void)
{
	uint8_t crc_info[18] = {0};
	uint8_t fw_status_flags[FW_RUN_INFO_size] = {0};
	//uint16_t erase_sector_tmp = 0;
	uint8_t file_info_index = 0, file_info_read_index = 0, file_info_DSP_index, length = 0;
	uint32_t address_tmp_offdet = 0;
	uint8_t check_sum_tmp = 0;
	bool bin_info_flag = true;
	bool bin_info_flag_read = true;
	bool bin_info_flag_DSP = true;
	bool image_status_error = false;
	CDB_CMD_Status.DSP_FW_update = false;
	uint8_t fw_info_tmp[FW_RUN_INFO_size] = {0};
	uint8_t read_area = area_A;

	//due to this CDB_CMD_Status.Image_Size contain vendor data length(64 Bytes) + LPL Command 136-143 (8 Bytes)
	
	//2020.10.13 add for recode is DSP update , not CMIS standard function
	CDB_CMD_Status.DSP_FW_update = false;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, false, 0x00, true)))//0101h EPL Len = 0x00 v00.32add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download /*&& (CDB_CMD_Status.CDB_CMD_STEP == CMD_STEP_ERASE)*/) //Cisco request start from 0101h. 20230911.
	{		
		//4  file size	:		it is the hex length
		//4  crc32		:		calculate the hex data of the hex size via CRC32
		//4  firmware version : Active / Major / Outer FW version , use u16, ex: v12.34 = 0x00 00 12 34
		//4  APP/table/dsp	  : in CDB, always use 00 00 00 01 = App1, 00 00 00 02 = App2
		//4  offset		:		use for offset the MCU Flash start address, now area A = 0x04000, area B 0x24000
		//12 xxxxxxx	:		ASCII Characters to save APP1/APP2/TABLE/DSP/.....
		//32 file_info	:		QSFPDD-400G-SR8  or QSFPDD-400G-SR8_READ
		
		//size of firmware image to download into the module.this should be the
		//file size including the LPL Len bytes set as vendor data in this message
		CDB_CMD_Status.Image_Size =		PAGE9F_MEMORY.LPL_Data[3] \
							| (uint32_t)PAGE9F_MEMORY.LPL_Data[2] << 8\
							| (uint32_t)PAGE9F_MEMORY.LPL_Data[1] << 16\
							| (uint32_t)PAGE9F_MEMORY.LPL_Data[0] << 24;
		CDB_CMD_Status.Vendor_Data_FW_Ver =    ((uint16_t) PAGE9F_MEMORY.LPL_Data[8+11]) \
											+ (((uint16_t) PAGE9F_MEMORY.LPL_Data[8+10]) << 8);	//Version MSB
											
		memset((uint8_t*)&LPL_WRITE_BUFFER, 0xFF, LPL_WRITE_SIZE);
		//calculate remain image size
		//CDB_CMD_Status.remain_image_size = CDB_CMD_Status.Image_Size;
		//image size must be exceed lpl len
		if (PAGE9F_MEMORY.LPL_Len < CDB_CMD_Status.Image_Size)
		{
			//vendor Data 144-255
			//compare bin file is for QSFP-400-SR8
			//const uint8_t *file_info = "QSFPDD-400G-SR8";	//move to the begine 
			//const uint8_t *file_info_read = "_READ";

			length = strlen(file_info);
			for (file_info_index = 0 ; file_info_index < length ; file_info_index++)
			{
				//compare file info
				if (PAGE9F_MEMORY.LPL_Data[8+32+file_info_index] != file_info[file_info_index])
				{	
					//if the key word doesn't match, return false
					bin_info_flag = false;
					bin_info_flag_read = false;
					bin_info_flag_DSP = false;
					break;
				}
			}
			
			

			EEPROM_READ( CDB1_Bin_CRC_Info_addr, (uint8_t*)&crc_info[0], sizeof(crc_info) >> 1	);
			EEPROM_READ( CDB2_Bin_CRC_Info_addr, (uint8_t*)&crc_info[9], sizeof(crc_info) >> 1	);

			//if App area define is not 1 or 2 => fail
			if(PAGE9F_MEMORY.LPL_Data[8+15] < 1  && PAGE9F_MEMORY.LPL_Data[8+15] > 2)
				bin_info_flag = false;

			//compare if it is read CMD from vendor value
			file_info_read_index = file_info_index;
			length = strlen((char *)file_info_read);
			if(bin_info_flag == true)
			{
				for ( ; (file_info_read_index-file_info_index) < length ; file_info_read_index++)
				{
					//compare file info
					if (PAGE9F_MEMORY.LPL_Data[8+32+file_info_read_index] != file_info_read[file_info_read_index-file_info_index])
					{
						//if the key word doesn't match, return false
						bin_info_flag_read = false;
						//bin_info_flag_DSP = false;
						break;
					}
				}
			}
			if((bin_info_flag == true) && (bin_info_flag_read == true))
				bin_info_flag_DSP = false;
			
			//2020.10.13 add for load DSP FW use
			//compare if it is read CMD from vendor value
			file_info_DSP_index = 0;
			length = strlen((char *)file_info_DSP);
			if((bin_info_flag == true) && (bin_info_flag_read == false))
			{
				for ( ; file_info_DSP_index < length ; file_info_DSP_index++)
				{
					//compare file info
					if (PAGE9F_MEMORY.LPL_Data[8+20+file_info_DSP_index] != file_info_DSP[file_info_DSP_index])
					{
						//if the key word doesn't match, return false
						bin_info_flag_DSP = false;
						break;
					}
				}
				//if not break left this for loop, then set flag_DSP = true
				//bin_info_flag_DSP = true;
				if(bin_info_flag_DSP == true)
				{
					bin_info_flag = false;
					bin_info_flag_read = false;
					CDB_CMD_Status.DSP_FW_update = true;
				}
			}
	

			
			EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_info_tmp, FW_RUN_INFO_size	);

			if(CDB_CMD_Status.DSP_FW_update)
			{
				bin_info_flag = false;
			}
			else if ( ( ( ( fw_info_tmp[1] & (IMAGEA_RUNNING | IMAGEA_COMMITTED) ) == 0x00) && \
					( ( fw_info_tmp[5] & (IMAGEB_RUNNING | IMAGEB_COMMITTED) ) == (IMAGEB_RUNNING | IMAGEB_COMMITTED))) ||\
				      (fw_info_tmp[1] == 0xFF)																					)
			{
				CDB_CMD_Status.update_area = area_A;
			}
			else if ( ( ( ( fw_info_tmp[1] & (IMAGEA_RUNNING | IMAGEA_COMMITTED) ) == (IMAGEA_RUNNING | IMAGEA_COMMITTED)) &&\
			          ( ( fw_info_tmp[5] & (IMAGEB_RUNNING | IMAGEB_COMMITTED) ) == 0x00) ) ||\
			          (fw_info_tmp[5] == 0xFF))
			{
				CDB_CMD_Status.update_area = area_B;
			}
			else
			{
				bin_info_flag = false;
				image_status_error = true;
			}

				
//			DSP_Status_check_reboot();
//			if(SPI_ExtFlash_Status_check() == 0)//If SPI communication fail, return fail.
//			{
//				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
//				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
//				//Not returned	//clean LPL
//				memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
//				//set response lpl length
//				PAGE9F_MEMORY.RLPL_Len = 0;
//				//This should not be returned by the module.
//				PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
//				return;
//			}
			
			uint32_t real_hex_length;
			if(bin_info_flag_DSP)
			{
				#if Ext_Flash
				//1.Erase specific area
				//2.Update 0xELS:0x26000, 400:0x6C000 CDB_FW_State info 7 Byte
				{
					//if is for DSP FW upload, first erase DSP_FW2 area for next step use
					
					real_hex_length = CDB_CMD_Status.Image_Size - VENDOR_DATA_SIZE;
					_flash_EEPROM_erase(DSP_FW2_START_ADDRESS,real_hex_length);
					
					// write to 0xELS:0x26000, 400:0x68000
					// for DSP no use record this information
				}
				//3.Update 0x66000 DSP INFO 19 Byte
				{
					//calculate the rest boot length
					CDB_CMD_Status.Image_Size = CDB_CMD_Status.Image_Size - VENDOR_DATA_SIZE;
					CDB_CMD_Status.remain_image_size = CDB_CMD_Status.Image_Size;
					//calculate the offset
					address_tmp_offdet = 0;

					
					crc_info[address_tmp_offdet+0] = (CDB_CMD_Status.Image_Size >> 24) & 0xFF;	//IMAGEA_LENGTH from bin file transfer by CMD_0101
					crc_info[address_tmp_offdet+1] = (CDB_CMD_Status.Image_Size >> 16) & 0xFF;
					crc_info[address_tmp_offdet+2] = (CDB_CMD_Status.Image_Size >> 8) & 0xFF;
					crc_info[address_tmp_offdet+3] = (CDB_CMD_Status.Image_Size) & 0xFF;
					crc_info[address_tmp_offdet+4] = PAGE9F_MEMORY.LPL_Data[12];				//IMAGEA_CRC from bin file transfer by CMD_0101
					crc_info[address_tmp_offdet+5] = PAGE9F_MEMORY.LPL_Data[13];
					crc_info[address_tmp_offdet+6] = PAGE9F_MEMORY.LPL_Data[14];
					crc_info[address_tmp_offdet+7] = PAGE9F_MEMORY.LPL_Data[15];
					for (uint8_t i = 0; i <8;i++)
						check_sum_tmp += crc_info[address_tmp_offdet+i];

					crc_info[address_tmp_offdet+8] = check_sum_tmp;

					EEPROM_PAGE_WRITE(CDB_DSP_Bin_CRC_Info_addr, (uint8_t*)&crc_info[address_tmp_offdet], sizeof(crc_info) >> 1);
				}
					
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_WRITE;
				#endif //#if Outer_Flash
			}
			else if(bin_info_flag_read)	//if this command is for read 
			{
				EEPROM_READ( CDB_Recently_Update_Area, (uint8_t*)&read_area, 1);
				
				#if CMIS5_0
					CDB_CMD_Status.update_area = read_area; // Read recently upgrade area
				#else
					CDB_CMD_Status.update_area = PAGE9F_MEMORY.LPL_Data[8+15]; // Read area decided by bin data
				#endif
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_READ;
			}
			//if the file info's compare is match for normal FW upgrade
			else if (bin_info_flag)
			{
				EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, FW_RUN_INFO_size	);

				
				//1.Erase specific area
				//2.Update 0xELS:0x26000, 400:0x6C000 CDB_FW_State info 7 Byte
				{
					//due to this CDB_CMD_Status.Image_Size contain vendor data length(64 Bytes) + LPL Command 136-143 (8 Bytes)
					//uint32_t real_hex_length;
					real_hex_length = CDB_CMD_Status.Image_Size - VENDOR_DATA_SIZE;
					//decide which area would be erase
					if(CDB_CMD_Status.update_area == area_A)
					{
						internal_flash_erase(CDB_A_START_ADDRESS, CDB_A_END_ADDRESS);
						
						//fw_status_flags[1] = (fw_status_flags[0] & (~IMAGEA_COMMITTED))/* | ERASED_IMAGEA_FLAG*/;//update flag
						fw_status_flags[2] = ERASED_IMAGEA_FLAG;
						fw_status_flags[3] = 0;	//IMAGE A Version MSB = 0
						fw_status_flags[4] = 0;	//IMAGE A Version LSB = 0
					}
					else if(CDB_CMD_Status.update_area == area_B)
					{
						internal_flash_erase(CDB_B_START_ADDRESS, CDB_B_END_ADDRESS);
						//fw_status_flags[5] = (fw_status_flags[0] & (~IMAGEB_COMMITTED)) /*| ERASED_IMAGEB_FLAG*/;
						fw_status_flags[6] = ERASED_IMAGEB_FLAG;
						fw_status_flags[7] = 0;	//IMAGE B Version MSB = 0
						fw_status_flags[8] = 0;	//IMAGE B Version LSB = 0
					}

					EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, FW_RUN_INFO_size);
				}
				
				//3.Update ELS:0x3E000 and 0x3C000, 400G:0x6E000 and 0x6C000 Bootloader INFO 19 Byte
				{
					//calculate the rest boot length 
					CDB_CMD_Status.Image_Size = CDB_CMD_Status.Image_Size - VENDOR_DATA_SIZE;
					CDB_CMD_Status.remain_image_size = CDB_CMD_Status.Image_Size;
					
					//calculate the offset
					if(CDB_CMD_Status.update_area == area_A)
						address_tmp_offdet = 0;
					else if(CDB_CMD_Status.update_area == area_B)
						address_tmp_offdet = 9;
					
					crc_info[address_tmp_offdet+0] = (CDB_CMD_Status.Image_Size >> 24) & 0xFF;	//IMAGEA_LENGTH from bin file transfer by CMD_0101
					crc_info[address_tmp_offdet+1] = (CDB_CMD_Status.Image_Size >> 16) & 0xFF;
					crc_info[address_tmp_offdet+2] = (CDB_CMD_Status.Image_Size >> 8) & 0xFF;
					crc_info[address_tmp_offdet+3] = (CDB_CMD_Status.Image_Size) & 0xFF;
					crc_info[address_tmp_offdet+4] = PAGE9F_MEMORY.LPL_Data[12];				//IMAGEA_CRC from bin file transfer by CMD_0101
					crc_info[address_tmp_offdet+5] = PAGE9F_MEMORY.LPL_Data[13];
					crc_info[address_tmp_offdet+6] = PAGE9F_MEMORY.LPL_Data[14];
					crc_info[address_tmp_offdet+7] = PAGE9F_MEMORY.LPL_Data[15];
					for (uint8_t i = 0; i <8;i++)
						check_sum_tmp += crc_info[address_tmp_offdet+i];

					crc_info[address_tmp_offdet+8] = check_sum_tmp;

					if(CDB_CMD_Status.update_area == area_A)
						EEPROM_PAGE_WRITE(CDB1_Bin_CRC_Info_addr, (uint8_t*)&crc_info[address_tmp_offdet], sizeof(crc_info) >> 1);
					else if(CDB_CMD_Status.update_area == area_B)
						EEPROM_PAGE_WRITE(CDB2_Bin_CRC_Info_addr, (uint8_t*)&crc_info[address_tmp_offdet], sizeof(crc_info) >> 1);

				}
			
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_WRITE;
			}
			else
			{
				//write and read command both not match
				//return status
				if(image_status_error)
				{
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL; //0x40
				}			
				else
				{
					//If header check fail return parameter error, discuss with FW test team & 寧波 20210408. Eric add
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
				}
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
			}
		}
		else
		{
			//length not match
			//clear image size
			CDB_CMD_Status.Image_Size = 0;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		}
		
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)//Unlock_FW_Download = 0, access denied
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	
	//Do not change Module State during FW update. 20210111 Eric.
	if(LOWER_MEMORY.CDB_BLOCK1_STATUS == (STS_IDLE | STS_OK | CMD_SUCCESS))
		DEBUG_MEMORY.Keep_ModuleState = 1;
	else
		DEBUG_MEMORY.Keep_ModuleState = 0;
		
	//Not returned	//clean LPL
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

}

//CMD_0102h
static void abort_firmware_download(void)
{
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0102h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)
	{
		//clear image size
		CDB_CMD_Status.Image_Size = 0;
		CDB_CMD_Status.remain_image_size = 0;
		
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;	//force step back to first step
		CDB_CMD_Status.DSP_FW_update = false;
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	}
	
	//Recover Module State detect if abort FW update.
	DEBUG_MEMORY.Keep_ModuleState = 0;
		
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
}

//CMD_0103h
static void write_firmware_image_using_lpl(void)
{
	uint16_t remain_data_size = 0;
	uint32_t start_addr = 0,end_addr = 0;
	uint32_t buffer_addr;
	uint8_t CMD_0103_ERROR = 0;	
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, false, 0x00, true)))//0103h EPL Len = 0x00 v00.32add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP == CMD_STEP_WRITE))
	{
		//get start address
		CDB_CMD_Status.addr_block_address =	(PAGE9F_MEMORY.LPL_Data[3] \
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[2] << 8\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[1] << 16\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[0] << 24) - FILE_START_ADD;

		//load the start address with different area 
		if(CDB_CMD_Status.DSP_FW_update == true)
		{
			start_addr = DSP_FW2_START_ADDRESS;
			end_addr   = DSP_FW2_END_ADDRESS;
		}	
		else if(CDB_CMD_Status.update_area == area_A)
		{
			start_addr = CDB_A_START_ADDRESS;
			end_addr   = CDB_A_END_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_B)
		{
			start_addr = CDB_B_START_ADDRESS;
			end_addr   = CDB_B_END_ADDRESS;
		}
		else
			CMD_0103_ERROR = 1;

		//image size must be exceed or equal lpl length		
		if (  (PAGE9F_MEMORY.LPL_Len - 4 <= LPL_SIZE)  && \
		      (PAGE9F_MEMORY.LPL_Len - 4 <= CDB_CMD_Status.remain_image_size ) && \
			  (start_addr + CDB_CMD_Status.addr_block_address + PAGE9F_MEMORY.LPL_Len -4 -1 <= end_addr ) &&\
			  !CMD_0103_ERROR)
		{
			//flash page remaining size
 			remain_data_size = LPL_WRITE_SIZE - CDB_CMD_Status.addr_block_address % LPL_WRITE_SIZE;
			buffer_addr = CDB_CMD_Status.addr_block_address % LPL_WRITE_SIZE;
			//Write to flash
 			if ((PAGE9F_MEMORY.LPL_Len - 4) <= remain_data_size)
 			{				 
				 memcpy(&LPL_WRITE_BUFFER[buffer_addr], &PAGE9F_MEMORY.LPL_Data[4], PAGE9F_MEMORY.LPL_Len - 4);
				 LPL_BUFFER_COUNT += (PAGE9F_MEMORY.LPL_Len - 4);
				 
				 if((LPL_BUFFER_COUNT >= LPL_WRITE_SIZE) || (CDB_CMD_Status.remain_image_size <= PAGE9F_MEMORY.LPL_Len - 4))
 			{
				//write data length less than 64 byte
				#if Ext_Flash

						 flash_program(	start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE),				//destination_address
																		LPL_WRITE_BUFFER,				//data_buffer array											//data_buffer start index in flash of the row
																		LPL_WRITE_SIZE					);	//length
				#else
						DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
						nvm_write_buffer_for_CDB(start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE),
												 &LPL_WRITE_BUFFER, LPL_WRITE_SIZE);
// 					 	nvm_update_buffer(	(start_addr + CDB_CMD_Status.addr_block_address),				//destination_address
// 					 						 &PAGE9F_MEMORY.LPL_Data[4],										//data_buffer array
// 					 						 LPL_WRITE_SIZE-remain_data_size,							//data_buffer start index in flash of the row
// 					 						 PAGE9F_MEMORY.LPL_Len - 4									);	//length
						DSP_ini_not_yet = 0;
				#endif	//#if Outer_Flash
						LPL_BUFFER_COUNT = 0;
						memset((uint8_t*)&LPL_WRITE_BUFFER, 0xFF, LPL_WRITE_SIZE);
				 }

			}
 			else
 			{
				 memcpy(&LPL_WRITE_BUFFER[buffer_addr], &PAGE9F_MEMORY.LPL_Data[4], remain_data_size);				 

				//write to two page
				//write data length less than 64 byte
				#if Ext_Flash
				 flash_program(	start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE),	//destination_address
																LPL_WRITE_BUFFER,											//data_buffer array
																LPL_WRITE_SIZE												);	//length
				#else
				DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
				nvm_write_buffer_for_CDB(start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE),
										 &LPL_WRITE_BUFFER, LPL_WRITE_SIZE);
				DSP_ini_not_yet = 0;
// 				nvm_update_buffer(	(start_addr + CDB_CMD_Status.addr_block_address),					//destination_address
// 									&PAGE9F_MEMORY.LPL_Data[4],											//data_buffer array
// 									LPL_WRITE_SIZE-remain_data_size,								//data_buffer start index in flash of the row
// 									remain_data_size												);	//length
				#endif	//#if Outer_Flash
				memset((uint8_t*)&LPL_WRITE_BUFFER, 0xFF, LPL_WRITE_SIZE);
				
				memcpy(&LPL_WRITE_BUFFER[0], &PAGE9F_MEMORY.LPL_Data[4] + remain_data_size, PAGE9F_MEMORY.LPL_Len - 4 - remain_data_size);
				LPL_BUFFER_COUNT = PAGE9F_MEMORY.LPL_Len - 4 - remain_data_size;
			}
					
			//the addr and firmware image make up the lpl len
			CDB_CMD_Status.remain_image_size -= (PAGE9F_MEMORY.LPL_Len - 4);
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			if(CDB_CMD_Status.remain_image_size <= 0)
			{
				if(LPL_BUFFER_COUNT)
				{
					#if Ext_Flash
					flash_program(	start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE + 1),	//destination_address
																		LPL_WRITE_BUFFER,											//data_buffer array
																		LPL_BUFFER_COUNT												);	//length
				
					#else
						DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
						nvm_write_buffer_for_CDB(start_addr + LPL_WRITE_SIZE * (CDB_CMD_Status.addr_block_address / LPL_WRITE_SIZE + 1),
												 &LPL_WRITE_BUFFER, LPL_BUFFER_COUNT);
						DSP_ini_not_yet = 0;
					#endif
				}
				
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_COMPLETE;
			}
		}
		else
		{
			//length not match
			//clear image size
			CDB_CMD_Status.Image_Size = 0;
			CDB_CMD_Status.remain_image_size = 0;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x45
			CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		}
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)
	{
		//PW not match
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0X46
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	
	//Recover Module State detect if CMD fail.
	if(LOWER_MEMORY.CDB_BLOCK1_STATUS != (STS_IDLE | STS_OK | CMD_SUCCESS))
		DEBUG_MEMORY.Keep_ModuleState = 0;
	
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
}

//CMD_0104h
static void write_firmware_image_using_epl(void)
{
	uint16_t epl_len_tmp = 0;
	uint16_t address_tmp = 0;
	uint16_t data_size_tmp = 0;
	uint16_t remain_data_size = 0;
	uint32_t start_addr = 0,end_addr = 0;
	uint8_t CMD_0104_ERROR = 0;

	if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, false)))//0104h LPL Len = 0x04
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}

	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP == CMD_STEP_WRITE))
	{
		//get epl length
		epl_len_tmp = _16bit_swap(PAGE9F_MEMORY.EPL_Len);
		//get start address
		CDB_CMD_Status.addr_block_address =	(PAGE9F_MEMORY.LPL_Data[3] \
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[2] << 8\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[1] << 16\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[0] << 24) - FILE_START_ADD;
		//image size must be exceed or equal epl length
		if(CDB_CMD_Status.DSP_FW_update == true)
		{
			start_addr = DSP_FW2_START_ADDRESS;
			end_addr   = DSP_FW2_END_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_A)
		{
			start_addr = CDB_A_START_ADDRESS;
			end_addr   = CDB_A_END_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_B)
		{
			start_addr = CDB_B_START_ADDRESS;
			end_addr   = CDB_B_END_ADDRESS;
		}
		else
			CMD_0104_ERROR = 1;
		
		if( (epl_len_tmp <= PAGEA0_AF_SIZE) && \
		    (epl_len_tmp <= CDB_CMD_Status.remain_image_size ) && \
		    (start_addr + CDB_CMD_Status.addr_block_address + epl_len_tmp - 1 <= end_addr ) &&\
			!CMD_0104_ERROR)		
		{
			//flash page remain 2K bytes
			remain_data_size = PAGEA0_AF_SIZE - CDB_CMD_Status.addr_block_address % PAGEA0_AF_SIZE;
			//if the flash page don't complete full,complement flash page and remain 2K size
			if(remain_data_size != PAGEA0_AF_SIZE)
			{
				//write data length less then 2K byte
				#if Ext_Flash
				flash_program((start_addr + CDB_CMD_Status.addr_block_address),
							  (uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0]),
							  remain_data_size);
//				_flash_EEPROM_program(	(start_addr + CDB_CMD_Status.addr_block_address),	//destination_address
//																(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0]),			//data_buffer array
//																PAGEA0_AF_SIZE - remain_data_size,								//data_buffer start index in flash of the row
//																remain_data_size								);	//length
				#else
				DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
				nvm_write_buffer_for_CDB((start_addr + CDB_CMD_Status.addr_block_address),
										 (uint8_t*)&PAGEA0_AF_MEMORY[0].EPL_Data[0] ,
										 remain_data_size);
				DSP_ini_not_yet = 0;
// 				nvm_update_buffer(	(start_addr + CDB_CMD_Status.addr_block_address),	//destination_address
// 									(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0]),		//data_buffer array
// 									PAGEA0_AF_SIZE - remain_data_size,				//data_buffer start index in flash of the row
// 									remain_data_size								);	//length
 				#endif	//#if Outer_Flash
			 }
 			else
 			{
 				remain_data_size = 0;
 			}
			 
			//Write to flash
			//write data length >= 64 byte
			for(address_tmp = remain_data_size; address_tmp < epl_len_tmp; address_tmp += data_size_tmp)
			{
				//maybe the last pack doesn't have 2K bytes
				if (epl_len_tmp - address_tmp < PAGEA0_AF_SIZE)
				{
					//write data length less then 64 byte for align the flash
					data_size_tmp =  epl_len_tmp- address_tmp;
					#if Ext_Flash
					flash_program((start_addr + CDB_CMD_Status.addr_block_address + address_tmp),
							      (uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),
							      data_size_tmp);
//					_flash_EEPROM_program(	(start_addr + CDB_CMD_Status.addr_block_address + address_tmp),	//destination_address
//																	(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),			//data_buffer array
//																	0,																	//data_buffer start index in flash of the row
//																	data_size_tmp													);	//length
					#else
					DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
					nvm_write_buffer_for_CDB((start_addr + CDB_CMD_Status.addr_block_address + address_tmp),
											 &PAGEA0_AF_MEMORY[0].EPL_Data[0]  + address_tmp, 
											 data_size_tmp);
					DSP_ini_not_yet = 0;
// 					nvm_update_buffer(	(start_addr + CDB_CMD_Status.addr_block_address + address_tmp),		//destination_address
// 										(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),			//data_buffer array
// 										0,																	//data_buffer start index in flash of the row
// 										data_size_tmp													);	//length
					#endif	//#if Outer_Flash
				}
				else
				{
					data_size_tmp = PAGEA0_AF_SIZE;
					#if Ext_Flash
					flash_program((start_addr + CDB_CMD_Status.addr_block_address+address_tmp),
							      (uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),
							      data_size_tmp);
//					_flash_EEPROM_program(	(start_addr + CDB_CMD_Status.addr_block_address+address_tmp),		//destination_address
//																	(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),			//data_buffer array
//																	0,
//																	data_size_tmp													);	//length
					#else
					DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
					nvm_write_buffer_for_CDB((start_addr + CDB_CMD_Status.addr_block_address + address_tmp),
											 &PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp,
											 data_size_tmp);
					DSP_ini_not_yet = 0;
// 					nvm_write_buffer(	(start_addr + CDB_CMD_Status.addr_block_address+address_tmp),		//destination_address
// 										(uint8_t*)(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + address_tmp),			//data_buffer array
// 										data_size_tmp													);	//length
					#endif
				}
			}
			//Image_size decrease
			CDB_CMD_Status.remain_image_size -= epl_len_tmp;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
			if(CDB_CMD_Status.remain_image_size <= 0)
				CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_COMPLETE;
		}
		else
		{
			//length not match
			//clear image size
			CDB_CMD_Status.Image_Size = 0;
			CDB_CMD_Status.remain_image_size = 0;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;
			CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		}
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)
	{
		//PW not match
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0X46
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	
	//Recover Module State detect if CMD fail.
	if(LOWER_MEMORY.CDB_BLOCK1_STATUS != (STS_IDLE | STS_OK | CMD_SUCCESS))
		DEBUG_MEMORY.Keep_ModuleState = 0;

	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

}

//CMD_0105h
static void read_firmware_image_using_lpl(void)
{
	uint16_t read_num_tmp = 0;
// 	uint16_t remain_data_size = 0;
	uint32_t start_addr = 0,end_addr = 0;

	if(!(check_cdb_checkcode_and_lpl_epl_len(0x06, true, 0x00, true)))//0105h LPL Len = 0x06
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}

	if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP >= CMD_STEP_READ))
	{
		//get start address
		CDB_CMD_Status.addr_block_address = (PAGE9F_MEMORY.LPL_Data[3] \
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[2] << 8\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[1] << 16\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[0] << 24) - FILE_START_ADD;
		//get number of bytes to read back to the lpl
		read_num_tmp = ((uint16_t)PAGE9F_MEMORY.LPL_Data[4] << 8) + PAGE9F_MEMORY.LPL_Data[5];

		
		//get start Flash address
		if(CDB_CMD_Status.update_area == area_A)
		{
			start_addr = CDB_A_START_ADDRESS;	
			end_addr   = CDB_A_END_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_B)
		{
			start_addr = CDB_B_START_ADDRESS;
			end_addr   = CDB_B_END_ADDRESS;
		}
				
		if ( (read_num_tmp <= LPL_SIZE ) && \
		     (CDB_CMD_Status.addr_block_address + read_num_tmp + start_addr - 1 <= end_addr ) )	
		{
			mcu_flash_read((start_addr + CDB_CMD_Status.addr_block_address), &PAGE9F_MEMORY.LPL_Data[4], read_num_tmp);
//			//read from Flash
//			#if Ext_Flash
//			_flash_EEPROM_read(&PAGE9F_MEMORY.LPL_Data[4], (start_addr + CDB_CMD_Status.addr_block_address), read_num_tmp);
//			#else
//			memcpy(&PAGE9F_MEMORY.LPL_Data[4], (uint8_t*)(start_addr + CDB_CMD_Status.addr_block_address), read_num_tmp);
//			#endif //#if Outer_Flash
				
			//set response lpl length4
			memset(&PAGE9F_MEMORY.LPL_Data[4]+read_num_tmp, 0x00, LPL_SIZE-read_num_tmp);
			PAGE9F_MEMORY.RLPL_Len = CALL_BACK_ADD_SIZE  + read_num_tmp;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		}
		else
		{
			//length not match
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		}
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)
	{
		//PW not match
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0X46
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	
	//Recover Module State detect if CMD fail.
	if(LOWER_MEMORY.CDB_BLOCK1_STATUS != (STS_IDLE | STS_OK | CMD_SUCCESS))
		DEBUG_MEMORY.Keep_ModuleState = 0;

}

//CMD_0106h
static void read_firmware_image_using_epl(void)
{
	//HOST need bytes
	uint16_t read_num_tmp = 0;
// 	uint16_t address_tmp = 0;
// 	uint16_t data_size_tmp = 0;
// 	uint16_t remain_data_size = 0;
	uint32_t start_addr = 0,end_addr = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x06, true, 0x00, false)))//0106h LPL Len = 0x06
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		PAGE9F_MEMORY.LPL_Len = 0;
		PAGE9F_MEMORY.EPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP >= CMD_STEP_READ))
	{
		//get start address
		CDB_CMD_Status.addr_block_address = (PAGE9F_MEMORY.LPL_Data[3] \
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[2] << 8\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[1] << 16\
								|  (uint32_t)PAGE9F_MEMORY.LPL_Data[0] << 24) - FILE_START_ADD;
		
		//flash page remain 256size
		
		//get number of bytes to read back to the lpl
		read_num_tmp = ((uint16_t)PAGE9F_MEMORY.LPL_Data[4] << 8) + PAGE9F_MEMORY.LPL_Data[5];

		//get start Flash address
		if(CDB_CMD_Status.update_area == area_A)
		{
			start_addr = CDB_A_START_ADDRESS;
			end_addr   = CDB_A_END_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_B)
		{
			start_addr = CDB_B_START_ADDRESS;
			end_addr   = CDB_B_END_ADDRESS;
		}
		if ( (read_num_tmp <= PAGEA0_AF_SIZE) && \
		     (CDB_CMD_Status.addr_block_address + start_addr + read_num_tmp - 1 <= end_addr ) )		
		{
			//read from Flash
			mcu_flash_read((start_addr + CDB_CMD_Status.addr_block_address), &PAGEA0_AF_MEMORY[0].EPL_Data[0], read_num_tmp);
//			#if Ext_Flash
//			_flash_EEPROM_read(&PAGEA0_AF_MEMORY[0].EPL_Data[0], (start_addr + CDB_CMD_Status.addr_block_address), read_num_tmp);
//			#else
//			memcpy(&PAGEA0_AF_MEMORY[0].EPL_Data[0], (uint8_t*)(start_addr + CDB_CMD_Status.addr_block_address), read_num_tmp);
//			#endif //#if Outer_Flash

			PAGE9F_MEMORY.LPL_Len = 0;
			//set response epl length4
			PAGE9F_MEMORY.RLPL_Len = read_num_tmp/MSA_ONE_PAGE_SIZE + ((read_num_tmp % MSA_ONE_PAGE_SIZE) == 0?0:1) - 1 +0xF0;		
			//memset(&PAGEA0_AF_MEMORY[0].EPL_Data[0]+(PAGE9F_MEMORY.EPL_Len-0xF0)*128-read_num_tmp%128,0x00, (0xFF-PAGE9F_MEMORY.EPL_Len)*128+read_num_tmp%128);
			memset(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + read_num_tmp, 0x00, PAGEA0_AF_SIZE - read_num_tmp);
			//Not returned
			memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		}
		else
		{
			//length not match
			//if the parameters range is exceed
			PAGE9F_MEMORY.LPL_Len = 0;
			PAGE9F_MEMORY.EPL_Len = 0;
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		}
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)
	{
		//PW not match
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0X46
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	}
	
	//Recover Module State detect if CMD fail.
	if(LOWER_MEMORY.CDB_BLOCK1_STATUS != (STS_IDLE | STS_OK | CMD_SUCCESS))
		DEBUG_MEMORY.Keep_ModuleState = 0;
}

//CMD_0107h
static void complete_firmware_download(void)
{
	uint8_t crc_info[8] = {0};
	uint8_t fw_status_flags[FW_RUN_INFO_size] = {0};
	//uint8_t check_sum_tmp = 0;
	volatile uint32_t crc32_data_length = 0;
	volatile uint32_t crc32_data = 0;
	uint32_t start_addr = 0;
	uint8_t DSP_upgrade_incomplete = 0;
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//0107h LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP == CMD_STEP_COMPLETE))
	{
		//read info from flash
		if(CDB_CMD_Status.DSP_FW_update == true)
		{
			EEPROM_READ(CDB_DSP_Bin_CRC_Info_addr, (uint8_t*)crc_info, sizeof(crc_info));
			start_addr = DSP_FW2_START_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_A)
		{
			EEPROM_READ( CDB1_Bin_CRC_Info_addr, (uint8_t*)crc_info, sizeof(crc_info)	);
			start_addr = CDB_A_START_ADDRESS;
		}
		else if(CDB_CMD_Status.update_area == area_B)
		{
			EEPROM_READ( CDB2_Bin_CRC_Info_addr, (uint8_t*)crc_info, sizeof(crc_info)	);
			start_addr = CDB_B_START_ADDRESS;
		}

		//get data size and MSB is the first
		crc32_data_length = (uint32_t)crc_info[0]<<24 | (uint32_t)crc_info[1]<<16 | (uint32_t)crc_info[2] << 8 | crc_info[3];
		//get CRC32  and MSB is the first
		crc32_data = (uint32_t)crc_info[4]<<24 | (uint32_t)crc_info[5]<<16 | (uint32_t)crc_info[6] << 8 | crc_info[7];
		//check crc32 from the extern flash,if the crc32 is same, the download is successfully
		CDB_CMD_Status.crc_result = 0xFFFFFFFF;//CRC32 Initial value
		#if Ext_Flash
		crc32_compute((uint8_t *)start_addr, crc32_data_length, &CDB_CMD_Status.crc_result);
//		_flash_EEPROM_CRC_cal(start_addr , crc32_data_length >> 2 , &CDB_CMD_Status.crc_result);		//crc length must aligned with 4 bytes
		#else
		crc_sync_crc32(&CRC_0, start_addr , crc32_data_length >> 2 , &CDB_CMD_Status.crc_result);		//crc length must aligned with 4 bytes
		#endif
		
		if( ~(CDB_CMD_Status.crc_result) == crc32_data)// CRC Compare pass
		{	
			
			if(CDB_CMD_Status.DSP_FW_update == true)
			{
				DSP_upgrade_incomplete = 1;
				EEPROM_PAGE_WRITE(CDB_DSP_Info_addr, (uint8_t*)&DSP_upgrade_incomplete, 1);
				#if Ext_Flash
				//接著開始清DSP_FW1 部分
				_flash_EEPROM_erase(DSP_FW1_START_ADDRESS,crc32_data_length);
				
				//開始COPY
				//start copy flash	//參考CMD_0108
				uint16_t one_time_tmp = 0;
				uint32_t addr;
				uint8_t temp[FLASH_ONE_PAGE_SIZE] = {0};
				for(addr = 0; addr < crc32_data_length; addr += one_time_tmp )
				{
					//each time copy max 4k byte
					if (crc32_data_length - addr < FLASH_ONE_PAGE_SIZE)
						one_time_tmp = crc32_data_length - addr;
					else
						one_time_tmp = FLASH_ONE_PAGE_SIZE;
						
					//if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)
					{
						//read from Flash
						#if Ext_Flash
						_flash_EEPROM_read((uint8_t*)temp, DSP_FW2_START_ADDRESS + addr, one_time_tmp);
						_flash_EEPROM_program(DSP_FW1_START_ADDRESS + addr, (uint8_t*)temp, 0, one_time_tmp);
						//#else
						//memcpy((uint8_t*)temp, FW_IMAGEA_ADDRESS + addr, one_time_tmp);
						//nvm_write_buffer_for_CDB(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						// 					nvm_update_buffer(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, 0, one_time_tmp);
						#endif //#if Outer_Flash
					}

					delay_us(10);
				}
				
				//算CRC
				//=======================================================================================
				//start calculate the CRC of the destination Flash
				//if crc is correct, copy the crc_info to destination crc_info
				//uint32_t crc_result;
				CDB_CMD_Status.crc_result = 0xFFFFFFFF;//CRC32 Initial value
				//if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)
				{
					start_addr = DSP_FW1_START_ADDRESS;
					_flash_EEPROM_CRC_cal(start_addr , crc32_data_length >> 2 , &CDB_CMD_Status.crc_result);		//crc length must aligned with 4 bytes

				}
				DSP_upgrade_incomplete = 0;
				EEPROM_PAGE_WRITE(CDB_DSP_Info_addr, (uint8_t*)&DSP_upgrade_incomplete, 1);
				

				//比對crc & RETURN
				if( ~(CDB_CMD_Status.crc_result) == crc32_data)
				{
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
				}
				else
				{
					// CRC Compare fail
					//return status
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
				}
				#endif //#if Outer_Flash
			}
			else
			{
				EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, FW_RUN_INFO_size);

				//update information
				if(CDB_CMD_Status.update_area == area_A)
				{
					fw_status_flags[2] &= (~ERASED_IMAGEA_FLAG);	//clean IMAGE A Erase flag
					fw_status_flags[3] = (CDB_CMD_Status.Vendor_Data_FW_Ver >> 8) & 0xFF;
					fw_status_flags[4] = (CDB_CMD_Status.Vendor_Data_FW_Ver)      & 0xFF;
				}
				else if(CDB_CMD_Status.update_area == area_B)
				{
					fw_status_flags[6] &= (~ERASED_IMAGEB_FLAG);	//clean IMAGE B Erase flag
					fw_status_flags[7] = (CDB_CMD_Status.Vendor_Data_FW_Ver >> 8) & 0xFF;
					fw_status_flags[8] = (CDB_CMD_Status.Vendor_Data_FW_Ver)      & 0xFF;
				}
				EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, FW_RUN_INFO_size);

			#if CMIS5_0
				EEPROM_PAGE_WRITE(CDB_Recently_Update_Area, (uint8_t*)&CDB_CMD_Status.update_area, 1);
			#endif
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			}
		}
		else
		{
			// CRC Compare fail
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
		}
	}
	else if(CDB_CMD_Status.Unlock_FW_Download && (CDB_CMD_Status.CDB_CMD_STEP == CMD_STEP_READ))
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
	}
	else if(CDB_CMD_Status.Unlock_FW_Download == false)
	{
		//PW not match
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0X46
	}
	else//If not execute in right step, execute fail. Eric Lu 20210329
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x40
	}
	CDB_CMD_Status.CDB_CMD_STEP = CMD_STEP_START;
	
	//Recover Module State detect after FW update finish.
	DEBUG_MEMORY.Keep_ModuleState = 0;
}

//CMD_0108h
static void copy_firmware_image(void)
{
// 	uint8_t i = 0;
	uint8_t fw_status_flags[FW_RUN_INFO_size] = {0};
	uint8_t temp[FLASH_ONE_PAGE_SIZE] = {0};
	uint8_t crc_temp[9] = {0};
	uint16_t one_time_tmp = 0;
	uint32_t addr,crc_length_copy, crc_result_copy;
	uint32_t crc_result = 0xFFFFFFFF;
	uint8_t CMD_0108_ERROR = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x01, true, 0x00, true)))//0108h LPL Len = 0x01 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	if(((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_LOWPOWER_STATE) &&
	   ((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY_STATE))
	{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)
	{
// 		if(CDB_CMD_Status.run_wo_commit == false)
		{
			//read information
			//ReadFromFlash(FW_INFO_ADDRESS, crc_temp, 19);	
			EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, FW_RUN_INFO_size);
		
			if( (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB) & (fw_status_flags[5] == 0))//CDB B is not running & committed
			{
				EEPROM_READ( CDB1_Bin_CRC_Info_addr, (uint8_t*)crc_temp, sizeof(crc_temp));

			}
			else if( (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_BA) & (fw_status_flags[1] == 0))//CDB A is not running & committed
			{
				EEPROM_READ( CDB2_Bin_CRC_Info_addr, (uint8_t*)crc_temp, sizeof(crc_temp));
			}
			else
				CMD_0108_ERROR = 1;
// 				goto CMD_0108_ERROR;
			//v00.11 revise
			crc_result_copy = (	  (uint32_t)crc_temp[4] << 24) + ((uint32_t)crc_temp[5] << 16) \
								+((uint32_t)crc_temp[6] << 8)  +  (uint32_t)crc_temp[7];
			//get data size
			crc_length_copy = (   (uint32_t)crc_temp[0] << 24) + ((uint32_t)crc_temp[1] << 16) \
								+((uint32_t)crc_temp[2] << 8)  +  (uint32_t)crc_temp[3];
			
			if(!CMD_0108_ERROR)
			{
				
				if(crc_length_copy > APP_FLASH_SIZE || crc_length_copy == 0)	//max FW length is 64k (0x10000)
					crc_length_copy = APP_FLASH_SIZE;
			
				//=======================================================================================
				//start erase Flash
			
				//start erase data
				//and update the Fw version in ELS:0x26000, 400:0x6C000
				if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)	//erase area B
				{
					#if Ext_Flash
					internal_flash_erase(CDB_B_START_ADDRESS,CDB_B_END_ADDRESS);
					#else
					DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
					_flash_erase(&FLASH_0.dev, CDB_B_START_ADDRESS , APP_FLASH_SIZE / NVMCTRL_PAGE_SIZE);//erase area B
					DSP_ini_not_yet = 0;
					#endif //#if Outer_Flash
					fw_status_flags[6] |= ERASED_IMAGEB_FLAG;	//set up erase flag in ELS:0x26000, 400:0x6C000
					fw_status_flags[7] = 0x00;	//area B's version MSB
					fw_status_flags[8] = 0x00;	//area B's version LSB
				}
				else //erase area A
				{
					#if Ext_Flash
					internal_flash_erase(CDB_A_START_ADDRESS,CDB_A_END_ADDRESS);
					#else
					DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
					_flash_erase(&FLASH_0.dev, CDB_A_START_ADDRESS , APP_FLASH_SIZE / NVMCTRL_PAGE_SIZE);//erase area A
					DSP_ini_not_yet = 0;
					#endif	//#if Outer_Flash
					fw_status_flags[2] |= ERASED_IMAGEA_FLAG;	//set up erase flag in ELS:0x26000, 400:0x6C000
					fw_status_flags[3] = 0x00;	//area A's version MSB
					fw_status_flags[4] = 0x00;	//area A's version LSB
				}		
				EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, (uint8_t*)fw_status_flags, sizeof(fw_status_flags));
				//update in-active FW Version
				PAGE01_MEMORY.PAGE1_MEMORY[0] = 0x00;
				PAGE01_MEMORY.PAGE1_MEMORY[1] = 0x00;
			
				//=======================================================================================
				//start copy and write Flash
			
				//start copy flash
				for(addr = 0; addr < crc_length_copy; addr += one_time_tmp )
				{
					//each time copy max 4k byte
					if (crc_length_copy - addr < FLASH_ONE_PAGE_SIZE)
						one_time_tmp = crc_length_copy - addr;
					else
						one_time_tmp = FLASH_ONE_PAGE_SIZE;
					
					if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)
					{
						//read from Flash
						#if Ext_Flash
						mcu_flash_read(FW_IMAGEA_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						flash_program(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						#else
						DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
						memcpy((uint8_t*)temp, FW_IMAGEA_ADDRESS + addr, one_time_tmp);
						nvm_write_buffer_for_CDB(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						DSP_ini_not_yet = 0;
	// 					nvm_update_buffer(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, 0, one_time_tmp);
						#endif //#if Outer_Flash
					}
					else
					{
						#if Ext_Flash
						mcu_flash_read(FW_IMAGEB_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						flash_program(FW_IMAGEA_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);

						#else
						DSP_ini_not_yet = 1;//CMIS 4.1 can execute CDB without password
						memcpy((uint8_t*)temp, FW_IMAGEB_ADDRESS + addr, one_time_tmp);
						nvm_write_buffer_for_CDB(FW_IMAGEA_ADDRESS + addr, (uint8_t*)temp, one_time_tmp);
						DSP_ini_not_yet = 0;
	// 					nvm_update_buffer(FW_IMAGEA_ADDRESS + addr, (uint8_t*)temp, 0, one_time_tmp);
						#endif //#if Outer_Flash
					}
					delay_us(10);	
				}
			
				//=======================================================================================
				//start calculate the CRC of the destination Flash
				//if crc is correct, copy the crc_info to destination crc_info
			
				crc_result = 0xFFFFFFFF;//CRC32 Initial value
				if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)
				{
					#if Ext_Flash
					crc_result = HAL_CRC_Calculate(&hcrc,(uint32_t *)FW_IMAGEB_ADDRESS, crc_length_copy);
//					_flash_EEPROM_CRC_cal(FW_IMAGEB_ADDRESS, crc_length_copy>>2, &crc_result);
					#else
					crc_sync_crc32(&CRC_0, (uint32_t *)FW_IMAGEB_ADDRESS, crc_length_copy>>2, &crc_result);
					#endif //#if Outer_Flash
				}
				else
				{
					#if Ext_Flash
					crc_result = HAL_CRC_Calculate(&hcrc,(uint32_t *)FW_IMAGEA_ADDRESS, crc_length_copy);
					#else
					crc_sync_crc32(&CRC_0, (uint32_t *)FW_IMAGEA_ADDRESS, crc_length_copy>>2, &crc_result);
					#endif	//#if Outer_Flash
				}
			}
			
			//if the crc32 is the same
			if(((~crc_result) == crc_result_copy) && !CMD_0108_ERROR)
			{
				if (PAGE9F_MEMORY.LPL_Data[0] == COPY_DIR_AB)
				{
					//copy area_A's version to area'B
					fw_status_flags[6] &= (~ERASED_IMAGEB_FLAG);	//clean empty flag in ELS:0x26000, 400:0x6C000
					fw_status_flags[7] = fw_status_flags[3];
					fw_status_flags[8] = fw_status_flags[4];
					//update in-active FW Version
					PAGE01_MEMORY.PAGE1_MEMORY[0] = fw_status_flags[7];
					PAGE01_MEMORY.PAGE1_MEMORY[1] = fw_status_flags[8];
					CDB_CMD_Status.update_area  = area_B;
					EEPROM_PAGE_WRITE(CDB2_Bin_CRC_Info_addr, crc_temp, 9);
				}
				else
				{
					//copy area_B's version to area'A
					fw_status_flags[2] &= (~ERASED_IMAGEA_FLAG);	//clean empty flag in ELS:0x26000, 400:0x6C000
					fw_status_flags[3] = fw_status_flags[7];
					fw_status_flags[4] = fw_status_flags[8];
					//update in-active FW Version
					PAGE01_MEMORY.PAGE1_MEMORY[0] = fw_status_flags[3];
					PAGE01_MEMORY.PAGE1_MEMORY[1] = fw_status_flags[4];
					CDB_CMD_Status.update_area  = area_A;
					EEPROM_PAGE_WRITE(CDB1_Bin_CRC_Info_addr, crc_temp, 9);
				}
				//write
				EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, fw_status_flags, FW_RUN_INFO_size);

				//=======================================================================================
				//return LPL informations
				
				//Module return LPL
				//copy direction
				PAGE9F_MEMORY.LPL_Data[4] = PAGE9F_MEMORY.LPL_Data[0];	//return AB or BA
				//status of copy
				PAGE9F_MEMORY.LPL_Data[5] = NO_ERROR_COPY;
				//Number of bytes copied [0]~[3]
				memcpy(&PAGE9F_MEMORY.LPL_Data[0],&crc_temp[0], 4);


				//clear
				memset(&PAGE9F_MEMORY.LPL_Data[6],0x00,113);
				//if the parameters range is exceed
				PAGE9F_MEMORY.LPL_Len = 6;
				PAGE9F_MEMORY.EPL_Len = 0;
				//This should not be returned by the module.
				PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			}
			else
			{
				//copy fail
				CMD_0108_ERROR = 1;

			}
		}

		if(CMD_0108_ERROR)
		{	//Check parameter error.20230210. Eric 
			if((PAGE9F_MEMORY.LPL_Data[0] != COPY_DIR_AB) && (PAGE9F_MEMORY.LPL_Data[0] != COPY_DIR_BA))
			{
				//copy direction
				PAGE9F_MEMORY.LPL_Data[4] = PAGE9F_MEMORY.LPL_Data[0];
				//status of copy
				PAGE9F_MEMORY.LPL_Data[5] = COPY_FAILED;
				//clear
				memset(&PAGE9F_MEMORY.LPL_Data[6],0x00,113);
				//if the parameters range is exceed
				PAGE9F_MEMORY.LPL_Len = 6;
				PAGE9F_MEMORY.EPL_Len = 0;
				//This should not be returned by the module.
				PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			}
			else//Check execute error.20230210. Eric 
			{
				//copy direction
				PAGE9F_MEMORY.LPL_Data[4] = PAGE9F_MEMORY.LPL_Data[0];
				//status of copy
				PAGE9F_MEMORY.LPL_Data[5] = COPY_FAILED;
				//clear
				memset(&PAGE9F_MEMORY.LPL_Data[6],0x00,113);
				//if the parameters range is exceed
				PAGE9F_MEMORY.LPL_Len = 6;
				PAGE9F_MEMORY.EPL_Len = 0;
				//This should not be returned by the module.
				PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL ;	//0x40
			}
			
		}
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	}
}

//CMD_0109h
static void run_firmware_image(void)	// run/jump to another / no commit area
{	
	uint8_t crc_info_active;			//save ELS:0x3E000 and 0x3C000, 400G:0x6E000 and 0x6C000 active area
	uint8_t fw_status_info[FW_RUN_INFO_size] = {0};	//save ELS:0x26000, 400:0x6C000 information
	uint8_t cdb_run_info[FW_CDB_RUN_INFO_size] = {0};
	uint8_t access = true;
	uint8_t running_area = 0;
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, true)))//0109h LPL Len = 0x04 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)
	{
		{
			EEPROM_READ( CDB_Run_flag, (uint8_t*)&crc_info_active, 1);
			EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)fw_status_info, FW_RUN_INFO_size);
			
			switch(PAGE9F_MEMORY.LPL_Data[1])
			{
				case 0x00:	//in-active Area-A
				case 0x01:	//in-active Area-B
					if(fw_status_info[1] & IMAGEA_RUNNING)
						running_area = area_A;
					else if(fw_status_info[5] & IMAGEB_RUNNING)
						running_area = area_B;
					else
						running_area = 0;//CDB CMD first time

					if((running_area == area_B) && (fw_status_info[2] == ERASED_IMAGEA_FLAG))
						access = false;
					else if((running_area == area_A) && (fw_status_info[6] == ERASED_IMAGEB_FLAG))
						access = false;
					
					break;
					
				case 0x02:	//Active Area-A
				case 0x03:	//Active Area-B									
					if(fw_status_info[1] & IMAGEA_RUNNING)
						running_area = area_A;
					else if(fw_status_info[5] & IMAGEB_RUNNING)
						running_area = area_B;
					else
						running_area = 0;//CDB CMD first time


					break;
				default://Parameter error do not check here. 20230210. Eric 
					//access = false;
					break;			
			}									

		}


		if(CDB_CMD_Status.DSP_FW_update == true)
			access = true;

		//Running the inactive image is not hitless and may include a full reset
		//if( (PAGE9F_MEMORY.LPL_Data[1] == FULL_RESET_MODE) & ((CDB_CMD_Status.update_area == area_A) | (CDB_CMD_Status.update_area == area_B)) )
		if( access /*&& (PAGE9F_MEMORY.LPL_Data[1] == FULL_RESET_MODE )*/ )
		{		
			
			//prepare write to absolute SRAM address
			cdb_run_info[0] = 0x01;	//Set to 0x01 indicate this power on is from CMD_0109
			cdb_run_info[1] = 0x00;	//CDB Complete Flag
			cdb_run_info[2] = 0x00;								//CDB Status Area Block 1
			cdb_run_info[3] = 0x00;								//CDB Status Area Block 2
	
			CDB_CMD_Status.DelayToReset = (PAGE9F_MEMORY.LPL_Data[2] << 8) + PAGE9F_MEMORY.LPL_Data[3];
			
			if(CDB_CMD_Status.DSP_FW_update == true)
			{
				//this is for CDB_DSP_FW_Update
				CDB_Reset_Flag.DSP_Reset_Mode = 0x01;
				//2020.10.17 add for backup PW after reset use
				CDB_PW_backup();

				memcpy(&CDB_Reset_Flag.FW_CDB_RUN_INFO[0], (uint8_t*)cdb_run_info, sizeof(CDB_Reset_Flag.FW_CDB_RUN_INFO));	//save flag to SRAM
				_reset_mcu();
			}
			
			//normal operation
			switch(PAGE9F_MEMORY.LPL_Data[1])
			{
				//00/01 reset to Inactive Image
				case 0x00:
				case 0x01:
					if(running_area == area_A)
					{
						cdb_run_info[4] = area_B;
						crc_info_active = area_B;
					}
					else if(running_area == area_B)
					{
						cdb_run_info[4] = area_A;
						crc_info_active = area_A;
					}
					else
					{
						if(!fw_status_info[2])
						{
							cdb_run_info[4] = area_A;
							crc_info_active = area_A;
						}
						else 
						{
							cdb_run_info[4] = area_B;
							crc_info_active = area_B;
						}
					}
					fw_status_info[0] = CMD_RUN;	

					memcpy(&CDB_Reset_Flag.FW_CDB_RUN_INFO[0], (uint8_t*)cdb_run_info, sizeof(CDB_Reset_Flag.FW_CDB_RUN_INFO));	//save flag to SRAM

					//2020.10.17 add for backup PW after reset use
					CDB_PW_backup();
					
					#if Ext_Flash
					//2020.09.21 add to separate the Reset Mode function
					if(PAGE9F_MEMORY.LPL_Data[1] & BIT0)//if bit0 = 1, indicate host request use Hitlsee reset
					{
						CDB_Reset_Flag.Reset_Hitless_En = 0x01;	//重開機判斷用, 代表Hitless, 保留&備份 sram 資歷, 重開機後判斷到此bit 則還原sram資料回去

					}
					else
					{
						CDB_Reset_Flag.Reset_Hitless_En = 0x00;	//代表重開機是用 soft_reset, 不用保留sram 資料
					}
					#endif

					//update reset flag
					EEPROM_PAGE_WRITE(CDB_Run_flag, &crc_info_active, 1);
					EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, fw_status_info, 1);
					delay_ms(10);
					#if CDB_hitless_En
					
						if(PAGE9F_MEMORY.LPL_Data[1] & BIT0)//if bit0 = 1, indicate host request use Hitlsee reset
						{
							SW_Flag.CDB_Live_update_reset_Flag = 1;
						}
						else
						{
							SW_Flag.CDB_Live_update_reset_Flag = 2;
						}
					#else
						//update reset flag
						SW_Flag.CDB_Live_update_reset_Flag = 2;
					#endif		
					//return status
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
					LOWER_MEMORY.L_ModuleStateChange |= CDB_BLOCK1_COMPLETE;	
					break;
				//02/03 reset to Running Image
				case 0x02:
				case 0x03:
					if(running_area == 0)
					{
						LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;
						break;
					}
						
					cdb_run_info[4] = running_area;
					crc_info_active = running_area;
					fw_status_info[0] = CMD_RUN;

					memcpy(&CDB_Reset_Flag.FW_CDB_RUN_INFO[0], (uint8_t*)cdb_run_info, sizeof(CDB_Reset_Flag.FW_CDB_RUN_INFO));	//save flag to SRAM

					//2020.10.17 add for backup PW after reset use
					CDB_PW_backup();
					
					#if Ext_Flash
					//2020.09.21 add to separate the Reset Mode function
					if(PAGE9F_MEMORY.LPL_Data[1] & BIT0)//if bit0 = 1, indicate host request use Hitlsee reset
					{
						CDB_Reset_Flag.Reset_Hitless_En = 0x01;	//重開機判斷用, 代表Hitless, 保留&備份 sram 資歷, 重開機後判斷到此bit 則還原sram資料回去
					}
					else
					{
						CDB_Reset_Flag.Reset_Hitless_En = 0x00;	//代表重開機是用 soft_reset, 不用保留sram 資料
					}
					#endif

					//update reset flag
					EEPROM_PAGE_WRITE( CDB_Run_flag, &crc_info_active, 1);
					EEPROM_PAGE_WRITE( CDB_FW_Run_Info_addr, fw_status_info, 1);
					delay_ms(10);
					#if CDB_hitless_En
						if(PAGE9F_MEMORY.LPL_Data[1] & BIT0)//if bit0 = 1, indicate host request use Hitlsee reset
						{
							SW_Flag.CDB_Live_update_reset_Flag = 1;
						}
						else
						{
							SW_Flag.CDB_Live_update_reset_Flag = 2;
						}
					#else
						SW_Flag.CDB_Live_update_reset_Flag = 2;
					#endif
						
					//return status
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
					LOWER_MEMORY.L_ModuleStateChange |= CDB_BLOCK1_COMPLETE;
					break;
				default:
					LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
					break;
			}
			
			
			
		}
		else
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;	//0x42
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	}
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;	
}

//CMD_010Ah
static void commit_firmware_image(void)
{
	uint8_t crc_info_active;	//save ELS:0x3E000 and 0x3C000, 400G:0x6E000 and 0x6C000 active area
	uint8_t crc_info[8] = {0};
	uint8_t fw_status_info[FW_RUN_INFO_size];	//save ELS:0x26000, 400:0x6C000
	uint8_t active_fw_info[128];
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//010Ah LPL Len = 0x00 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	//Firmware download feature is unlocked
	if(CDB_CMD_Status.Unlock_FW_Download)
	{
		if(SW_Flag.CDB_DSP_Reset_Flag == 0x01)
		{
			CDB_Reset_Flag.DSP_Reset_Mode = 0x00;	//清除flag
			SW_Flag.CDB_DSP_Reset_Flag = 0x00;		//清除flag
			//do nothing, just response flag
			CDB_CMD_Status.run_wo_commit = false;
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		}
		else /*if(CDB_CMD_Status.run_wo_commit == true)	*///not jump from this command, it is normal operation
		{
			EEPROM_READ( CDB_Run_flag, (uint8_t*)&crc_info_active, 1);
			EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)&fw_status_info, FW_RUN_INFO_size);
			EEPROM_READ( CRC32_INFO, (uint8_t*)&active_fw_info, sizeof(active_fw_info));
			//now the record is running in area A
			//it show that the area B is ready to run, but not commit			
			if(fw_status_info[5] == IMAGEB_RUNNING)	
			{
				crc_info_active = area_B;					//set bootloader running in area B
				EEPROM_READ( CDB2_Bin_CRC_Info_addr, (uint8_t*)&crc_info, sizeof(crc_info));
				memcpy((uint8_t*)&active_fw_info[1], (uint8_t*)&crc_info, sizeof(crc_info));
				memcpy((uint8_t*)&active_fw_info[0x39], (uint8_t*)&fw_status_info[7], 2);//copy to active ver
				EEPROM_PAGE_WRITE(CDB_Run_flag, &crc_info_active, 1);
				EEPROM_PAGE_WRITE(CRC32_INFO, active_fw_info, sizeof(active_fw_info));

				fw_status_info[0] = CMD_Normal;
				fw_status_info[1] = 0x00;
				fw_status_info[5] = IMAGEB_RUNNING | IMAGEB_COMMITTED;
				EEPROM_PAGE_WRITE(CDB_FW_Run_Info_addr, fw_status_info, FW_RUN_INFO_size);
				CDB_CMD_Status.run_wo_commit = false;
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01

			}
			//now the record is running in area B
			//it show that the area A is ready to run, but not commit
			else if(fw_status_info[1] == IMAGEA_RUNNING)		
			{
				crc_info_active = area_A;					//set bootloader running in area A
				EEPROM_READ( CDB1_Bin_CRC_Info_addr, (uint8_t*)&crc_info, sizeof(crc_info));
				memcpy((uint8_t*)&active_fw_info[1], (uint8_t*)&crc_info, sizeof(crc_info));
				memcpy((uint8_t*)&active_fw_info[0x39], (uint8_t*)&fw_status_info[3], 2);//copy to active ver
				
				EEPROM_PAGE_WRITE( CDB_Run_flag, &crc_info_active, 1);
				EEPROM_PAGE_WRITE( CRC32_INFO, active_fw_info, sizeof(active_fw_info));
				fw_status_info[0] = CMD_Normal;
				fw_status_info[1] = IMAGEA_RUNNING | IMAGEA_COMMITTED;
				fw_status_info[5] = 0x00;
				EEPROM_PAGE_WRITE( CDB_FW_Run_Info_addr, fw_status_info, FW_RUN_INFO_size);
				CDB_CMD_Status.run_wo_commit = false;
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			}
			else
			{
				CDB_CMD_Status.run_wo_commit = false;
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			}
		}
		
	}
	else
	{
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	}
	//Not returned
	memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
	//set response lpl length
	PAGE9F_MEMORY.RLPL_Len = 0;
	//This should not be returned by the module.
	PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	
	//clean self-define RAM area for CDB_Live update 
	//memset( &LOWER_MEMORY_CDB.IDENTIFIER , 0x00, 0x8000);
}


//==================================================================================================================
//==================================================================================================================
//=====================         CDB  PM     Start         ==========================================================
//==================================================================================================================
//==================================================================================================================

//v00.08 add
//CMD_0200h PM_CONTROLS
static void pm_controls(void)
{
// 	#if !CDB_CMIS4_1
// 	if(CDB_CMD_Status.Unlock_FW_Download)	//CMIS 4.1 不用密碼
// 	{
// 	#endif
		if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, true)))//0200h LPL Len = 0x04 v00.28add
		{
			memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = 0;
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
			return;
		}
		
		CDB_M.Mode = PAGE9F_MEMORY.LPL_Data[0] & 0x01;	//Byte 136 Mode setting from host
		
		if(PAGE9F_MEMORY.LPL_Data[2] & 0x01)			//Byte 138 Clean all latch, 0 = no operation, 1=clear all min/avg/max latches
		{
			//start to clear all min/avg/max
			CDB_PM_all_item_init();
			CDB_PM_all_item_update();
			
			if(CDB_M.Mode)	//if CDB_M.Mode = 1, indicate CDB_PM is link to VDM, so VDM also need clean latch value
			{
				//force VDM value reset/clear
				//2020.11.14 for now on, only support line SNR, so no impact, do not need do anything
				for(uint8_t i=0; i< sizeof(SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag);i++)
					SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag[i] = 1;	//set up flag 
				
			}
		} 
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		//Not returned
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
	
// 	#if !CDB_CMIS4_1
// 	}
// 	else
// 	{
// 		//return status
// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
// 	}
// 	#endif

	

}


//CMD_0201h, PM_FEATURE_ADVERTISEMENT
static void pm_feature_advertisement(void)
{
 	uint8_t returnno;
// 	#if !CDB_CMIS4_1
// 	if(CDB_CMD_Status.Unlock_FW_Download)	//CMIS 4.1 不用密碼
// 	{
// 	#endif
#if CDB_CMIS4_1
		if(!(check_cdb_checkcode_and_lpl_epl_len(0x00, true, 0x00, true)))//CMIS4.1 0201h LPL Len = 0x00 v00.28add
#else		
		if(!(check_cdb_checkcode_and_lpl_epl_len(0x04, true, 0x00, true)))//CMIS4.0 0201h LPL Len = 0x04 v00.28add
#endif
		{
			memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = 0;
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
			return;
		}	
			
		//return data
		PAGE9F_MEMORY.LPL_Data[0] = 0x00;	//Host Side SNR/LTP no support
		PAGE9F_MEMORY.LPL_Data[1] = 0x01;	//Line Side SNR support(bit0), LTP no support
	
		returnno = 2;
		//return status
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
		//Not returned 138-255
		memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
		//set response lpl length 
		PAGE9F_MEMORY.RLPL_Len = returnno;
		
		
// 	#if !CDB_CMIS4_1
// 	}
// 	else
// 	{
// 		returnno = 0;
// 		//Not returned 138-255
// 		memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
// 		//set response lpl length
// 		PAGE9F_MEMORY.RLPL_Len = returnno;
// 		//return status
// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
// 	}
// 	#endif
}


//CMD_0210h PM_MODULE_PARAMS_LPL
//CMD_0211h PM_MODULE_PARAMS_EPL
static void pm_module_params_lpl_epl(void)
{
	uint8_t returnno = 0;			//count the return number bytes
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x05, true, 0x00, true)))//0210h LPL Len = 0x05 v00.28add
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	_CDB_PM_LPL_EPL_Return_way Sel_LPL_EPL;			//0 = LPL, 1 = EPL
	uint8_t _136_Statistics_Mode;
	uint8_t _137_Select_PM_Data;
	uint8_t Statistics_number;	//record the PM object's consists element 3 or 4
	uint8_t Statistics_counter;	//every time, need check the select statistics number
	uint16_t copy_index;		//copy Statistic bytes number counter
	uint8_t i;
	uint8_t checkbit;
	//uint8_t CDB_PM_Sel
	CDB_PM_Fun_Sel CDB_PM_Sel = 0;
	_CDB_PM_Value*	pAddress;	//the PM object address
	

// 	#if !CDB_CMIS4_1
// 	if(CDB_CMD_Status.Unlock_FW_Download)	//CMIS 4.1 不用密碼
// 	{
// 	#endif
			
		Sel_LPL_EPL = ((_16bit_swap(PAGE9F_MEMORY.CMD_Code)) & 0x01)? CDB_PM_EPL : CDB_PM_LPL;
		_136_Statistics_Mode = PAGE9F_MEMORY.LPL_Data[0];
		_137_Select_PM_Data  = PAGE9F_MEMORY.LPL_Data[1];
		Statistics_number = (_136_Statistics_Mode & 0x01)?4:3;	//Byte 136 Mode setting from host
		Statistics_counter = 0;
		copy_index = 0;
		if(_137_Select_PM_Data & 0x1F)
		{
			for(i=0;i<5;i++)	//scan 5 object : Temp, Vcc, Aux1, Aux2, Aux3
			{
				checkbit = 0x1 << i;
				if( _137_Select_PM_Data & checkbit )
				{
					switch(i)
					{
						case 0:
							CDB_PM_Sel = sel_DD_Temp;
							break;
						case 1:
							CDB_PM_Sel = sel_DD_Vcc;
							break;
						case 2:
							CDB_PM_Sel = sel_DD_Aux1;
							break;
						case 3:
							CDB_PM_Sel = sel_DD_Aux2;
							break;
						case 4:
							CDB_PM_Sel = sel_DD_Aux3;
							break;
						default:
							break;
					}
					
					//if bit7 = 1, then reset the statistics
					if( _136_Statistics_Mode & BIT7)	//bit7 = 1 indicate need reset select PM data
						CDB_PM_each_item_init(CDB_PM_Sel);
						
					pAddress = (uint8_t*)&(CDB_M_RT.DD_Temp.sMin) + ((CDB_PM_Sel-sel_DD_Temp)*sizeof(CDB_M.DD_Temp)) ;
					copy_index = Statistics_counter*Statistics_number*2;
					
					
					if(Sel_LPL_EPL == CDB_PM_LPL)
					{
						//need limit the LPL 120 Byte
						if(copy_index < 120)
						{
							memcpy((&PAGE9F_MEMORY.LPL_Data[0])+ copy_index, pAddress , 2*Statistics_number);
							returnno += Statistics_number*2;
						}
						else
						{
							//skip copy
							returnno = 120;	//max lpl size
						}
					}
					else //if(Sel_LPL_EPL == CDB_PM_EPL)
					{
						memcpy((&PAGEA0_AF_MEMORY[0].EPL_Data[0])+copy_index , pAddress , 2*Statistics_number);
						//note: here's returnno is the A0h-AFh 's numbers
					
						returnno = 	(copy_index + 2*Statistics_number)/MSA_ONE_PAGE_SIZE + \
									(((copy_index + 2*Statistics_number) % MSA_ONE_PAGE_SIZE) == 0?0:1) - 1 +0xF0;
	
					}

					Statistics_counter ++;
				

				}
			}
			if(Sel_LPL_EPL == CDB_PM_LPL)
			{
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
				//Not returned 138-255
				memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
				//set response lpl length
				PAGE9F_MEMORY.RLPL_Len = returnno;
			}
			else//if(Sel_LPL_EPL == CDB_PM_EPL)
			{
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
				//set response lpl length
				PAGE9F_MEMORY.LPL_Len = 0;
				memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
				//set response epl length4
				PAGE9F_MEMORY.RLPL_Len = returnno;
				memset(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + (copy_index + 2*Statistics_number), 0x00,\
						 PAGEA0_AF_SIZE - (copy_index + 2*Statistics_number));		//clean the rest epl area as 0x00
			}

		}
		else
		{
			//PAGE9F_MEMORY.LPL_Len = 0;
			//PAGE9F_MEMORY.EPL_Len = 0;
			returnno = 0;
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = returnno;
			//Selected PM not support or no use
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

		}
	
// 	#if !CDB_CMIS4_1
// 	}
// 	else
// 	{
// 		//return status
// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
// 	}
// 	#endif
}



//CMD_0212h PM_HOST_LPL
//CMD_0213h PM_HOST_EPL
//CMD_0214h PM_MEDIA_LPL
//CMD_0215h PM_MEDIA_EPL
//CMD_0216h PM_DATA_PATH_LPL
//CMD_0217h PM_DATA_PATH_EPL
static void pm_module_params_CH_lpl_epl(void)	//this function all contain 8 lane data
{
	uint8_t returnno = 0;			//count the return number bytes
	uint8_t returnno_over_120B = 0;	//v00.25a add for record if the select parameter size is over size the LPL leength
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x14, true, 0x00, true)))//0217h LPL Len = 0x14
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	_CDB_PM_LPL_EPL_Return_way Sel_LPL_EPL;			//0 = LPL, 1 = EPL
	uint8_t _136_Statistics_Mode;
	
	//137-139 = Reserved
// 	uint8_t _137_Select_PM_Data;
	uint16_t _144_145_Select_PM_Data;
	uint16_t _144_145_Select_PM_Data_check_item_vaild;
	uint32_t _140_143_Bitmask;
	uint8_t Statistics_number;	//record the PM object's consists element 3 or 4
	uint8_t Statistics_counter;	//every time, need check the select statistics number
	uint16_t copy_index;		//copy Statistic bytes number counter
	uint8_t i,j;
	uint16_t checkbit;
	//uint8_t CDB_PM_Sel
	CDB_PM_Fun_Sel CDB_PM_Sel = 0;
	_CDB_PM_Value*	pAddress;	//the PM object address
	

	// 	#if !CDB_CMIS4_1
	// 	if(CDB_CMD_Status.Unlock_FW_Download)	//CMIS 4.1 不用密碼
	// 	{
	// 	#endif
	
	Sel_LPL_EPL = ((_16bit_swap(PAGE9F_MEMORY.CMD_Code)) & 0x01)? CDB_PM_EPL : CDB_PM_LPL;
	_136_Statistics_Mode = PAGE9F_MEMORY.LPL_Data[0];

	Statistics_number = (_136_Statistics_Mode & 0x01)?4:3;	//Byte 136 Mode setting from host
	
	Statistics_counter = 0;
	copy_index = 0;
	
	//combine 140_143	140<<24 + 141<<16 + 142<<8 + 143
	_140_143_Bitmask = (PAGE9F_MEMORY.LPL_Data[4]<<24) + (PAGE9F_MEMORY.LPL_Data[5]<<16) + (PAGE9F_MEMORY.LPL_Data[6]<<8) + (PAGE9F_MEMORY.LPL_Data[7]);
	
	//combine 144_145   (145<<8 + 144) for later use
	_144_145_Select_PM_Data = (PAGE9F_MEMORY.LPL_Data[9]<<8) + (PAGE9F_MEMORY.LPL_Data[8]);
	
	switch(PAGE9F_MEMORY.CMD_Code)
	{
		case 0x1202:	//CMD 0212
		case 0x1302:	//CMD 0213
			_144_145_Select_PM_Data_check_item_vaild = _144_145_Select_PM_Data&0x0007;
			break;
		case 0x1402:	//CMD 0214
		case 0x1502:	//CMD 0215
			_144_145_Select_PM_Data_check_item_vaild = _144_145_Select_PM_Data&0x0F03;
			break;
		case 0x1602:	//CMD 0216
		case 0x1702:	//CMD 0217
			_144_145_Select_PM_Data_check_item_vaild = _144_145_Select_PM_Data&0x0003;			
			break;
		default:
			_144_145_Select_PM_Data_check_item_vaild = 0;//no any function
			break;
	}

	//  valid object sel                          && valid Channel sel
	//if((_144_145_Select_PM_Data_check_item_vaild) && (_140_143_Bitmask))
	if((_144_145_Select_PM_Data_check_item_vaild) && (_140_143_Bitmask > 0x00) && (_140_143_Bitmask <= 0xFF))	//v00.25a revise if channel select over lane8, return error.
	{
		for(i=0;i<16;i++)	//scan 16 object
		{
			checkbit = 0x1 << i;
			if( _144_145_Select_PM_Data_check_item_vaild & checkbit )
			{
				switch(PAGE9F_MEMORY.CMD_Code)
				{
					case 0x1202:	//CMD 0212
					case 0x1302:	//CMD 0213
						switch(checkbit)	//only 0x0007
						{
							case BIT0:
								CDB_PM_Sel = sel_PAM_Host_SNR;
								break;
							case BIT1:
								CDB_PM_Sel = sel_PAM_Host_LTP;
								break;
							case BIT2:
								CDB_PM_Sel = sel_PAM_Host_BER;
								break;
							//default:
							//	CDB_PM_Sel = sel_PAM_Host_SNR;
							//	break;			
						}
						break;
					case 0x1402:	//CMD 0214
					case 0x1502:	//CMD 0215
						switch(checkbit)	//only 0x0F03
						{
							case BIT0:
								CDB_PM_Sel = sel_PAM_Line_SNR;
								break;
							case BIT1:
								CDB_PM_Sel = sel_PAM_Line_LTP;
								break;
							case BIT8:
								CDB_PM_Sel = sel_DD_TxB;
								break;
							case BIT9:
								CDB_PM_Sel = sel_DD_TxP;
								break;
							case BIT10:
								CDB_PM_Sel = sel_DD_RxP;
								break;								
							case BIT11:
								CDB_PM_Sel = sel_PerLaneTemp;
								break;
							//default:
							//	CDB_PM_Sel = sel_PAM_Host_SNR;
							//	break;
						}
						break;
					case 0x1602:	//CMD 0216
					case 0x1702:	//CMD 0217
						switch(checkbit)	//only 0x0003
						{
							case BIT0:
								CDB_PM_Sel = sel_PAM_ErroredFramRate;
								break;
							case BIT1:
								CDB_PM_Sel = sel_PAM_Line_BER;
								break;
							//default:
							//	CDB_PM_Sel = sel_PAM_Host_SNR;
							//	break;
						}
						break;
				}
				
				//if bit7 = 1, then reset the statistics
				if( _136_Statistics_Mode & BIT7)	//bit7 = 1 indicate need reset select PM data
					CDB_PM_each_item_init(CDB_PM_Sel);
				
				
				//start copy data for each lane
				for(j=0;j<CHANNEL_NUM;j++)	//for now on , only 8 lane, if feature are more then 8 lane, change here
				{
					if(_140_143_Bitmask & (0x01 << j))
					{
						pAddress = (uint8_t*)&(CDB_M_RT.DD_Temp.sMin) + ((CDB_PM_Sel-sel_DD_Temp + j)*sizeof(CDB_M.DD_Temp)) ;
						copy_index = Statistics_counter*Statistics_number*2;
				
				
						if(Sel_LPL_EPL == CDB_PM_LPL)
						{
							//need limit the LPL 120 Byte
							if(copy_index < 120)
							{
								memcpy((&PAGE9F_MEMORY.LPL_Data[0])+ copy_index, pAddress , 2*Statistics_number);
								returnno += Statistics_number*2;
							}
							else
							{
								//skip copy
								returnno = 120;	//max lpl size
								//v00.25a add if over size the LPL length, the return error
								returnno_over_120B = 1;
							}
						}
						else //if(Sel_LPL_EPL == CDB_PM_EPL)
						{
							memcpy((&PAGEA0_AF_MEMORY[0].EPL_Data[0])+copy_index , pAddress , 2*Statistics_number);
							//note: here's returnno is the A0h-AFh 's numbers
					
							returnno = 	(copy_index + 2*Statistics_number)/MSA_ONE_PAGE_SIZE + \
							(((copy_index + 2*Statistics_number) % MSA_ONE_PAGE_SIZE) == 0?0:1) - 1 +0xF0;
					
						}

						Statistics_counter ++;
					}
				}
			}
		}
		if(Sel_LPL_EPL == CDB_PM_LPL)
		{
			//v00.25a revise , if returno is <= 120, then return data, else return error
			if(returnno_over_120B == 0)
			{
				//return status
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;
				//fill 0x00 at the rest lpl area in 138-255
				memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
				//set response lpl length
				PAGE9F_MEMORY.RLPL_Len = returnno;
			}
			else //return size over lpl length ,return error
			{
				//force return size as 0 for error code
				returnno = 0;
				memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
				//set response lpl length
				PAGE9F_MEMORY.RLPL_Len = returnno;
				//Selected PM not support or no use
				LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
				//This should not be returned by the module.
				PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
			}
		}
		else//if(Sel_LPL_EPL == CDB_PM_EPL)
		{
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;	//0x01
			//set response lpl length
			PAGE9F_MEMORY.LPL_Len = 0;
			memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
			//set response epl length4
			PAGE9F_MEMORY.RLPL_Len = returnno;
			memset(&PAGEA0_AF_MEMORY[0].EPL_Data[0] + (copy_index + 2*Statistics_number), 0x00,\
			PAGEA0_AF_SIZE - (copy_index + 2*Statistics_number));		//clean the rest epl area as 0x00
		}

	}
	else
	{
		//PAGE9F_MEMORY.LPL_Len = 0;
		//PAGE9F_MEMORY.EPL_Len = 0;
		returnno = 0;
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = returnno;
		//Selected PM not support or no use
		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

	}
	
	// 	#if !CDB_CMIS4_1
	// 	}
	// 	else
	// 	{
	// 		//return status
	// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	// 	}
	// 	#endif
}

//CMD_0290h DATA_TEMP_HISTOGRAM
static void data_temp_histogram(void)
{
	uint8_t returnno;			//count the return number bytes
	uint8_t _136_Selected_PM_data;
	uint8_t cmd_access = 0;
	_CDB_PM_TEMP_HISTOGRAM*	pAddress;	//the PM object address
	
	if(!(check_cdb_checkcode_and_lpl_epl_len(0x01, true, 0x00, true)))//0290h LPL Len = 0x01
	{
		memset(&PAGE9F_MEMORY.LPL_Data[0], 0x00, 120);
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		return;
	}
	
	pAddress = (uint8_t*)&(CDB_M.Temp_Histogram.Total_Counter);
	
	// 	#if !CDB_CMIS4_1
	// 	if(CDB_CMD_Status.Unlock_FW_Download)	//CMIS 4.1 不用密碼
	// 	{
	// 	#endif

		_136_Selected_PM_data = PAGE9F_MEMORY.LPL_Data[0];
		_136_Selected_PM_data &= 0x86;
		
		//Bit 1、2、7 互斥
		if(!(_136_Selected_PM_data ^ BIT1))
		{
			cmd_access = true;
		}
		else if(!(_136_Selected_PM_data ^ BIT7))
		{
			cmd_access = true;
		}
		else if(!(_136_Selected_PM_data ^ BIT2))
		{
			cmd_access = true;
		}
		else
			cmd_access = false;
		
		
		
// 		if(_136_Selected_PM_data & 0x86)
		if(cmd_access)
		{
			if(_136_Selected_PM_data & BIT1)	//write current histogram to NVR
			{
#if CDB_CMD_290_SAVE_DATA

 				EEPROM_PAGE_WRITE( CDB_TEMPERATURE_HISTOGRAM_DATA_addr, &CDB_M.Temp_Histogram, sizeof(CDB_M.Temp_Histogram));

#endif
				//no support this function
			}
			if(_136_Selected_PM_data & BIT7)	//clean histogram
			{
#if CDB_CMD_290_SAVE_DATA			
				memset( pAddress, 0x00, sizeof(CDB_M.Temp_Histogram) );	//clean
				nvm_update_buffer(CDB_TEMPERATURE_HISTOGRAM_DATA_addr, (uint8_t*)&CDB_M.Temp_Histogram, 0, sizeof(CDB_M.Temp_Histogram));
#endif				
				CDB_PM_Temp_Histogram_init();
			}
		
			PAGE9F_MEMORY.LPL_Data[1] = 0;	//137 Hours next write -> no support = 0
			PAGE9F_MEMORY.LPL_Data[2] = 0;	//138 reserved = 0
			PAGE9F_MEMORY.LPL_Data[3] = 0;	//139 reserved = 0
			returnno = 4;	//return LPL 136-139
		
			if(_136_Selected_PM_data & BIT2)	//10C bins
			{
				memcpy((&PAGE9F_MEMORY.LPL_Data[0])+ 4, pAddress , sizeof(CDB_M.Temp_Histogram));
				returnno = 52;	//return LPL 136-187
			}		
			//return status
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_OK | CMD_SUCCESS;		//0x41
			//Not returned 138-255
			memset(&PAGE9F_MEMORY.LPL_Data[returnno], 0x00, (120-returnno));
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = returnno;
		}
		else
		{
			//PAGE9F_MEMORY.LPL_Len = 0;
			//PAGE9F_MEMORY.EPL_Len = 0;
			returnno = 0;
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = returnno;
			//Selected PM not support or no use
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PARAMETER_RANGE_ERROR;	//0x42
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;

		}
	
	// 	#if !CDB_CMIS4_1
	// 	}
	// 	else
	// 	{
	// 		//return status
	// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | PASSWORD_ERROR;	//0x46
	// 	}
	// 	#endif
}


struct CDB_CMD_B CDB_CMDS[CMD_CODE_NUM]=
{
	//Note. if add command, remember to add CMD number: CMD_CODE_NUM
	
	//--------------------------------------------------------------//9.2 CDB Module Commands
	{QUERY_STATUS,					cmd_opt_status_return},			//CMD_0000h
	{ENTER_PASSWORD,				cmd_opt_enter_password},		//CMD_0001h
	
	#if password_change_En
	{CHANGE_PASSWORD,				cmd_opt_change_password},		//CMD_0002h	//from jaster feedback,
	#endif
	
	#if !CDB_CMIS4_1	//only CMIS 4.0 support
	{EN_OR_DIS_PASSWORD_PROTECTIOM, cmd_opt_password_unlock_status},//CMD_0003h
	#endif	//!CDB_CMIS4_1
	//{ABORT_CURRENT_BACKGROUND_OPT,	cmd_opt_general_abort},			//CMD_0004h
																	//CMD_0005h-003Fh Reserved

	//--------------------------------------------------------------//9.3 CDB Feature and Capabilities Implemented
	{MODULE_FEATURES,				module_features},				//CMD_0040h
	{FW_UPDATE_FEATURES,			firmware_update_features},		//CMD_0041h
	{PERFORMANCE_MONITORING,		performance_and_data_monitoring_features},	//CMD_0042h
	{BERT_DIAGNOSTIC,				bert_and_diagnostics_features},	//CMD_0043h
																	//CMD_0043h-005Fh Reserved
	//--------------------------------------------------------------//9.4 CDB Bulk Read Commands
																	//CMD_0060h-006Fh Reserved
	//--------------------------------------------------------------//9.5 CDB Bulk Write Commands
																	//CMD_0070h-007Fh Reserved																	

	//--------------------------------------------------------------//9.6 CDB Firmware Download Commands			
	{GET_FW_INFO,					get_firmware_info},				//CMD_0100h
	{STAET_FW_DOWNLOAD,				start_firmware_download},		//CMD_0101h
	{ABORT_FW_DOWNLOAD,				abort_firmware_download},		//CMD_0102h
	{FW_LOAD_DATA_LPL,				write_firmware_image_using_lpl},//CMD_0103h
	{FW_LOAD_DATA_EPL,				write_firmware_image_using_epl},//CMD_0104h
	{FW_READBACK_DATA_LPL,			read_firmware_image_using_lpl},	//CMD_0105h
	{FW_READBACK_DATA_EPL,			read_firmware_image_using_epl},	//CMD_0106h
	{FW_DOWNLOAD_COMPLETE,			complete_firmware_download},	//CMD_0107h
	{FW_COPY_IMAGE,					copy_firmware_image},			//CMD_0108h
	{RUN_IMAGE,						run_firmware_image},			//CMD_0109h
	{COMMIT_IMAGE,					commit_firmware_image},			//CMD_010Ah
																	//CMD_010Bh-01FFh Reserved
																	
	//v00.08 add
	//--------------------------------------------------------------//9.7 CDB Performance Monitor
	{PM_CONTROLS,					pm_controls},					//CMD_0200h
	{PM_FEATURE_ADVERTISEMENT,		pm_feature_advertisement},		//CMD_0201h
	
 	{PM_MODULE_PARAMS_LPL,			pm_module_params_lpl_epl},		//CMD_0210h		
 	{PM_MODULE_PARAMS_EPL,			pm_module_params_lpl_epl},		//CMD_0211h
	{PM_HOST_LPL,					pm_module_params_CH_lpl_epl},	//CMD_0212h
	{PM_HOST_EPL,					pm_module_params_CH_lpl_epl},	//CMD_0213h
	{PM_MEDIA_LPL,					pm_module_params_CH_lpl_epl},	//CMD_0214h
	{PM_MEDIA_EPL,					pm_module_params_CH_lpl_epl},	//CMD_0215h				
	{PM_DATA_PATH_LPL,				pm_module_params_CH_lpl_epl},	//CMD_0216h
	{PM_DATA_PATH_EPL,				pm_module_params_CH_lpl_epl},	//CMD_0217h
 
// 	//{DATA_MONITORING_CONTROLS,		data_monitoring_controls},	//CMD_0280h	//still no use
// 	//{DATA_ADVERTISEMENT,			data_advertisement},			//CMD_0281h	//still no use		
 	
 	{DATA_TEMP_HISTOGRAM,			data_temp_histogram},			//CMD_0290h	
 		
// 	//{DIAG_LOOPBACKS,				diag_loopbacks},				//CMD_0380h	//still no use
							
																	
};

#if !Ext_Flash
//Write flash without erase 
void _flash_write_without_erase(struct _flash_device *const device, const uint32_t dst_addr, uint8_t *buffer, uint32_t length)
{
	uint16_t i;
	uint32_t wr_start_addr = dst_addr;
	uint16_t page_remain_size;
	
	for(i = length; i > 0; i -= page_remain_size)
	{
		page_remain_size = NVMCTRL_PAGE_SIZE - dst_addr % NVMCTRL_PAGE_SIZE;
		if(i < page_remain_size)
			page_remain_size = i;

		_flash_program(device->hw, wr_start_addr , buffer, page_remain_size);
		wr_start_addr += page_remain_size;
		buffer += page_remain_size;
		
	}
}

void nvm_write_buffer_for_CDB(const uint32_t destination_address,const uint8_t *buffer,uint32_t length)
{
	_flash_write_without_erase(&FLASH_0.dev, destination_address, buffer, length);
}

#endif
/*****************************************************
2019.07.26 add
for update the FW version from different way power on
1. first Time Bootloader
2. power on from CMD_0109 RUN
3. normal power on
******************************************************/
void CDB_Function_init(void)
{
		
	//v1.16 CDB ------add
	uint8_t index=0;
// 	uint8_t crc_info[19];
	uint8_t app_crc_info[9];
	uint32_t crc32_data_length, app_crc32_data, CRC_CDB_A, CRC_CDB_B;
#if CMIS5_0
	uint8_t recently_upgrade_area = 0;
	EEPROM_READ( CDB_Recently_Update_Area, (uint8_t*)&recently_upgrade_area, 1);
	
#endif

	
	//2020.10.09 add , every time power on or Reset, do once cal CRC32Table
	clean_Crc32Table();//clean CRC32 Table
	Init_Crc32Table();// cal CRC32 Tab;e
	
	memset((uint8_t*)&PAGE9F_MEMORY, 0x00, 128);
	for(index = 0 ; index <16 ; index++)
		memset((uint8_t*)&PAGEA0_AF_MEMORY[index], 0x00, 128);
	
	//v1.16 CDB
	//register command and its operation
	//build cdb command link-list
	cmd_list_phead = register_cmd(CDB_CMDS, CMD_CODE_NUM);
	
	
	
	uint8_t fw_status_flags[FW_RUN_INFO_size];

	//ReadFromFlash(FW_RUN_INFO_addr, fw_status_flags, FW_RUN_INFO_size);	//read from 0xELS:0x26000, 400:0x68000
	EEPROM_READ( CDB_FW_Run_Info_addr, (uint8_t*)&fw_status_flags, FW_RUN_INFO_size);


#if CMIS5_0
	if(recently_upgrade_area == 0xFF)
	{
		if(fw_status_flags[5] & IMAGEB_RUNNING)
			recently_upgrade_area = area_B;
		else
			recently_upgrade_area = area_A;
			
		EEPROM_PAGE_WRITE( CDB_Recently_Update_Area, &recently_upgrade_area, 1);
	}	
#endif	
	
	if(fw_status_flags[0] == 0xFF)	//If flag is empty or cleared, resume the commit image's flag //0xELS:0x26000, 400:0x6C000
	{
		EEPROM_READ( FW_CRC32_ADD_BOOTLOADER, (uint8_t*)&app_crc_info, sizeof(app_crc_info));
		//get data size and MSB is the first
		crc32_data_length = (uint32_t)app_crc_info[0]<<24 | (uint32_t)app_crc_info[1]<<16 | (uint32_t)app_crc_info[2] << 8 | app_crc_info[3];
		//get CRC32  and MSB is the first
		app_crc32_data = (uint32_t)app_crc_info[4]<<24 | (uint32_t)app_crc_info[5]<<16 | (uint32_t)app_crc_info[6] << 8 | app_crc_info[7];
		
		CRC_CDB_A = 0xFFFFFFFF;
		CRC_CDB_B = 0xFFFFFFFF;
		
		if(crc32_data_length > APP_FLASH_SIZE)	//2020.09.18 limit the max read size, to avoid waste too much time
			crc32_data_length = APP_FLASH_SIZE;
		
		#if  Ext_Flash
			//first compare each sector CRC
			_flash_EEPROM_CRC_cal(FW_IMAGEA_ADDRESS , crc32_data_length >> 2 , &CRC_CDB_A);
			CRC_CDB_A = ~CRC_CDB_A;

				
			if( app_crc32_data != CRC_CDB_A)//if CDB-A's CRC is not match
			{
				_flash_EEPROM_CRC_cal(FW_IMAGEB_ADDRESS , crc32_data_length >> 2 , &CRC_CDB_B);
				CRC_CDB_B = ~CRC_CDB_B;
			}

		#else
			//first compare each sector CRC
			crc_sync_crc32(&CRC_0, FW_IMAGEA_ADDRESS , crc32_data_length >> 2 , &CRC_CDB_A);
			CRC_CDB_A = ~CRC_CDB_A;
			
			if( app_crc32_data != CRC_CDB_A)//if CDB-A's CRC is not match
			{
				crc_sync_crc32(&CRC_0, FW_IMAGEB_ADDRESS , crc32_data_length >> 2 , &CRC_CDB_B);
				CRC_CDB_B = ~CRC_CDB_B;
			}

		#endif
		
		//if first time, fill the default value
		if( app_crc32_data == CRC_CDB_A)
		{
			fw_status_flags[0] = 0x00; //Normal run
			fw_status_flags[1] = 0x03; //Image A commit, Image A Run
			fw_status_flags[2] = 0x00; //Image A erased/empty
			fw_status_flags[3] = MSB_MSA_VERSION;
			fw_status_flags[4] = LSB_MSA_VERSION;
			fw_status_flags[5] = 0x00; //Image B commit, Image B Run
			fw_status_flags[6] = 0x01; //Image B erased/empty
			fw_status_flags[7] = 0x00; //image B FW MSB Version
			fw_status_flags[8] = 0x00; //image B FW LSB Version
			EEPROM_PAGE_WRITE( CDB1_Bin_CRC_Info_addr, app_crc_info, sizeof(app_crc_info));
		}
		else if ( app_crc32_data == CRC_CDB_B)
		{
			fw_status_flags[0] = 0x00; //Normal run
			fw_status_flags[1] = 0x00; //Image A commit, Image A Run
			fw_status_flags[2] = 0x01; //Image A erased/empty
			fw_status_flags[3] = 0x00; //image A FW MSB Version
			fw_status_flags[4] = 0x00; //image A FW LSB Version
			fw_status_flags[5] = 0x03; //Image B commit, Image B Run
			fw_status_flags[6] = 0x00; //Image B erased/empty
			fw_status_flags[7] = MSB_MSA_VERSION; //image B FW MSB Version
			fw_status_flags[8] = LSB_MSA_VERSION; //image B FW LSB Version
			EEPROM_PAGE_WRITE( CDB2_Bin_CRC_Info_addr, app_crc_info, sizeof(app_crc_info));
		}
		else
		{
			fw_status_flags[0] = 0x00; //Normal run
			fw_status_flags[1] = 0x00; //Image A commit, Image A Run
			fw_status_flags[2] = 0x01; //Image A erased/empty
			fw_status_flags[3] = 0x00; //image A FW MSB Version
			fw_status_flags[4] = 0x00; //image A FW LSB Version
			fw_status_flags[5] = 0x00; //Image B commit, Image B Run
			fw_status_flags[6] = 0x01; //Image B erased/empty
			fw_status_flags[7] = 0x00; //image B FW MSB Version
			fw_status_flags[8] = 0x00; //image B FW LSB Version	
		}
		EEPROM_PAGE_WRITE( CDB_FW_Run_Info_addr, fw_status_flags, FW_RUN_INFO_size);
		delay_ms(5);	//only first bootloader will delay this
	}
	
	uint8_t area_offset = 0;	//area_A ..offset = 0
	if( fw_status_flags[5] & IMAGEB_RUNNING)
		area_offset = 4;		//aread_B ..offset = 4
	
	uint8_t cdb_run_info[FW_CDB_RUN_INFO_size];
	//ReadFromFlash(FW_CDB_RUN_INFO, cdb_run_info, 5);	//read from absolute SRAM address

	//memcpy(cdb_run_info, (uint8_t*)CDB_Run_Reset_Flag_addr, FW_CDB_RUN_INFO_size);
	memcpy( (uint8_t*)cdb_run_info,&CDB_Reset_Flag.FW_CDB_RUN_INFO[0], sizeof(CDB_Reset_Flag.FW_CDB_RUN_INFO));	//save flag to SRAM

	//judge which kind of power on
	//from last time CDB CMD_0109 RUN + no DSP udpate, report the new FW version after CMD_0109
	//若是重CMD_0109 跳轉/reset過來, 則更新FW Version, 但此時是使用搬過code 的 version, [此時尚未commit]
	if( (cdb_run_info[0] == 0x01) && (cdb_run_info[1] != 0xFF) \
	 && (cdb_run_info[2] != 0xFF) && (cdb_run_info[3] != 0xFF) \
	 && (CDB_Reset_Flag.DSP_Reset_Mode != 0x01)					) 
	{
		//in-active FW
		PAGE01_MEMORY.PAGE1_MEMORY[0] = fw_status_flags[7-area_offset];
		PAGE01_MEMORY.PAGE1_MEMORY[1] = fw_status_flags[8-area_offset];
				
		//#if CUSTOMER == ARISTA
#if CMIS5_0
		if(SW_Flag.ARISTA_App_En)
#endif
		{
			//in-active FW
			LOWER_MEMORY.RSVD5[42] = fw_status_flags[7-area_offset];	//for ARISTA, show in-active FW version
			LOWER_MEMORY.RSVD5[43] = fw_status_flags[8-area_offset];	//in lower Byte 83-84
		}

		
		//for upload flag from CMD_0109 Run CMD
		LOWER_MEMORY.L_ModuleStateChange |= (cdb_run_info[1] & 0xC0);	//update the CDB complete flag
		if(((cdb_run_info[4] == area_A) && (fw_status_flags[1] & IMAGEA_RUNNING)) ||\
		   ((cdb_run_info[4] == area_B) && (fw_status_flags[5] & IMAGEB_RUNNING))	)
		{
		LOWER_MEMORY.CDB_BLOCK1_STATUS = cdb_run_info[2];	//update the CDB State
		}
		else
		{	//Run image copy fail.
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL;
		}
		
		LOWER_MEMORY.CDB_BLOCK2_STATUS = cdb_run_info[3];
		//set response lpl length
		PAGE9F_MEMORY.RLPL_Len = 0;
		//This should not be returned by the module.
		PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		


		delay_ms(5);	//only after CMD_0109 RUN will delay this
		
		//password protect
		//copy from CMD_0001
		//open access, cause last time is operation from CMD_0109 RUN, which password has been entry
		CDB_PW_recovery();
		//Firmware download feature is unlock
		CDB_CMD_Status.Unlock_FW_Download = true;
		//copy from CheckPassword(void)
		//HostPwd = 1;
		CDB_CMD_Status.run_wo_commit = true;
	}
	else	//normal power sequence from bootloader, 一般模式開機, 更新FW Version
	{
		if(   (fw_status_flags[3+area_offset] != MSB_MSA_VERSION) \
		    ||(fw_status_flags[4+area_offset] != LSB_MSA_VERSION) )
		{
			//for only bootloader app area
			fw_status_flags[3+area_offset] = MSB_MSA_VERSION;
			fw_status_flags[4+area_offset] = LSB_MSA_VERSION;
			EEPROM_PAGE_WRITE( CDB_FW_Run_Info_addr, fw_status_flags, FW_RUN_INFO_size);
			delay_ms(5);	//only after re-bootlaoder with different version FW
		}
		//update in-active FW Version
		PAGE01_MEMORY.PAGE1_MEMORY[0] = fw_status_flags[7-area_offset];
		PAGE01_MEMORY.PAGE1_MEMORY[1] = fw_status_flags[8-area_offset];

		//#if CUSTOMER == ARISTA	//若是Arista, 更新到Arista 指定的位置
#if CMIS5_0
		if(SW_Flag.ARISTA_App_En)
#endif
		{
			//in-active FW
			LOWER_MEMORY.RSVD5[42] = fw_status_flags[7-area_offset];	//for ARISTA, show in-active FW version
			LOWER_MEMORY.RSVD5[43] = fw_status_flags[8-area_offset];	//in lower Byte 83-84
		}
		if(CDB_Reset_Flag.DSP_Reset_Mode == 0x01)	//若開機時此bit = 1, 代表是從 CMD_0109 + DSP FW Upgrade 而來, 故要反應CDB_Flag
		{
			CDB_Reset_Flag.DSP_Reset_Mode = 0x00;	//清除flag ,不使用自訂義區的sram, 以防到CMD_010A中間過程中被清掉
			SW_Flag.CDB_DSP_Reset_Flag = 1;			//			故使用SW_Flag 來繼續傳Flag
			
			//for upload flag from CMD_0109 Run CMD
			LOWER_MEMORY.L_ModuleStateChange |= (cdb_run_info[1] & 0xC0);	//update the CDB complete flag
			LOWER_MEMORY.CDB_BLOCK1_STATUS = cdb_run_info[2];	//update the CDB State
			//LOWER_MEMORY.CDB_BLOCK2_STATUS = cdb_run_info[3];
			//set response lpl length
			PAGE9F_MEMORY.RLPL_Len = 0;
			//This should not be returned by the module.
			PAGE9F_MEMORY.RLPLChkCode = NOT_RETURN;
		
			//password protect
			//copy from CMD_0001
			//open access, cause last time is operation from CMD_0109 RUN, which password has been entry

			CDB_PW_recovery();
			//Firmware download feature is unlock
			CDB_CMD_Status.Unlock_FW_Download = true;
			//copy from CheckPassword(void)
			CDB_CMD_Status.run_wo_commit = true;
		}
	}
	
	//clean CDB RUN information 5 Byte
	memset(&CDB_Reset_Flag.FW_CDB_RUN_INFO[0], 0x00, sizeof(CDB_Reset_Flag.FW_CDB_RUN_INFO));
	
	
	#if CMIS4_1	//v00.13 add
		//for 4.1, here is force PW access
// 		CDB_CMD_Status.Unlock_Level = PASSWORD_ACCEPTED;
		CDB_CMD_Status.Unlock_FW_Download = true;
	#endif //#if CMIS4_1
}




void CDB_PW_backup(void)
{
	CDB_Reset_Flag.Host_PW[0] = HostPASSWORD[0];
	CDB_Reset_Flag.Host_PW[1] = HostPASSWORD[1];
	CDB_Reset_Flag.Host_PW[2] = HostPASSWORD[2];
	CDB_Reset_Flag.Host_PW[3] = HostPASSWORD[3];
}

void CDB_PW_recovery(void)
{
	HostPASSWORD[0] = CDB_Reset_Flag.Host_PW[0];
	HostPASSWORD[1] = CDB_Reset_Flag.Host_PW[1];
	HostPASSWORD[2] = CDB_Reset_Flag.Host_PW[2];
	HostPASSWORD[3] = CDB_Reset_Flag.Host_PW[3];
	
	//為了讓CDB reset/跳轉後保有 PW 權限, 故把PW 備份&復原回去
	//另一個原因是寧波要求 自製CDB_DSP FW upgrade 後, 要能讀出 0xF0 這頁的DSP Version
	
	CheckPassword();//設回PW 權限
}

#endif //CDB_Function
