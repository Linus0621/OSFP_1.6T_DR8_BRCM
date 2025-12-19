#include <All_Include.h>



/*****************************************************************************************/
uint8_t* volatile TableAddr = (uint8_t*)PAGE00_MEMORY;

uint8_t Tunneling_Data[32][128];
uint8_t Tunneling_Data_OneByte;
uint8_t i2c_rx_buffer[RX_MAX_SIZE];
uint8_t i2c_tx_buffer[TX_MAX_SIZE];
uint16_t tx_por = 0;
uint16_t rx_count = 0;
uint16_t rx_buffer_address = 0;
uint16_t firstByte = 1;
uint16_t mem_address = 0;
uint16_t latch_address = 0;
uint16_t start_address = 0;
uint8_t read_callback_flag = 0,current_read_flag = 0;
uint8_t clear_latched_flag = 0;
static uint8_t Empty_Table[128] = {0};
/**************** Arista Two Byte Issue Flags / Structure *****************/
uint8_t U11h_TWO_Byte_Flag[128] = {0};
uint8_t Dummy_Page11_Memory[128] = {0};
uint8_t sync_Page11_Memory[128] = {0}; //2022.09.14 Brian Update
/**************** Arista Two Byte Issue Flags / Structure End *************/

/****************************Password Use******************************************/
uint8_t HostPASSWORD[4] = {0, 0, 0, 0};
uint8_t HostPwd = 0, TablePwd = 0, InfoPwd = 0;
static uint8_t User1Pwd, User2Pwd, User3Pwd, User4Pwd, User5Pwd, User6Pwd;
/****************************Password Use End******************************************/

/****************************Maxlinear DSP Use Start******************************************/
/*
   Maxlinear DSP Upgrade
*/
//record (DSP Downloading file) PC-->MCU
volatile int16_t DSP_count;
//record DSP Downloading file size
volatile uint32_t DSP_file_NUM;
volatile uint8_t DSP_SSPRQ_EXT_Lane;
//response DSP Download STATUS
volatile DSP_Download_STATUS   DSP_STATUS;
//receiver DSP Download data
uint8_t SPI_BUFFER[MAX_HOST_BUFFER] = {0};

//static uint16_t BER_RefreshTimes[2][4] = {0};
//static uint16_t BER_AutoRefreshTimes = 0;
/****************************Maxlinear DSP Use End******************************************/

/****************************BRCM DSP Use Start******************************************/
uint8_t loopback_buf[4],polarity_buf[4];
/****************************BRCM DSP Use End******************************************/

/****************************************************************************************/


#define I2C_NO_OPTION_FRAME     (0xFFFF0000U)


//////////////////////////////////////////////////////////////////////////////////////////////
//  Password Function
/////////////////////////////////////////////////////////////////////////////////////////////
uint8_t CheckPwdEN(uint8_t enableBit, uint8_t passwordPtr[])
{
	if(PASSWORD_PAGE.PWD_EN & enableBit)	//host default password = 0x00 00 10 11
		if(HostPASSWORD[0] == passwordPtr[0])
			if(HostPASSWORD[1] == passwordPtr[1])
				if(HostPASSWORD[2] == passwordPtr[2])
					if(HostPASSWORD[3] == passwordPtr[3])
						return 1;

	return 0;
}

void CheckPassword(void)
{
	//Table Password = 'B' 'o' 'o' 't'
	if(HostPASSWORD[0] == 0xC2)
		if(HostPASSWORD[1] == 0x4F)
			if(HostPASSWORD[2] == 0x4F)
				if(HostPASSWORD[3] == 0x54)
					GoBackToBootloader();

	TablePwd = 0;
	InfoPwd = 0;

	HostPwd = CheckPwdEN(BIT0, PASSWORD_PAGE.hostPassword);
	User1Pwd = CheckPwdEN(BIT1, PASSWORD_PAGE.user1Password);
	User2Pwd = CheckPwdEN(BIT2, PASSWORD_PAGE.user2Password);
	User3Pwd = CheckPwdEN(BIT3, PASSWORD_PAGE.user3Password);
	User4Pwd = CheckPwdEN(BIT4, PASSWORD_PAGE.user4Password);
	User5Pwd = CheckPwdEN(BIT5, PASSWORD_PAGE.user5Password);
	User6Pwd = CheckPwdEN(BIT6, PASSWORD_PAGE.user6Password);


	//Table Password = 0xC3 4A 2D 4C
	if(HostPASSWORD[0] == 0xC3)  //Define your own password
		if(HostPASSWORD[1] == 0x4A)
			if(HostPASSWORD[2] == 0x2D)
				if(HostPASSWORD[3] == 0x4C)
					TablePwd = 1;

	if(HostPASSWORD[0] == 0xC1)  //DSP Info password
		if(HostPASSWORD[1] == 0x4D)
			if(HostPASSWORD[2] == 0x41)
				if(HostPASSWORD[3] == 0x5A)
					InfoPwd = 1;

	if(HostPwd) //For CDB password accept feedback. 20210330.
	{
		CDB_CMD_Status.Unlock_Level = PASSWORD_ACCEPTED;
		CDB_CMD_Status.Unlock_FW_Download = true;
	}
	else
	{
		CDB_CMD_Status.Unlock_Level = PASSWORD_DENIED;
	#if !CDB_CMIS4_1
		CDB_CMD_Status.Unlock_FW_Download = false;
	#endif
	}
}

uint8_t MSAPageAccess(uint8_t checkBit)
{
	volatile uint8_t access;

	if(PASSWORD_PAGE.PWD_EN & 0x80)//PWD_EN bit[7] is password entry.
		access = 1;
	else
		access = 0;

	access |= TablePwd;	//AOI PW Access

	//password Permission
	if(PASSWORD_PAGE.hostAccessArea & checkBit)		//default hostAccessArea = 0x18 / 0001 1000
		access |= HostPwd;
	if(PASSWORD_PAGE.user1AccessArea & checkBit)	//default 0x00
		access |= User1Pwd;
	if(PASSWORD_PAGE.user2AccessArea & checkBit)	//default 0x00
		access |= User2Pwd;
	if(PASSWORD_PAGE.user3AccessArea & checkBit)	//default 0x00
		access |= User3Pwd;
	if(PASSWORD_PAGE.user4AccessArea & checkBit)	//default 0x00
		access |= User4Pwd;
	if(PASSWORD_PAGE.user5AccessArea & checkBit)	//default 0x00
		access |= User5Pwd;
	if(PASSWORD_PAGE.user6AccessArea & checkBit)	//default 0x38	0011 1000
		access |= User6Pwd;

	return access;
}

uint8_t CustomerPageAccess(uint8_t checkBit, uint8_t targetPage)
{
	volatile uint8_t access;

	if(PASSWORD_PAGE.PWD_EN & 0x80)//PWD_EN bit[7] is password entry.
		access = 1;
	else
		access = 0;

	access |= TablePwd;

	//password Permission
	switch(targetPage){
		case CHECK_CUSTOMIZABLE_PAGE:
			if(PASSWORD_PAGE.hostAccessArea & checkBit)		//default hostAccessArea = 0x18 1000
				access |= HostPwd;
			if(PASSWORD_PAGE.user1AccessArea & checkBit)	//default 0x00
				access |= User1Pwd;
			if(PASSWORD_PAGE.user2AccessArea & checkBit)	//default 0x00
				access |= User2Pwd;
			if(PASSWORD_PAGE.user3AccessArea & checkBit)	//default 0x00
				access |= User3Pwd;
			if(PASSWORD_PAGE.user4AccessArea & checkBit)	//default 0x00
				access |= User4Pwd;
			if(PASSWORD_PAGE.user5AccessArea & checkBit)	//default 0x00
				access |= User5Pwd;
			break;

		case CHECK_AWS_RPC_PAGE:
			if(PASSWORD_PAGE.user6AccessArea & checkBit)
				access |= User6Pwd;
			break;

		default:
			break;
	}

	return access;
}

///////////////////////////////////////////////////////////////////////////////////////////////
//  Memory read/write function
///////////////////////////////////////////////////////////////////////////////////////////////
void over_Roll_Check_and_Write(uint8_t* tableAddr)
{
	uint8_t memOffsetAddr, writeLength;
	uint8_t bufOffsetAddr = 0, overRollWrite = 0;
	uint16_t ucCount = rx_count;
	uint8_t ucAddr = mem_address;


	if(rx_count > 128)	//if receive data over 128 Byte / over upper table length
	{
		ucAddr += rx_count;				//ucAddr + rx_count over flow 255
		ucAddr |= BIT7;					//re-point start add : add 128 to roll-over start 128
		bufOffsetAddr = rx_count - 128;	//re-point rx_count  : rx_count -128

		overRollWrite |= BIT0;			//overRollWrite Flag = 1

		ucCount = 128;					//
	}
	else if((ucAddr + rx_count) > 256)
	{
		overRollWrite |= BIT0;			//overRollWrite Flag = 1
	}

	memOffsetAddr = ucAddr - 128;		//overRoll from 128, re-count length
	writeLength = MIN(ucCount, 128 - memOffsetAddr);
	writeLength = MIN(writeLength, 256 - bufOffsetAddr);


	memcpy(tableAddr + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);

	if(overRollWrite & BIT0)
	{
		ucCount -= writeLength;

		bufOffsetAddr += writeLength;
		memOffsetAddr += writeLength;
		memOffsetAddr &= INV_BIT7;

		writeLength = MIN(ucCount, 128 - memOffsetAddr);
		writeLength = MIN(writeLength, 256 - bufOffsetAddr);

		memcpy(tableAddr + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);

		if(ucCount > writeLength)
		{
			bufOffsetAddr += writeLength;
			memOffsetAddr += writeLength;
			memOffsetAddr &= INV_BIT7;
			writeLength = ucCount - writeLength;
			memcpy(tableAddr + memOffsetAddr, &i2c_rx_buffer[bufOffsetAddr], writeLength);
		}
	}
}

uint8_t ReadTables(uint8_t TableSelectByte)
{
	uint8_t errError = 0;

	switch(TableSelectByte)
	{
		case 0:
			TableAddr = (uint8_t*)PAGE00_MEMORY;
			return 0;
		case 1:
			TableAddr = (uint8_t*)&PAGE01_MEMORY;
			return 0;
		case 2:
			TableAddr = (uint8_t*)&PAGE02_MEMORY;
			return 0;
		case 3:
			TableAddr = (uint8_t*)PAGE03_MEMORY;
			return 0;
		case 0x10:
			TableAddr = (uint8_t*)&PAGE10_MEMORY;
			return 0;
		case 0x11:
			TableAddr = (uint8_t*)&PAGE11_MEMORY;
			return 0;
//13/14h Start====================================================================================
		case 0x13:
			TableAddr = (uint8_t*)&PAGE13_MEMORY;	//v1.15 for page 13
			return 0;
		case 0x14:
			TableAddr = (uint8_t*)&PAGE14_MEMORY;	//v1.15 for page 14
			return 0;
//Page 15 Start==================================================================================
#if 0
		//CMIS4.1 page15 Timing Characteristics
		case 0x15:
			TableAddr = (uint8_t*)&PAGE15_MEMORY;
			return 0;
#endif
//VDM Start====================================================================================
		case 0x20:
		case 0x21:
		case 0x22:
		case 0x23:
			TableAddr = (uint8_t *)&Page20_23h_And_bank[TableSelectByte - 0x20];
			return 0;
		case 0x24:
			TableAddr = (uint8_t *)&Page24h_And_bank0;
			return 0;
		case 0x25:	//Read-Time Value Group2 no use
		case 0x26:	//Read-Time Value Group3 no use
		case 0x27:	//Read-Time Value Group4 no use
			TableAddr = (uint8_t *)&Empty_Table;
			return 0;
		case 0x28:
			TableAddr = (uint8_t *)&Page28h_And_bank0;
			return 0;
		case 0x29:	//Threshold Group2 no use
		case 0x2A:	//Threshold Group3 no use
		case 0x2B:	//Threshold Group4 no use
			TableAddr = (uint8_t *)&Empty_Table;
			return 0;
		case 0x2C:
			TableAddr = (uint8_t *)&Page2Ch_And_bank0;
			return 0;
		case 0x2D:
			TableAddr = (uint8_t *)&Page2Dh_And_bank0;
			return 0;
		case 0x2E:	//Reserved
			TableAddr = (uint8_t *)&Empty_Table;
			return 0;
		case 0x2F:
			TableAddr = (uint8_t *)&Page2Fh_And_bank0;
			return 0;
//CDB Start====================================================================================
		case 0x9F://v1.16 CDB
			TableAddr = (uint8_t*)&PAGE9F_MEMORY;	//v1.16 CDB
			return 0;
		case 0xA0://v1.16 CDB
		case 0xA1:
		case 0xA2:
		case 0xA3:
		case 0xA4:
		case 0xA5:
		case 0xA6:
		case 0xA7:
		case 0xA8:
		case 0xA9:
		case 0xAA:
		case 0xAB:
		case 0xAC:
		case 0xAD:
		case 0xAE:
		case 0xAF:
			TableAddr = (uint8_t*)&PAGEA0_AF_MEMORY[TableSelectByte - 0xA0];
			return 0;
		default:
			break;
	}

	//==========================================================2019.07.12
	//The following is protect by TablePwd,
	//if TablePwd = 0 indicate that the access denied
	//so if errError return 1 shows that the upper memory need return page0
	//==========================================================
#if NEW_GAIN_LUT
	if(TableSelectByte == GAIN1_LUT_Page)	//page 0xB0
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, VGA1_LUT_DEFAULT[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == GAIN2_LUT_Page)	//page 0xB1
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, VGA2_LUT_DEFAULT[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
#else
	if((TableSelectByte == GAIN_LUT_Page) || (TableSelectByte == (GAIN_LUT_Page + 1)))	//page 0xB0/B1
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&LDD_VGA_SET[TableSelectByte - GAIN_LUT_Page];
		else
			errError = 1;
	}
#endif
	else if((TableSelectByte == LDD_Page) || (TableSelectByte == (LDD_Page + 1)))	//page 0xB2/B3
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&MACOM_LDD[TableSelectByte - LDD_Page];
		else
			errError = 1;
	}
	else if((TableSelectByte == TIA_Page) || (TableSelectByte == (TIA_Page + 1)))	//page 0xB4/B5
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&MACOM_TIA[TableSelectByte - TIA_Page];
		else
			errError = 1;
	}
	else if(TableSelectByte == Read_Temp_Page)	//0xBD	//for LDD/TIA direct Read all data
	{
		if(TablePwd)    //Password Protected
		{
			TableAddr =  (uint8_t*)Read_Temp[LOWER_MEMORY.Bank_Select];
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == TXEQ_LUT_Page)	//page 0xBE
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, TXEQ_LUT_DEFAULT[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
/***************************************DSP Page Start******************************************/
	else if(TableSelectByte == DSP_FEC_1_Page)		//page 0xB6
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_FEC_MONITOR1;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_FEC_2_Page)		//page 0xB7
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_FEC_MONITOR2;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_GLOBAL_Page)	//page 0xB8
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_GLOBAL;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_STATUS_Page)		//page 0xB9
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_LANE_STATUS;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_HOST_PRBS_Page)		//page 0xBA
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_HOST_PRBS;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_MEDIA_PRBS_Page)		//page 0xBB
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_LINE_PRBS;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_HISTOGRAM_Page)		//page 0xBC
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_CMIS_HISTOGRAM;
//		else
//			errError = 1;
	}
	else if(TableSelectByte == DSP_BER_Page)		//page 0xBF
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_BER;
//		else
//			errError = 1;
	}
	else if ((DSP_HOST_TRX_Page <= TableSelectByte) && (TableSelectByte < (DSP_HOST_TRX_Page + 8))) //page 0xD0 - 0xD7
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_HOST_TRX_CONFIG[TableSelectByte - DSP_HOST_TRX_Page];
//		else
//			errError = 1;
	}
	else if ((DSP_MEDIA_TRX_Page <= TableSelectByte) && (TableSelectByte < (DSP_MEDIA_TRX_Page + 8))) //page 0xD8 - 0xDF
	{
		// [Linus] DSP相關，後續再加
//		if(TablePwd)    //Password Protected
//			TableAddr = (uint8_t*)&DSP_LINE_TRX_CONFIG[TableSelectByte - DSP_MEDIA_TRX_Page];
//		else
//			errError = 1;
	}
/***************************************DSP Page End********************************************/
	else if((BIAS1_Page <= TableSelectByte) && (TableSelectByte < (BIAS1_Page + CHANNEL_NUM)))	//page 0xC0-C7
	{	//Table - Bias LUT
		//Copy LUT (Flash Data) to Common Memory
		if(TablePwd)	//Password Protected
		{
			memcpy(UPPER_MEMORY, BIAS[TableSelectByte - BIAS1_Page], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
		{
			errError = 1;
		}
	}
	else if((MOD1_Page <= TableSelectByte) && (TableSelectByte < (MOD1_Page + CHANNEL_NUM)))	//page 0xC8-CB
	{	//Table - Mod LUT
		//Copy LUT (Flash Data) to Common Memory
		if(TablePwd)
		{    //Password Protected
			memcpy(UPPER_MEMORY, MOD[TableSelectByte - MOD1_Page], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
		{
			errError = 1;
		}
	}
	else if(TableSelectByte == CTLE_TXEQ_Page) //page 0xE0_Read	//v1.16
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&TxEq_Page;
		else
			errError = 1;
	}
	else if(TableSelectByte == CTLE_RXPRE_Page) //page 0xE1_Read	//v1.16
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&RxPre_Page;
		else
			errError = 1;
	}
	else if(TableSelectByte == DEBUG_Page)	//page 0xE2
	{
		if(TablePwd)    //Password Protected
		{
			DEBUG_MEMORY.Manual |= Manual_Mode_ID; //identify product for GUI. Eric.
			TableAddr = (uint8_t*)&DEBUG_MEMORY;
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == CTLE_RXAMP_Page) //page 0xE3_Read	//v1.16
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&RxAmp_Page;
		else
			errError = 1;
	}
	else if(TableSelectByte == CALIB_GB_Page)	//page 0xE4
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&CALIB_GB;
		else
			errError = 1;
	}
	else if(TableSelectByte == CTLE_RXPOST_Page) //page 0xE5_Read	//v1.16
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&RxPost_Page;
		else
			errError = 1;
	}
	else if(TableSelectByte == CALIB_CH_Page)	//page 0xE6
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&CALIB_CH;
		else
			errError = 1;
	}
	else if(TableSelectByte == (CALIB_CH_Page + 1))	//page 0xE7
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&CALIB_TXP;
		else
			errError = 1;
	}
	else if(TableSelectByte == DSP_LTX_MAIN_LUT)	//page 0xE9
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, DSP_LTX_MAIN_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == DSP_LTX_PRE_LUT)	//page 0xEA
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, DSP_LTX_PRE_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == DSP_LTX_POST_LUT)	//page 0xEB
	{
		if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))    //Password Protected
		{
			memcpy(UPPER_MEMORY, DSP_LTX_POST_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select], 128);
			TableAddr = UPPER_MEMORY;
		}
		else
			errError = 1;
	}
	else if(TableSelectByte == Temp_Page)	//page 0xEC
	{
		TableAddr = (uint8_t*)&Temp;
	}
	else if(TableSelectByte == Identify_Page)	//page 0xF0
	{
		if(TablePwd)
		{    //Password Protected
			TableAddr = (uint8_t*)IDENTIFY_PAGE;
		}
		else if(InfoPwd)//For Custom read DSP version. Eric add
		{
			memset(UPPER_MEMORY, 0, 128);
			memcpy((uint8_t*)&UPPER_MEMORY[0x40], (uint8_t*)&IDENTIFY_PAGE[0x40], 32);//Module info
			memcpy((uint8_t*)&UPPER_MEMORY[0x6B], (uint8_t*)&IDENTIFY_PAGE[0x6B], 4);//DSP FW version
			TableAddr = (uint8_t*)UPPER_MEMORY;
		}
		else
		{
			errError = 1;
		}
	}
	else if(TableSelectByte == SRAM_Default_Page)	//page 0xF2
	{
		if(TablePwd)	//Password Protected
		{
			memcpy(UPPER_MEMORY, SRAM_PAGE_DEFAULTS, 128);
			TableAddr = (uint8_t*)UPPER_MEMORY;
		}
		else
		{
			errError = 1;
		}
	}
	else if(TableSelectByte == Password_Page)	//page 0xF4
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)&PASSWORD_PAGE;
		else
			errError = 1;
	}
	else if(TableSelectByte == inner_INFO_page)	//page 0xFA
	{
		if(TablePwd)    //Password Protected
			TableAddr = (uint8_t*)inner_INFO_Backup;
		else
			errError = 1;
	}
	else
	{
		errError = 1;
	}

	return errError;
}


//receive data from host
void Write_To_Memory(void)
{
	uint8_t WriteFlash = NOT_WORK;

	const uint8_t* SourceAddr = 0;
	uint32_t DestAddr = 0;

	uint16_t ucCount_CDB_extend_use = 0;

	uint16_t dataEnd, dataSize;

	uint8_t *dsp_lane_ctrl_ptr,*lane_ctrl_buf_ptr;
	// [Linus] DSP相關，後續再加
//	DSP_LANE_STATUS_MAP		lane_ctrl_buf;
//	DSP_TRX_CONFIG_MAP		trx_config_buf;
	uint8_t ber_buf;
	uint8_t dsp_page = 0;

	//Faster code execution
#if !CDB_EN
	uint8_t ucCount = (uint8_t)i2c_rx_buffer_count;
	uint8_t ucAddr = i2c_slave_packet.mem_address;
#else
	uint16_t ucCount = rx_count;
	uint16_t ucAddr = mem_address;
#endif
	uint8_t access = 1;


	//Address is within SRAM configuration
	// This is if the address is in Lower Memory (SRAM Volatile), for byte 0~127
	if(ucAddr < SRAM_END_ADDR)	//ucAddr < 128
	{
		//Update write address
		// This is for non monitoring type functions. Only exception is address 0x18 (See below)
		if((ucAddr + ucCount) > SRAM_WRITABLE_ADDR)	//ucAddr >= 26  &  ucAddr < 128
		{
			//receive i2c write command from host, and write this value to lower memory
			ExecuteCmdLowerMemory(ucAddr);
		}
	}
	else// for byte >=128
	{	//Upper page
		ucCount_CDB_extend_use = ucCount;	//v1.16 original value copy for CDB EPL Length
#if !CDB_EN	//original code
		if((ucAddr + ucCount) > 256)//Avoid data write over to other page
			ucCount = 256 - ucAddr;
#else
		if((ucAddr + ucCount) > 256)//Avoid data write over to other page
		{
			ucCount = 256 - ucAddr;
		}

#endif

		if(access)
		{
			//Page0
			if(LOWER_MEMORY.PAGE == 0x00)
			{
				access = MSAPageAccess(BIT0);

				if(access)
				{
					over_Roll_Check_and_Write(PAGE00_MEMORY);
					PAGE00_MEMORY[94] = CheckSumArithmatic_8t(PAGE00_MEMORY, &PAGE00_MEMORY[93]);
					LOWER_MEMORY.IDENTIFIER = PAGE00_MEMORY[0];

					WriteFlash = PAGE00_TO_PAGE02;

				}
			}
			else if(LOWER_MEMORY.PAGE == 0x01) //Page1
			{
				access = MSAPageAccess(BIT1);

				if(access)
				{
					uint8_t P01_inactive_FW_backup[2];
					memcpy(&P01_inactive_FW_backup[0],&PAGE01_MEMORY.PAGE1_MEMORY[0],2);     //v01.31b ?��?不被?��?該�?�?
					over_Roll_Check_and_Write((uint8_t*)&PAGE01_MEMORY);
					memcpy(&PAGE01_MEMORY.PAGE1_MEMORY[0],&P01_inactive_FW_backup[0],2);     //v01.31b ?�份?��?

					PAGE01_MEMORY.CC_BASE = CheckSumArithmatic_8t(&PAGE01_MEMORY.PAGE1_MEMORY[2], &PAGE01_MEMORY.CC_BASE - 1);

					WriteFlash = PAGE00_TO_PAGE02;

				}
			}
			else if(LOWER_MEMORY.PAGE == 0x02) //Page2
			{
				access = MSAPageAccess(BIT2);

				if(access)
				{
					over_Roll_Check_and_Write((uint8_t*)&PAGE02_MEMORY);
					PAGE02_MEMORY.CC_THRESH = CheckSumArithmatic_8t((uint8_t*)&PAGE02_MEMORY, (uint8_t*)&PAGE02_MEMORY.CC_THRESH - 1);

					WriteFlash = PAGE00_TO_PAGE02;

				}
			}
			else if(LOWER_MEMORY.PAGE == 0x03) //PAGE3
			{
				access = MSAPageAccess(BIT3);

				if(access)
				{
					over_Roll_Check_and_Write((uint8_t*)PAGE03_MEMORY);
					WriteFlash = PAGE03;

				}
			}
			else if(LOWER_MEMORY.PAGE == 0x10) //Page10h
			{
// 				if(!LOWER_MEMORY.Bank_Select)
 				{
					ExecuteCmdPage10(ucAddr);
 				}
      }
// 13/14 Start =============================================================================
			#if Page13_14
			else if(LOWER_MEMORY.PAGE == 0x13) //PAGE13	//v1.15
			{
				ExecuteCmdPage13(ucAddr);
				if(TablePwd)
				{
					DestAddr = (uint32_t)PAGE13_MEMORY_DEFAULTS;
					SourceAddr = TableAddr;
					WriteFlash = COMMON_FLASH;
				}
            }
			else if(LOWER_MEMORY.PAGE == 0x14) //PAGE14
			{
				over_Roll_Check_and_Write((uint8_t*)UPPER_MEMORY);
				if(PAGE14_MEMORY.DiagnosticsSelector ^ UPPER_MEMORY[0])
				{
					PAGE14_MEMORY.DiagnosticsSelector = UPPER_MEMORY[0];
					memset((uint8_t*)PAGE14_MEMORY.ErrInformationRegisters, 0x00, 64);
//					UpdatePRBSInformation();	// [Linus] DSP相關，先mark
				}
			}
			#endif
			#if 0//Page15 //?�寧波�?論�?不�?20210639
			else if(LOWER_MEMORY.PAGE == 0x15)//CMIS4.1 page15 Timing Characteristics
			{
				if(TablePwd)
				{
					over_Roll_Check_and_Write((uint8_t*)&PAGE15_MEMORY);	//copy i2c buffer to this SRAM:Page15

					SourceAddr = TableAddr;
					WriteEEPROM = 1;
					EEPROM_address = PAGE15_EEPROM_DEFAULTS;
				}
			}
			#endif
// VDM Start =============================================================================
			#if VDM_Funtion
			else if(LOWER_MEMORY.PAGE == 0x28) //v11.16, PAGE2F for VDM mask
			{
				if(TablePwd)
				{
					over_Roll_Check_and_Write((uint8_t*)&Page28h_And_bank0);	//copy i2c buffer to this SRAM:Page28h_And_bank0

					SourceAddr = TableAddr;
					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&Flash_PAGE28_VDM_Threshold;

				}
			}
			else if(LOWER_MEMORY.PAGE == 0x29) //v11.16, PAGE2F for VDM mask
			{
				if(TablePwd)
				{
					over_Roll_Check_and_Write((uint8_t*)&Page29h_And_bank0);	//copy i2c buffer to this SRAM:Page29h_And_bank0

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&Flash_PAGE29_VDM_Threshold;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == 0x2A) //v11.16, PAGE2F for VDM mask
			{
				if(TablePwd)
				{
					over_Roll_Check_and_Write((uint8_t*)&Page2Ah_And_bank0);	//copy i2c buffer to this SRAM:Page2Ah_And_bank0

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&Flash_PAGE29_VDM_Threshold;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == 0x2B) //v11.16, PAGE2F for VDM mask
			{
				if(TablePwd)
				{
					over_Roll_Check_and_Write((uint8_t*)&Page2Bh_And_bank0);	//copy i2c buffer to this SRAM:Page2Bh_And_bank0

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&Flash_PAGE29_VDM_Threshold;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == 0x2D) //v11.16, PAGE2F for VDM mask
			{
				ExecuteCmdUpperPage2D(ucAddr);
			}
			else if(LOWER_MEMORY.PAGE == 0x2F) //v11.16, PAGE2F for VDM Latch
			{
				ExecuteCmdUpperPage2F(ucAddr);
			}
			#endif //VDM_Funtion
// CDB Start =============================================================================
			#if CDB_Function
			else if(LOWER_MEMORY.PAGE == 0x9F)	//v1.16 CDB
			{
				{
					//save i2c_rx_buffer to PAGE9F_MEMORY(SRAM)
					over_Roll_Check_and_Write((uint8_t*)&PAGE9F_MEMORY);//over roll protect
					/**************************************************************
					*method1:write byte 128 and 129 in a single TWI transaction.
					*method2:write byte 128 in one transaction, followed by write
					*to byte 129 in second TWI transaction.
					reference CMIS 4.0 _ 8.13.1 ~ 8.13.2
					**************************************************************/
					//if (((ucAddr == 128) & (ucCount == 2)) || ((ucAddr == 129) & (ucCount == 1))) //v00.13 add for implement Method.2 in 8.13
					if(( ucAddr + ucCount) == 130)	//128+2 or 129+1	//v00.15 revise for more efficient code
					{
						if(PAGE9F_MEMORY.CMD_Code == 0x0901)
						{
							SW_Flag.CDB_0109_Modify_Flag = 0x01;
							memcpy((uint8_t*)&SW_Flag.CDB_0109_back_up[0],(uint8_t*)&PAGE9F_MEMORY,128);
						}
						else
						{
							__HAL_I2C_DISABLE(&hi2c1);//disable I2C during CDB CMD process. debug from Cisco. 20231113.
							forceground_control();
							__HAL_I2C_ENABLE(&hi2c1);//enable I2C after finish CDB CMD. debug from Cisco. 20231113.
						}
					}
				}
			}
			else if((0xA0 <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE <= 0xAF))	//v1.16 CDB
			{
				if(ucCount_CDB_extend_use > 2048)
					ucCount_CDB_extend_use = 2048;

				if(ucCount_CDB_extend_use > ((0xB0 - LOWER_MEMORY.PAGE)<<7))
				{
					uint16_t ReminCnt = &PAGEA0_AF_MEMORY[15].EPL_Data[127] - &PAGEA0_AF_MEMORY[LOWER_MEMORY.PAGE - 0xA0].EPL_Data[ucAddr-128];
					uint16_t OverCnt = ucCount_CDB_extend_use-ReminCnt;
					memcpy(&PAGEA0_AF_MEMORY[LOWER_MEMORY.PAGE - 0xA0].EPL_Data[ucAddr-128], &i2c_rx_buffer[0], ReminCnt);

					memcpy(&PAGEA0_AF_MEMORY[0].EPL_Data[0], &i2c_rx_buffer[0+ReminCnt], OverCnt);
					LOWER_MEMORY.PAGE = 0xA0 + ((OverCnt-1) >> 7);
				}
				else
				{
					memcpy(&PAGEA0_AF_MEMORY[LOWER_MEMORY.PAGE - 0xA0].EPL_Data[ucAddr-128], &i2c_rx_buffer[0], ucCount_CDB_extend_use);
					uint16_t PageRemainByteCount = 0xFF - ucAddr + 1;
					if (ucCount_CDB_extend_use > PageRemainByteCount)
					{
						LOWER_MEMORY.PAGE += 1;
						ucCount_CDB_extend_use -= PageRemainByteCount;
					}
					LOWER_MEMORY.PAGE += ((ucCount_CDB_extend_use-1) >> 7);
				}
			}
			#endif //CDB_Function
// inner Table Start =============================================================================
			else if((LOWER_MEMORY.PAGE == LDD_Page) || (LOWER_MEMORY.PAGE == LDD_Page + 1)) //Table - LDD
			{
				//Password Protected
				if(TablePwd)
				{
					uint8_t die = LOWER_MEMORY.PAGE - LDD_Page;

					//DSP can only control in Manual mode
					if((DEBUG_MEMORY.Now_State & MANUAL) == MANUAL)
					{
						if(ucAddr == 0xFF && ucCount == 1)
						{
							MACOM_LDD[die].read_page = i2c_rx_buffer[0];	//reg:0xE1
//							LDD_read_All(die);	// [Linus] LDD相關，先mark
						}
						else if(ucAddr == 0xFB && ucCount == 4)
						{
							MACOM_LDD[die].page_select	= i2c_rx_buffer[0];
							MACOM_LDD[die].data_addr	= i2c_rx_buffer[1];
							MACOM_LDD[die].data			= i2c_rx_buffer[2];
							MACOM_LDD[die].direct_RW	= i2c_rx_buffer[3];
							// [Linus] LDD相關，先mark
//							MACOM_LDD[die].direct_ctrl_status = LDD_Direct_Control(MACOM_LDD[die].page_select, MACOM_LDD[die].data_addr, &MACOM_LDD[die].data, MACOM_LDD[die].direct_RW);
						}
						else
						{
							dataEnd = ucAddr + ucCount;
							if(dataEnd > 256)
								dataEnd = 256;
							dataSize = dataEnd - ucAddr;
							ucAddr &= 0x7F;

							WriteFlash = COMMON_FLASH;
							memcpy(&(((uint8_t*)(&MACOM_LDD[die]))[ucAddr]), &i2c_rx_buffer[0], dataSize);
							DestAddr = (uint32_t)LDD_DEFAULT[die];

							SourceAddr = (uint8_t*)(&MACOM_LDD[die]);

//							if(DEBUG_MEMORY.Now_State & 0x0F != MODULE_LOWPOWER_STATE)
//								LDD_INIT();
							SW_Flag.ReInitLDD = 1;
						}
					}
				}
			}
#if NEW_GAIN_LUT
			else if(LOWER_MEMORY.PAGE == GAIN1_LUT_Page)
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&VGA1_LUT_DEFAULT[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == GAIN2_LUT_Page)
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&VGA2_LUT_DEFAULT[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
#else
			else if((LOWER_MEMORY.PAGE == GAIN_LUT_Page) || (LOWER_MEMORY.PAGE == GAIN_LUT_Page + 1)) //Table - LDD
			{
				//Password Protected
				if(TablePwd)
				{
					uint8_t die = LOWER_MEMORY.PAGE - GAIN_LUT_Page;

					dataEnd = ucAddr + ucCount;
					if(dataEnd > 256)
						dataEnd = 256;
					dataSize = dataEnd - ucAddr;
					ucAddr &= 0x7F;

					WriteFlash = COMMON_FLASH;
					memcpy(&(((uint8_t*)(&LDD_VGA_SET[die]))[ucAddr]), &i2c_rx_buffer[0], dataSize);
					DestAddr = (uint32_t)VGA_LUT_DEFAULT[die];

					SourceAddr = (uint8_t*)(&LDD_VGA_SET[die]);
				}
			}
#endif
			else if((LOWER_MEMORY.PAGE == TIA_Page) || (LOWER_MEMORY.PAGE == TIA_Page + 1)) //Table - TIA
			{
				//Password Protected
				if(TablePwd)
				{
					uint8_t die = LOWER_MEMORY.PAGE - TIA_Page;

					//DSP can only control in Manual mode
//					if((DEBUG_MEMORY.Now_State & MANUAL) == MANUAL)
//					{
						if(ucAddr == 0xFF && ucCount == 1)
						{
							if(i2c_rx_buffer[0] & 0x01)
							{
								SW_Flag.TIA_Read_All |= (0x01 << die);
								I2C_S_FLAG.EXECUTE.CMD_IS.TIA = 1;
							}
							else if(i2c_rx_buffer[0] & 0x02)
							{
								SW_Flag.TIA_Initial |= (0x01 << die);
								I2C_S_FLAG.EXECUTE.CMD_IS.TIA = 1;
							}
						}
						else
						{
							dataEnd = ucAddr + ucCount;
							if(dataEnd > 256)
								dataEnd = 256;
							dataSize = dataEnd - ucAddr;
							ucAddr &= 0x7F;

							WriteFlash = COMMON_FLASH;
							memcpy(&(((uint8_t*)(&MACOM_TIA[die]))[ucAddr]), &i2c_rx_buffer[0], dataSize);
							DestAddr = (uint32_t)TIA_DEFAULT[die];

							SourceAddr = (uint8_t*)(&MACOM_TIA[die]);

							SW_Flag.TIA_Initial |= (0x01 << die);
						}
//					}
				}
			}
			else if(LOWER_MEMORY.PAGE == Temp_Page) //Table - Temp 0xEC
			{
				//memcpy(&Temp + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);
				memcpy((uint8_t*)&Temp + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);

				WriteFlash = COMMON_FLASH;
				DestAddr = (uint32_t)TEMP_DEFAULT;
				SourceAddr = (uint8_t*)&Temp;

				if((ucAddr >= 0x80) && (ucAddr < 0x90))
				{
					SW_Flag.AD5593R_1_Act = 1;
				}else if((ucAddr >= 0x90) && (ucAddr < 0xA0)){
					SW_Flag.AD5593R_2_Act = 1;
				}else if((ucAddr >= 0xA0) && (ucAddr < 0xA8)){
					SW_Flag.LDD_Act = 1;
				}
			}
			/*************************** BRCM DSP Start *******************************/
			else if (LOWER_MEMORY.PAGE == DSP_FEC_1_Page)	//page 0xB6
			{
				if(TablePwd)
				{	// [Linus] DSP相關，後續再加
//					over_Roll_Check_and_Write((uint8_t*)&DSP_FEC_MONITOR1);
//					if((I2C_S_FLAG.BD_FEC_MON.CMD_IS.fec_flag == 0) && (DSP_FEC_MONITOR1.side.enable) && (DSP_FEC_MONITOR1.control_lane))
//					{
//						//Init the DSP FEC Monitor
//						I2C_S_FLAG.BD_FEC_MON.CMD_IS.init = 1;
//						I2C_S_FLAG.BD_FEC_MON.CMD_IS.fec_flag = 1;
//					}
//					else if((I2C_S_FLAG.BD_FEC_MON.CMD_IS.fec_flag == 1) && (DSP_FEC_MONITOR1.side.enable == 0))
//					{
//						//De-Init the DSP FEC Monitor
//						I2C_S_FLAG.BD_FEC_MON.CMD_IS.deinit = 1;
//						I2C_S_FLAG.BD_FEC_MON.CMD_IS.fec_flag = 0;
//					}
//					else if((I2C_S_FLAG.BD_FEC_MON.CMD_IS.fec_flag == 1) && (DSP_FEC_MONITOR1.side.enable == 1) && (DSP_FEC_MONITOR1.control_lane))
//					{
//						//Get DSP FEC Monitor Information
//						I2C_S_FLAG.BD_FEC_MON.CMD_IS.get_info = 1;
//					}
//					WriteFlash = NOT_WORK;
				}
				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			else if(LOWER_MEMORY.PAGE == DSP_GLOBAL_Page)	//Page B8h
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
//				{
//					//Copy the polarity and loopback setting before update the new setting
//					memcpy(&loopback_buf[0],&DSP_GLOBAL.loopback.host_remote,4);
//					memcpy(&polarity_buf[0],&DSP_GLOBAL.polarity.htx,4);
//
//					over_Roll_Check_and_Write((uint8_t*)&DSP_GLOBAL);
//
//					DestAddr = (uint32_t)&DSP_GLOBAL_DEFAULTS;
//					SourceAddr = TableAddr;
//
//					if((ucAddr >= 0x80) && (ucAddr < 0x9C) &&
//					(ucAddr != 0x92) && (ucAddr != 0x96))			//Modified Chip Mode
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.Chip_Mode = 1;
//						WriteFlash = COMMON_FLASH;
//					}
//					else if((ucAddr >= 0x9D) && (ucAddr < 0xA0))
//					{
//						WriteFlash = COMMON_FLASH;
//					}
//					else if((ucAddr >= 0xC0) && (ucAddr < 0xC4))			//Modified PMIC
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.PMIC = 1;
//						WriteFlash = COMMON_FLASH;
//					}
//					else if (ucAddr == 0xC4)
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.SET_VDDM_SLAVE = 1;
//						WriteFlash = NOT_WORK;
//					}
//					else if (ucAddr == 0xC5)
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.SET_AVDD_SLAVE = 1;
//						WriteFlash = NOT_WORK;
//					}
//					else if (ucAddr == 0xC6)
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.SET_AVS_SLAVE_DISABLE = 1;
//						WriteFlash = NOT_WORK;
//					}
//					else if (ucAddr == 0xC7)
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.SET_AVS_SLAVE_ENABLE= 1;
//						WriteFlash = NOT_WORK;
//					}
//					else if((ucAddr >= 0xD0) && (ucAddr < 0xF0))			//Modified Lane Swap
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.Lane_Swap = 1;
//						WriteFlash = COMMON_FLASH;
//					}
//					else if((ucAddr >= 0xB0) && (ucAddr < 0xBA) && (ucAddr != 0xB4))	//Modified Polarity
//					{
//						I2C_S_FLAG.B8_DSP_GLOBAL.CMD_IS.Polar_Loopback = 1;
//						WriteFlash = COMMON_FLASH;
//					}
//					I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
//
//					if (ucAddr > 0xF9)	//Read Chip's Information
//					{
// 						//RESET_WATCH_DOG;
//						I2C_S_FLAG.READ_DSP_INFO.CMD 		= DSP_GLOBAL.read.DSP_INFO.CMD;
//						I2C_S_FLAG.READ_DSP_POLAR_LPBK.CMD 	= DSP_GLOBAL.read.DSP_POLAR_LPBK.CMD;
//						I2C_S_FLAG.READ_DSP_HTX_INFO.CMD 	= DSP_GLOBAL.read.DSP_HTX_INFO.CMD;
//						I2C_S_FLAG.READ_DSP_HRX_INFO.CMD 	= DSP_GLOBAL.read.DSP_HRX_INFO.CMD;
//						I2C_S_FLAG.READ_DSP_LTX_INFO.CMD 	= DSP_GLOBAL.read.DSP_LTX_INFO.CMD;
//						I2C_S_FLAG.READ_DSP_LRX_INFO.CMD 	= DSP_GLOBAL.read.DSP_LRX_INFO.CMD;
//						WriteFlash = NOT_WORK;
//					}
//				}
			}
			else if (LOWER_MEMORY.PAGE == DSP_STATUS_Page)	//page 0xB9
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
//				{
//					DestAddr = (uint32_t)&DSP_LANE_STATUS;
//					SourceAddr = TableAddr;
//					memcpy((uint8_t*)&lane_ctrl_buf,((uint8_t*)&DSP_LANE_STATUS),sizeof(lane_ctrl_buf));
//					over_Roll_Check_and_Write((uint8_t*)&DSP_LANE_STATUS);
//
//					//Check Host 15 lane control items
//					dsp_lane_ctrl_ptr = &DSP_LANE_STATUS.host.control.eye_margin_switch;
//					lane_ctrl_buf_ptr = &lane_ctrl_buf.host.control.eye_margin_switch;
//					I2C_S_FLAG.LANE_CTRL.host.content = 0;
//					for(uint8_t i=0;i<15;i++)
//					{
//						if(*(dsp_lane_ctrl_ptr+i) != *(lane_ctrl_buf_ptr+i))
//						{
//							I2C_S_FLAG.LANE_CTRL.host.content |= 1 << i;
//						}
//					}
//					if(I2C_S_FLAG.LANE_CTRL.host.content)
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.HOST_LANE_CTRL = 1;
//					//Check Line 15 lane control items
//					dsp_lane_ctrl_ptr = &DSP_LANE_STATUS.line.control.eye_margin_switch;
//					lane_ctrl_buf_ptr = &lane_ctrl_buf.line.control.eye_margin_switch;
//					I2C_S_FLAG.LANE_CTRL.line.content = 0;
//					for(uint8_t i=0;i<15;i++)
//					{
//						if(*(dsp_lane_ctrl_ptr+i) != *(lane_ctrl_buf_ptr+i))
//						{
//							I2C_S_FLAG.LANE_CTRL.line.content |= 1 << i;
//						}
//					}
//					if(I2C_S_FLAG.LANE_CTRL.line.content)
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.LINE_LANE_CTRL = 1;
//					if (ucAddr == 0xBF)
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_HOST_SNR = 1;		//HOST SNR
//					else if (ucAddr == 0xFF)
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_LINE_SNR = 1;		//LINE SNR
//
//
//					if(I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_HOST_SNR)
//					{
////						DSP_GET_BRCM_SNR(ALL_HOST_SIDE);		//HOST SNR	// [Linus] DSP相關，後續再加
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_HOST_SNR = 0;
//					}
//					if(I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_LINE_SNR)
//					{
////						DSP_GET_BRCM_SNR(ALL_MEDIA_SIDE);		//LINE SNR	// [Linus] DSP相關，後續再加
//						I2C_S_FLAG.B9_DSP_LANE_STATUS.CMD_IS.READ_HOST_SNR = 0;
//					}
//
//					WriteFlash = NOT_WORK;
//				}
//				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			else if (LOWER_MEMORY.PAGE == DSP_HOST_PRBS_Page)	//page 0xBA
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
// 				{
////					DestAddr = (uint32_t)&DSP_HOST_PRBS_DEFAULTS;	// [Linus] DSP相關，後續再加
//					SourceAddr = TableAddr;
////					over_Roll_Check_and_Write((uint8_t*)&DSP_HOST_PRBS);	// [Linus] DSP相關，後續再加
//					if(ucAddr<0xC0)
//						I2C_S_FLAG.BA_DSP_HOST_PRBS = BIT0;
//					else if (ucAddr == 0xFE)
//						I2C_S_FLAG.BA_DSP_HOST_PRBS = BIT4;
//					else if (ucAddr == 0xFF)
//						I2C_S_FLAG.BA_DSP_HOST_PRBS = BIT5;
//
//					if (DSP_HOST_PRBS.prbs_info.flash_save)
//					{
//						DSP_HOST_PRBS.prbs_info.flash_save = 0;
//						WriteFlash = COMMON_FLASH;
//					}else
//						WriteFlash = NOT_WORK;
//				}
//
//				if(I2C_S_FLAG.BA_DSP_HOST_PRBS)
//				{
//					//RESET_WATCH_DOG;
//					if(I2C_S_FLAG.BA_DSP_HOST_PRBS & BIT0)//Set PRBS GEN/MON
//					{
//						DSP_SET_HOST_PRBS();
//					}
//					if(I2C_S_FLAG.BA_DSP_HOST_PRBS & BIT4)// Clear PRBS
//					{
//						DSP_CLR_HOST_PRBS(DSP_HOST_PRBS.prbs_status.clear_lane & 0xF0);
//					}
//					if(I2C_S_FLAG.BA_DSP_HOST_PRBS & BIT5)// GET PRBS
//					{
//						DSP_GET_HOST_PRBS();
//					}
//					I2C_S_FLAG.BA_DSP_HOST_PRBS = 0;
//				}
			}
			else if (LOWER_MEMORY.PAGE == DSP_MEDIA_PRBS_Page)	//page 0xBB
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
// 				{
////					DestAddr = (uint32_t)&DSP_LINE_PRBS_DEFAULTS;	// [Linus] DSP相關，後續再加
//					SourceAddr = TableAddr;
//					over_Roll_Check_and_Write((uint8_t*)&DSP_LINE_PRBS);	// [Linus] DSP相關，後續再加
//
//					if(ucAddr<0xC0)
//						I2C_S_FLAG.BB_DSP_LINE_PRBS = BIT0;
//					else if (ucAddr == 0xFE)
//						I2C_S_FLAG.BB_DSP_LINE_PRBS = BIT4;
//					else if (ucAddr == 0xFF)
//						I2C_S_FLAG.BB_DSP_LINE_PRBS = BIT5;
//
//					if (DSP_LINE_PRBS.prbs_info.flash_save)
//					{
//						DSP_LINE_PRBS.prbs_info.flash_save = 0;
//						WriteFlash = COMMON_FLASH;
//					}else
//						WriteFlash = NOT_WORK;
//				}
//
//				if(I2C_S_FLAG.BB_DSP_LINE_PRBS)
//				{
//					//RESET_WATCH_DOG;
//					if(I2C_S_FLAG.BB_DSP_LINE_PRBS & BIT0)//Set PRBS GEN/MON
//					{
//						DSP_SET_LINE_PRBS();
//					}
//					if(I2C_S_FLAG.BB_DSP_LINE_PRBS & BIT4)// Clear PRBS
//					{
//						DSP_CLR_LINE_PRBS(DSP_LINE_PRBS.prbs_status.clear_lane & 0xF0);
//					}
//					if(I2C_S_FLAG.BB_DSP_LINE_PRBS & BIT5)// GET PRBS
//					{
//						DSP_GET_LINE_PRBS();
//					}
//					I2C_S_FLAG.BB_DSP_LINE_PRBS = 0;
//				}
//				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			else if (LOWER_MEMORY.PAGE == DSP_HISTOGRAM_Page)	//page 0xBC
			{
				if(TablePwd)
				{
//					over_Roll_Check_and_Write((uint8_t*)&DSP_CMIS_HISTOGRAM);	// [Linus] DSP相關，後續再加
					I2C_S_FLAG.BC_DSP_HISTOGRAM = 1;
					WriteFlash = NOT_WORK;

					if(I2C_S_FLAG.BC_DSP_HISTOGRAM)
					{
//						DSP_GET_CMIS_HISTOGRAM();	// [Linus] DSP相關，先mark
						I2C_S_FLAG.BC_DSP_HISTOGRAM = 0;
					}

				}
				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			else if (LOWER_MEMORY.PAGE == DSP_BER_Page)	//page 0xBF
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
//				{
////					ber_buf = DSP_BER.info.enable_lanes;	// [Linus] DSP相關，後續再加
//					over_Roll_Check_and_Write((uint8_t*)&DSP_BER);
//					if((DSP_BER.info.enable_lanes == 0) || (DSP_BER.info.control.item.clear))//Means to clear the BER count.
//					{
//						//clear all BER status data
//						memset((uint8_t*)&DSP_BER,0,96); //Clear all BER data
//						if(DSP_BER.info.control.item.host_ber_test)
//							DSP_CLR_HOST_PRBS(0xFF);
//						else if(DSP_BER.info.control.item.line_ber_test)
//							DSP_CLR_LINE_PRBS(0xFF);
//
//						DSP_BER.info.control.item.clear = 0;
//					}
//					else if(DSP_BER.info.enable_lanes)
//					{
//
//						DSP_BER_INIT();//Initial the PRBS Generator and Monitor
//						delay_ms(10);
//						memset((uint8_t*)&DSP_BER,0,96);//Clear the BER info
//
//						if(DSP_BER.info.control.item.host_ber_test)
//							DSP_CLR_HOST_PRBS(0xFF);
//						else if(DSP_BER.info.control.item.line_ber_test)
//							DSP_CLR_LINE_PRBS(0xFF);
//
//						//Clear the TCC flag
//						CDB_TCC_Flag.F_DSP_BER = 0;
//					}
//					WriteFlash = NOT_WORK;
//				}
			}
			else if((DSP_HOST_TRX_Page <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE < (DSP_HOST_TRX_Page + 8))) //page 0xD0 - 0xD7
			{
				// [Linus] DSP相關，後續再加
//				if(TablePwd)
//				{
//						dsp_page = LOWER_MEMORY.PAGE - 0xD0;
//						memcpy(&trx_config_buf,&DSP_HOST_TRX_CONFIG[dsp_page],sizeof(DSP_TRX_CONFIG_MAP));
//
//						over_Roll_Check_and_Write((uint8_t*)&DSP_HOST_TRX_CONFIG[dsp_page]);
//						WriteFlash = COMMON_FLASH;				//Update the new setting into memeory map
//						DestAddr = (uint32_t)&DSP_HOST_TRX_DEFAULTS[dsp_page];
//						SourceAddr = TableAddr;
//						if(ucAddr<0xD0)// RX CONFIG
//						{
//							if((trx_config_buf.rx.vga						!= DSP_HOST_TRX_CONFIG[dsp_page].rx.vga							)||
//							(trx_config_buf.rx.media_type					!= DSP_HOST_TRX_CONFIG[dsp_page].rx.media_type					)||
//							(trx_config_buf.rx.peaking_filter_value			!= DSP_HOST_TRX_CONFIG[dsp_page].rx.peaking_filter_value		)||
//							(trx_config_buf.rx.eq2_eq2_on					!= DSP_HOST_TRX_CONFIG[dsp_page].rx.eq2_eq2_on					)||
//							(trx_config_buf.rx.eq2_dsp_eq2_adapt_off		!= DSP_HOST_TRX_CONFIG[dsp_page].rx.eq2_dsp_eq2_adapt_off		)||
//							(trx_config_buf.rx.eq2_dsp_eq2_type				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.eq2_dsp_eq2_type			)||
//							(trx_config_buf.rx.dsp_graycode					!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_graycode				)||
//							(trx_config_buf.rx.dsp_dc_wander_mu				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_dc_wander_mu			)||
//							(trx_config_buf.rx.dsp_gain_boost				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_gain_boost				)||
//							(trx_config_buf.rx.dsp_los_th_idx				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_los_th_idx				)||
//							(trx_config_buf.rx.dsp_inlos_th_idx				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_inlos_th_idx			)||
//							(trx_config_buf.rx.dsp_outlos_th_idx			!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_outlos_th_idx			)||
//							(trx_config_buf.rx.dsp_elos_ignore				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_elos_ignore				)||
//							(trx_config_buf.rx.dsp_oplos_ignore				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_oplos_ignore			)||
//							(trx_config_buf.rx.dsp_eq_tap_sel				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_eq_tap_sel				)||
//							(trx_config_buf.rx.dsp_ffe_slicer_multiplier	!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_ffe_slicer_multiplier	)||
//							(trx_config_buf.rx.dsp_kpkf_kp_tracking			!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_tracking		)||
//							(trx_config_buf.rx.dsp_kpkf_kf_tracking			!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kf_tracking		)||
//							(trx_config_buf.rx.dsp_kpkf_kp					!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp					)||
//							(trx_config_buf.rx.dsp_kpkf_kf					!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kf					)||
//							(trx_config_buf.rx.dsp_kpkf_kp_hlf_stp			!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_hlf_stp			)||
//							(trx_config_buf.rx.dsp_kpkf_kp_tracking_hlf_stp	!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_tracking_hlf_stp)||
//							(trx_config_buf.rx.dsp_rx_bw_value				!= DSP_HOST_TRX_CONFIG[dsp_page].rx.dsp_rx_bw_value		))
//							{
//								I2C_S_FLAG.Dx_DSP_HOST_TRX_CONFIG.RX |= 0x01 <<(LOWER_MEMORY.PAGE-0xD0);
//							}
//
//						}
//						else//TX CONFIG
//						{
//							if((trx_config_buf.tx.dsp_graycode 		!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_graycode) ||
//							(trx_config_buf.tx.dsp_high_swing 		!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_high_swing) ||
//							(trx_config_buf.tx.dsp_level_shift[0] 	!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_level_shift[0]) ||
//							(trx_config_buf.tx.dsp_level_shift[1] 	!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_level_shift[1]) ||
//							(trx_config_buf.tx.dsp_level_shift[2] 	!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_level_shift[2]) ||
//							(trx_config_buf.tx.dsp_level_shift[3] 	!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_level_shift[3]) ||
//							(trx_config_buf.tx.dsp_precode 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_precode) ||
//							(trx_config_buf.tx.dsp_skewp 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.dsp_skewp) ||
//							(trx_config_buf.tx.fir_numb_of_taps 	!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_numb_of_taps) ||
//							(trx_config_buf.tx.fir_tap[0]			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[0]) ||
//							(trx_config_buf.tx.fir_tap[1] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[1]) ||
//							(trx_config_buf.tx.fir_tap[2] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[2]) ||
//							(trx_config_buf.tx.fir_tap[3] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[3]) ||
//							(trx_config_buf.tx.fir_tap[4] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[4]) ||
//							(trx_config_buf.tx.fir_tap[5] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[5]) ||
//							(trx_config_buf.tx.fir_tap[6] 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.fir_tap[6]) ||
//							(trx_config_buf.tx.symbol_swap 			!= DSP_HOST_TRX_CONFIG[dsp_page].tx.symbol_swap))
//							{
//								I2C_S_FLAG.Dx_DSP_HOST_TRX_CONFIG.TX |= 0x01 <<(LOWER_MEMORY.PAGE-0xD0);
//							}
//						}
//				}
//				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			else if((DSP_MEDIA_TRX_Page <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE < (DSP_MEDIA_TRX_Page + 8))) //page 0xD8 - 0xDF
			{
//				if(TablePwd)
//				{
//						dsp_page = LOWER_MEMORY.PAGE - 0xD8;
//						memcpy(&trx_config_buf,&DSP_LINE_TRX_CONFIG[dsp_page],sizeof(DSP_TRX_CONFIG_MAP));
//						over_Roll_Check_and_Write((uint8_t*)&DSP_LINE_TRX_CONFIG[dsp_page]);
//						WriteFlash = COMMON_FLASH;					//Update the new setting into memeory map
//						DestAddr = (uint32_t)&DSP_LINE_TRX_DEFAULTS[dsp_page];
//						SourceAddr = TableAddr;
//						if(ucAddr<0xD0)// RX CONFIG
//						{
//							if((trx_config_buf.rx.vga						!= DSP_LINE_TRX_CONFIG[dsp_page].rx.vga							)||
//							(trx_config_buf.rx.media_type					!= DSP_LINE_TRX_CONFIG[dsp_page].rx.media_type					)||
//							(trx_config_buf.rx.peaking_filter_value			!= DSP_LINE_TRX_CONFIG[dsp_page].rx.peaking_filter_value		)||
//							(trx_config_buf.rx.eq2_eq2_on					!= DSP_LINE_TRX_CONFIG[dsp_page].rx.eq2_eq2_on					)||
//							(trx_config_buf.rx.eq2_dsp_eq2_adapt_off		!= DSP_LINE_TRX_CONFIG[dsp_page].rx.eq2_dsp_eq2_adapt_off		)||
//							(trx_config_buf.rx.eq2_dsp_eq2_type				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.eq2_dsp_eq2_type			)||
//							(trx_config_buf.rx.dsp_graycode					!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_graycode				)||
//							(trx_config_buf.rx.dsp_dc_wander_mu				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_dc_wander_mu			)||
//							(trx_config_buf.rx.dsp_gain_boost				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_gain_boost				)||
//							(trx_config_buf.rx.dsp_los_th_idx				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_los_th_idx				)||
//							(trx_config_buf.rx.dsp_inlos_th_idx				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_inlos_th_idx			)||
//							(trx_config_buf.rx.dsp_outlos_th_idx			!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_outlos_th_idx			)||
//							(trx_config_buf.rx.dsp_elos_ignore				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_elos_ignore				)||
//							(trx_config_buf.rx.dsp_oplos_ignore				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_oplos_ignore			)||
//							(trx_config_buf.rx.dsp_eq_tap_sel				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_eq_tap_sel				)||
//							(trx_config_buf.rx.dsp_ffe_slicer_multiplier	!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_ffe_slicer_multiplier	)||
//							(trx_config_buf.rx.dsp_kpkf_kp_tracking			!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_tracking		)||
//							(trx_config_buf.rx.dsp_kpkf_kf_tracking			!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kf_tracking		)||
//							(trx_config_buf.rx.dsp_kpkf_kp					!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp					)||
//							(trx_config_buf.rx.dsp_kpkf_kf					!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kf					)||
//							(trx_config_buf.rx.dsp_kpkf_kp_hlf_stp			!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_hlf_stp			)||
//							(trx_config_buf.rx.dsp_kpkf_kp_tracking_hlf_stp	!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_kpkf_kp_tracking_hlf_stp)||
//							(trx_config_buf.rx.dsp_rx_bw_value				!= DSP_LINE_TRX_CONFIG[dsp_page].rx.dsp_rx_bw_value			))
//							{
//								I2C_S_FLAG.Dx_DSP_LINE_TRX_CONFIG.RX |= 0x01 <<(LOWER_MEMORY.PAGE-0xD8);
//							}
//						}
//						else//TX CONFIG
//						{
//							if((trx_config_buf.tx.dsp_graycode 			!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_graycode) ||
//							(trx_config_buf.tx.dsp_high_swing 			!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_high_swing) ||
//							(trx_config_buf.tx.dsp_level_shift[0] 		!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_level_shift[0]) ||
//							(trx_config_buf.tx.dsp_level_shift[1] 		!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_level_shift[1]) ||
//							(trx_config_buf.tx.dsp_level_shift[2] 		!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_level_shift[2]) ||
//							(trx_config_buf.tx.dsp_level_shift[3] 		!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_level_shift[3]) ||
//							(trx_config_buf.tx.dsp_precode 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_precode) ||
//							(trx_config_buf.tx.dsp_skewp 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.dsp_skewp) ||
//							(trx_config_buf.tx.fir_numb_of_taps 		!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_numb_of_taps) ||
//							(trx_config_buf.tx.fir_tap[0]				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[0]) ||
//							(trx_config_buf.tx.fir_tap[1] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[1]) ||
//							(trx_config_buf.tx.fir_tap[2] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[2]) ||
//							(trx_config_buf.tx.fir_tap[3] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[3]) ||
//							(trx_config_buf.tx.fir_tap[4] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[4]) ||
//							(trx_config_buf.tx.fir_tap[5] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[5]) ||
//							(trx_config_buf.tx.fir_tap[6] 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.fir_tap[6]) ||
//							(trx_config_buf.tx.symbol_swap 				!= DSP_LINE_TRX_CONFIG[dsp_page].tx.symbol_swap))
//							{
//								I2C_S_FLAG.Dx_DSP_LINE_TRX_CONFIG.TX |= 0x01 <<(LOWER_MEMORY.PAGE-0xD8);
//							}
//						}
//				}
//				I2C_S_FLAG.EXECUTE.CMD_IS.DSP = 1;
			}
			/*************************** BRCM DSP End *********************************/
			else if(LOWER_MEMORY.PAGE == TXEQ_LUT_Page)	//Page BEh
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&TXEQ_LUT_DEFAULT[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if((BIAS1_Page <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE < (BIAS1_Page + 8))) //Table - Bias LUT //Page C0h - C7h
			{
				if(TablePwd)
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&BIAS[LOWER_MEMORY.PAGE - BIAS1_Page][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if((MOD1_Page <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE < (MOD1_Page + 8))) //Table - Mod LUT //Page C8h - CFh
			{
				if(TablePwd)
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&MOD[LOWER_MEMORY.PAGE - MOD1_Page][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == CTLE_TXEQ_Page)	//Page E0h
			{
				if(TablePwd)
				{
					dataEnd = ucAddr + ucCount;
					if(dataEnd > 256)
						dataEnd = 256;
					dataSize = dataEnd - ucAddr;

					//copy I2C receiver data to SRAM_CTLE array
					memcpy((uint8_t*)&TxEq_Page + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);//v1.14 fix bug for missing index, add offset "ucAddr & 0x7F"
					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)TX_EQ_DEFAULTS;
					SourceAddr = (uint8_t*)&TxEq_Page;

				}
			}
			else if(LOWER_MEMORY.PAGE == CTLE_RXPRE_Page)	//Page E1h
			{
				if(TablePwd)
				{
					dataEnd = ucAddr + ucCount;
					if(dataEnd > 256)
						dataEnd = 256;
					dataSize = dataEnd - ucAddr;


					//copy I2C receiver data to SRAM_CTLE array
					memcpy((uint8_t*)&RxPre_Page + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);//v1.14 fix bug for missing index, add offset "ucAddr & 0x7F"
					WriteFlash = COMMON_FLASH;
					//SourceAddr = TableAddr;
					DestAddr = (uint32_t)RX_PRE_DEFAULTS;
					SourceAddr = (uint8_t*)&RxPre_Page;
				}
			}
			else if(LOWER_MEMORY.PAGE == DEBUG_Page)	//page 0xE2
			{
				if(TablePwd)
				{
					//Set to Manual mode
					if(ucAddr == 0xAD && ucCount == 1)
					{
						DEBUG_MEMORY.Manual = i2c_rx_buffer[0];
						if(DEBUG_MEMORY.Manual & BIT0)
						{
							//CMIS4.0_190517, Change Now_State Polarity
							SW_Flag.Set_Manual_mode = 1;
							DEBUG_MEMORY.Now_State &= 0xF0;        //Clear State but remain the flag
							DEBUG_MEMORY.Now_State |= MANUAL;      //Change to Manual Mode
						}
						else
						{
							if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY)
							{
								//CMIS4.0_190517, Change Now_State Polarity
								DEBUG_MEMORY.Now_State &= 0xF0;        //Clear State but remain the flag
								DEBUG_MEMORY.Now_State |= MODULE_READY;
							}
							else
							{
								DEBUG_MEMORY.Now_State &= 0xF0;        //Clear State but remain the flag
								DEBUG_MEMORY.Now_State |= MODULE_LP;
							}
						}
					}

					if(ucAddr == 0xAE && ucCount == 1)
					{
						DEBUG_MEMORY.I2C_disable = i2c_rx_buffer[0];
					}

					if(ucAddr == 0xAA && ucCount == 1)
					{
						DEBUG_MEMORY.PinControl[0] = i2c_rx_buffer[0];
						// [Linus] IO相關，後續再加
//						HAL_GPIO_WritePin(REFDIV2_GPIO_Port, 		REFDIV2_Pin,		SET_IO_LEVEL_0(REFDIV2_CHECK)		);
//						HAL_GPIO_WritePin(P3V3_DC_EN_GPIO_Port, 	P3V3_DC_EN_Pin, 	SET_IO_LEVEL_0(P3V3_DC_EN_CHECK)	);
//						HAL_GPIO_WritePin(P3V63_LDD_EN_GPIO_Port, 	P3V63_LDD_EN_Pin,	SET_IO_LEVEL_0(P3V63_LDD_EN_CHECK)	);
//						HAL_GPIO_WritePin(ISL91212_EN_GPIO_Port, 	ISL91212_EN_Pin, 	SET_IO_LEVEL_0(ISL91212_EN_CHECK)	);
//						HAL_GPIO_WritePin(Crystal_EN_GPIO_Port, 	Crystal_EN_Pin, 	SET_IO_LEVEL_0(Crystal_EN_CHECK)	);
//						HAL_GPIO_WritePin(LDD_TXDIS1_GPIO_Port, 	LDD_TXDIS1_Pin, 	SET_IO_LEVEL_0(LDD_TXDIS1_CHECK)	);
//						HAL_GPIO_WritePin(LDD_TXDIS2_GPIO_Port, 	LDD_TXDIS2_Pin, 	SET_IO_LEVEL_0(LDD_TXDIS2_CHECK)	);
//						HAL_GPIO_WritePin(DSP_MODSEL_GPIO_Port, 	DSP_MODSEL_Pin, 	SET_IO_LEVEL_0(DSP_MODSEL_CHECK)	);


						PowerPinRefresh();
					}
					else if(ucAddr == 0xAB && ucCount == 1)
					{
						DEBUG_MEMORY.PinControl[1] = i2c_rx_buffer[0];
						// [Linus] IO相關，後續再加
//						HAL_GPIO_WritePin(DSP_LPMode_GPIO_Port, 	DSP_LPMode_Pin, 	SET_IO_LEVEL_1(DSP_LPMode_CHECK)	);
//						HAL_GPIO_WritePin(DSP_RESET_GPIO_Port, 		DSP_RESET_Pin, 		SET_IO_LEVEL_1(DSP_RESET_CHECK)		);
//						HAL_GPIO_WritePin(DSP_Enable_GPIO_Port, 	DSP_Enable_Pin, 	SET_IO_LEVEL_1(DSP_Enable_CHECK)	);
//						HAL_GPIO_WritePin(TIA_LOS1_GPIO_Port, 		TIA_LOS1_Pin, 		SET_IO_LEVEL_1(TIA_LOS1_CHECK)		);
//						HAL_GPIO_WritePin(TIA_LOS2_GPIO_Port, 		TIA_LOS2_Pin, 		SET_IO_LEVEL_1(TIA_LOS2_CHECK)		);
//						HAL_GPIO_WritePin(FLASH_HOLD_GPIO_Port,		FLASH_HOLD_Pin, 	SET_IO_LEVEL_1(FLASH_HOLD_CHECK)	);
//						HAL_GPIO_WritePin(P1V8_LDD_EN_GPIO_Port, 	P1V8_LDD_EN_Pin, 	SET_IO_LEVEL_1(P1V8_LDD_EN_CHECK)	);
//						HAL_GPIO_WritePin(TIA_LPMODE_GPIO_Port, 	TIA_LPMODE_Pin, 	SET_IO_LEVEL_1(TIA_LPMODE_CHECK)	);


						PowerPinRefresh();
					}
					else if(ucAddr == 0xAC && ucCount == 1)
					{
						DEBUG_MEMORY.PinControl[2] = i2c_rx_buffer[0];
						// [Linus] IO相關，後續再加
//						HAL_GPIO_WritePin(INT_GPIO_Port		, INT_Pin			, SET_IO_LEVEL_2(INT_CHECK)		);
//						HAL_GPIO_WritePin(LPWn_GPIO_Port	, LPWn_Pin			, SET_IO_LEVEL_2(LPWn_CHECK)	);
//						/* PMIC Power Control */
//						PMIC_set_output_level(PMIC_P0V9_EN, 	P0V9_CHECK);
//						PMIC_set_output_level(PMIC_P0V75_EN, 	P0V75_CHECK);
//						PMIC_set_output_level(PMIC_P1V8_EN, 	P1V8_CHECK);

						PowerPinRefresh();
					}
				}
			}
			else if(LOWER_MEMORY.PAGE == CTLE_RXAMP_Page)	//Page E3h
			{
				if(TablePwd)
				{
					//copy I2C receiver data to SRAM_CTLE array
					memcpy((uint8_t*)&RxAmp_Page + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);//v1.14 fix bug for missing index, add offset "ucAddr & 0x7F"
					WriteFlash = COMMON_FLASH;
					//SourceAddr = TableAddr;
					DestAddr = (uint32_t)RX_AMP_DEFAULTS;
					SourceAddr = (uint8_t*)&RxAmp_Page;

				}
			}
			else if(LOWER_MEMORY.PAGE == CALIB_GB_Page)	//I2C Write : page 0xE4
			{
				if(TablePwd)
				{
					memcpy((uint8_t*)&CALIB_GB + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);

					if((ucAddr >= 0xD4) && ((ucAddr + ucCount) <= 0xDC))
						SW_Flag.PMIC_Voltage_Change_Flag = 1;

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)CALIBRATIN_GLOBAL_DEFAULTS;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == CTLE_RXPOST_Page)	//Page E5h
			{
				if(TablePwd)
				{
					dataEnd = ucAddr + ucCount;
					if(dataEnd > 256)
						dataEnd = 256;
					dataSize = dataEnd - ucAddr;

					//copy I2C receiver data to SRAM_CTLE array
					memcpy((uint8_t*)&RxPost_Page + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);//v1.14 fix bug for missing index, add offset "ucAddr & 0x7F"
					WriteFlash = COMMON_FLASH;
					//SourceAddr = TableAddr;
					DestAddr = (uint32_t)RX_POST_DEFAULTS;
					SourceAddr = (uint8_t*)&RxPost_Page;

				}
			}
			else if(LOWER_MEMORY.PAGE == CALIB_CH_Page)	//I2C Write : page 0xE6
			{
				if(TablePwd)
				{
					memcpy((uint8_t*)&CALIB_CH + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)CALIBRATIN_CHANNEL_DEFAULTS;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == (CALIB_CH_Page + 1)) //Table - CALIBRATION TxP //Page E7h
			{
				if(TablePwd)
				{
					memcpy((uint8_t*)&CALIB_TXP + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)CALIBRATIN_TXP_DEFAULTS;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == SRAM_Default_Page)	//page 0xE8h
			{
				if(TablePwd)
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)SRAM_PAGE_DEFAULTS;
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == DSP_LTX_MAIN_LUT)	//Page E9h
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&DSP_LTX_MAIN_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == DSP_LTX_PRE_LUT)	//Page EAh
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&DSP_LTX_PRE_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == DSP_LTX_POST_LUT)	//Page EBh
			{
				if(TablePwd && (LOWER_MEMORY.Bank_Select < CHANNEL_NUM))
				{
					memcpy(&UPPER_MEMORY[ucAddr & 0x7F], &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)&DSP_LTX_POST_LUT_DEFAULTS[LOWER_MEMORY.Bank_Select][0];
					SourceAddr = UPPER_MEMORY;
				}
			}
			else if(LOWER_MEMORY.PAGE == Password_Page)	//page 0xF4
			{
				if(TablePwd)
				{
					memcpy((uint8_t *)&PASSWORD_PAGE + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);
					PASSWORD_PAGE.checkSum = CheckSumArithmatic_8t(&PASSWORD_PAGE.PWD_EN, &PASSWORD_PAGE.hostAccessArea);

					//Check Passwords
					CheckPassword();

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)PASSWORD_PAGE_FACTORY_SETTING;
					SourceAddr = TableAddr;
				}
			}
			else if(LOWER_MEMORY.PAGE == inner_INFO_page)	//page 0xFA	//v00.13 add
			{
				if(TablePwd)
				{

					memcpy((uint8_t*)inner_INFO_Backup + (ucAddr & 0x7F), &i2c_rx_buffer[0], ucCount);

					WriteFlash = COMMON_FLASH;
					DestAddr = (uint32_t)FLASH_INNER_INFO_DEFAULT;
					SourceAddr = TableAddr;
				}
			}
		}
	}


	//Page 00/01/02/03 back-up
	if(WriteFlash == PAGE00_TO_PAGE02)
	{
		UpdateFlashWithBackup(PAGE00_TO_PAGE02);
	}
	else if(WriteFlash == PAGE03)
	{
		UpdateFlashWithBackup(PAGE03);
	}
	else if(WriteFlash == COMMON_FLASH)
	{
		mcu_flash_write((uint32_t)DestAddr, SourceAddr, 128);
	}

}











//////////////////////////////////
//  I2C slave interrupt function//
//////////////////////////////////
static void I2C_S_COUNT_RESET(void)
{
	firstByte = 1;
	rx_count = 0;
	rx_buffer_address = 0;
}

static void I2C_S_rx_complete(struct __I2C_HandleTypeDef *hi2c)
{

	if(firstByte)
	{
		*(i2c_rx_buffer + rx_count) = (uint8_t)hi2c->Instance->RXDR;
		firstByte = 0;
		mem_address = i2c_rx_buffer[0];

		if(mem_address < 0x80)//v00.25 add, for current read rollover.
		{
			SW_Flag.i2c_lower_mark = 1;
		}
		else
		{
			SW_Flag.i2c_lower_mark = 0;
		}

	}
	else
	{
		/* Read byte from master and put in buffer. */
		*(i2c_rx_buffer + rx_buffer_address) = (uint8_t)hi2c->Instance->RXDR;
		rx_buffer_address++;//For counting array index and avoid over array size.
		rx_count++;//For counting total byte.

	}

}

static void I2C_S_tx_complete(struct __I2C_HandleTypeDef *hi2c)
{
	uint8_t rx_clr;
	uint16_t CDB_Copy_page = 0;

	/**************************New Added***********************************/
	//讀?�第一Byte
	if (!read_callback_flag)
	{
		//for change tx_buf
		if((mem_address < 0x80) || SW_Flag.i2c_lower_mark)
		{
			memcpy(i2c_tx_buffer,(uint8_t*)&LOWER_MEMORY,128);
		}
		else
		{
			//roll-over read data
			#if CDB_Function
				if((0xA0 <= LOWER_MEMORY.PAGE) && (LOWER_MEMORY.PAGE <= 0xAF))
				{
					CDB_Copy_page = (LOWER_MEMORY.PAGE - 0xA0) * 128;
					memcpy(i2c_tx_buffer,(uint8_t*)TableAddr, 2048 - CDB_Copy_page );//一次�???048个�???
					if(CDB_Copy_page != 0)
						memcpy(i2c_tx_buffer + (2048 - CDB_Copy_page), (uint8_t*)TableAddr - CDB_Copy_page, CDB_Copy_page);//?��?
				}
			#endif //CDB_Function
			#if DSP_FEC_Monitor
				else if( (LOWER_MEMORY.PAGE == 0xED) )
					{
						//v1.35 DSP_FEC Monitor , continuous read 2000 byte from 0x90 ~
						//so don't limit roll over
						memcpy(i2c_tx_buffer,(uint8_t*)TableAddr,2048 );
					}
			#endif // DSP_FEC_Monitor
			#if (CDB_Function | DSP_FEC_Monitor)
				else
					memcpy(i2c_tx_buffer,(uint8_t*)TableAddr,128);
			#endif //CDB_Function || DSP_FEC_Monitor

			#if ((!CDB_Function) && (!DSP_FEC_Monitor))
				memcpy(i2c_tx_buffer, (uint8_t*)TableAddr,128);
			#endif //#if ((!CDB_Function) && (!DSP_FEC_Monitor))
		}
		if ((rx_buffer_address == 0)||(rx_count == 0)) //for current read mode
		{
			current_read_flag = 1;//?�接读数??
		}
		//do this at the first time host reading
		start_address = mem_address;
		read_callback_flag = 1;

		//Eric revise 20211027
		clear_latched_flag = 0;//寫入A1?�那一次中?��?要�??�latch flag.

		//2022.09.14 Brian Update
	#if CMIS_TWO_BYTE_PROTECTION == 1
		if((LOWER_MEMORY.PAGE == 0x11) && (start_address > 0x7F))
		{
			//INTL_DASRT;
			////Record the same Page 11 value of single read
			memcpy((uint8_t*)&sync_Page11_Memory[0], (uint8_t*)&PAGE11_MEMORY.DATAPATH_STATE[0],128);
			//INTL_ASRT;
		}
	#endif
	}
	else
	{
		//Eric revise 20211027
		clear_latched_flag = 1;
	}

	//讀?�第2~N Byte
	if(start_address < 0x80)
	{
		/* Write byte from buffer to master */
		tx_por = (mem_address & 0x7F);//"& 0x7F" for reading roll over.

	}
	else if(LOWER_MEMORY.PAGE == 0x11)
	{
		/* Write byte from buffer to master */
	#if CMIS_TWO_BYTE_PROTECTION == 1
		tx_por = (mem_address & 0x7F);
		uint8_t transfer_addr = (mem_address & 0x7F);
		//Update memory data to prevent 2nd register of two byte DDMI

		switch(transfer_addr)
		{
			case 27:	//TxP 1, 2nd register, Byte 155
			case 29:	//TxP 2, 2nd register, Byte 157
			case 31:	//TxP 3, 2nd register, Byte 159
			case 33:	//TxP 4, 2nd register, Byte 161
			case 35:	//TxP 5, 2nd register, Byte 163
			case 37:	//TxP 6, 2nd register, Byte 165
			case 39:	//TxP 7, 2nd register, Byte 167
			case 41:	//TxP 8, 2nd register, Byte 169

			case 43:	//Bias 1, 2nd register, Byte 171
			case 45:	//Bias 2, 2nd register, Byte 173
			case 47:	//Bias 3, 2nd register, Byte 175
			case 49:	//Bias 4, 2nd register, Byte 177
			case 51:	//Bias 5, 2nd register, Byte 179
			case 53:	//Bias 6, 2nd register, Byte 181
			case 55:	//Bias 7, 2nd register, Byte 183
			case 57:	//Bias 8, 2nd register, Byte 185

			case 59:	//RxP 1, 2nd register, Byte 187
			case 61:	//RxP 2, 2nd register, Byte 189
			case 63:	//RxP 3, 2nd register, Byte 191
			case 65:	//RxP 4, 2nd register, Byte 193
			case 67:	//RxP 5, 2nd register, Byte 195
			case 69:	//RxP 6, 2nd register, Byte 197
			case 71:	//RxP 7, 2nd register, Byte 199
			case 73:	//RxP 8, 2nd register, Byte 201

			//only overwrite value when single read occurs, don't overwrite while sequence read
			if((U11h_TWO_Byte_Flag[transfer_addr] == 1) && (mem_address == start_address))
			{
				memcpy((uint8_t*)&i2c_tx_buffer[transfer_addr], (uint8_t*)&Dummy_Page11_Memory[transfer_addr], 1);
			}

			break;

			default:
			break;
		}
	#else
		/* Write byte from buffer to master */
		tx_por = (mem_address & 0x7F);//"& 0x7F" for reading roll over.
	#endif
	}
	else if( (LOWER_MEMORY.PAGE >= 0xA0) && (LOWER_MEMORY.PAGE <= 0xAF) )
	{
		//v1.16 CDB, for EPL Page 0xA0~0xAF
		//need auto paging, AF rollover back A0
		tx_por = (mem_address - 0x80) & 0x07FF;//Subtraction the add offset of the byte 128
	}
	else
	{
		/* Write byte from buffer to master */
		tx_por = (mem_address & 0x7F);//"& 0x7F" for reading roll over.
	}


	/*Decrement remaining buffer length */
	mem_address++;

	//資�??�出
	hi2c->Instance->TXDR =  *(i2c_tx_buffer + tx_por);

	//Eric revise 20211027
	if(clear_latched_flag)
	{
		//?�Host?�A1?��??��??�第一次中?��?不�?清除latch??
		//Host讀第�??�data?��???"mem_address" 已�?+1，�?以�??�latch要扣?��?
		if(start_address < 0x80)
		{
			/*	rollover bug 修正 20230202. Eric.
				tx_por = 0x01 => address = 0x00.
				tx_por = 0x02 => address = 0x01.
				......
				tx_por = 0x7f => address = 0x7E.
				tx_por = 0x00 => address = 0x7F. <= ?�為rollover?��?影響
			*/
			latch_address = (tx_por) ? (tx_por - 1) : 0x7F;
			ClearLowerFlags(latch_address , i2c_tx_buffer);
		}
		else
		{
			/*	rollover bug 修正 20230202. Eric.
				tx_por = 0x01 => address = 0x80.
				tx_por = 0x02 => address = 0x81.
				......
				tx_por = 0x7f => address = 0xFE.
				tx_por = 0x00 => address = 0xFF. <= ?�為rollover?��?影響
			*/
			latch_address = 0x80 + ((tx_por) ? (tx_por - 1) : 0x7F);
			switch(LOWER_MEMORY.PAGE)
			{
				case 0x11:
					ClearPage11Flags(latch_address, i2c_tx_buffer);
					break;
				case 0x14:
					ClearPage14Flags(latch_address, i2c_tx_buffer);
					break;
				case 0x2C:
					ClearPage2CFlags(latch_address, i2c_tx_buffer);
					break;
				default:
					break;
			}
		}
	}



	//clear the read command data in rx_buf and count
	for (rx_clr=0;rx_clr<(rx_count+1);rx_clr++)
	{
		i2c_rx_buffer[rx_clr]=0;
	}
	rx_buffer_address = 0;
	rx_count = 0;
	firstByte = 1;
	/************************************************************************/

}


static void I2C_S_stop_complete(struct __I2C_HandleTypeDef *hi2c)
{
	//Write Data to Memory
	// HOST write to MCU complete
	if(I2C_GET_DIR(hi2c) == I2C_DIRECTION_TRANSMIT)
	{
		//	1. ?�rx_count ??0x7F?? �?��?�Table
		//		?�到Stop後�?始判??
		//		從Host ?�到資�? (rx_count ?��?
		//	2. ?��?輸入 RPC 密碼�? ?�到4 Byte資�?�?��要�??? 6 Byte 資�?要傳�?寫入
		//	3. ?��??�況代�?Host 要寫?��??�到 MCU
		//		rx_count?��? �?�� Host 讀完�??? ?�NACK
		//		?�斷?�否讀走相?��? Flag
		if(rx_count)//"rx_count" will added 1 after each byte data write into mcu.
		{
			//Check for Table Select Write Operation
			if(mem_address == 0x7F)
			{
				if(rx_count == 1)
				{
#if CMIS_TWO_BYTE_PROTECTION == 1
					memset(U11h_TWO_Byte_Flag, 0, 128);
					memset(Dummy_Page11_Memory, 0, 128);
#endif
					//Upload Tables Select in the common memory
					if(ReadTables(i2c_rx_buffer[0]))
					{
						//if Table select not correct, return default page 00
						TableAddr = (uint8_t*)PAGE00_MEMORY;
						LOWER_MEMORY.PAGE = 0;
					}
					else
					{
						//else the value is valid, write it to A0h[0x7F]
						LOWER_MEMORY.PAGE = i2c_rx_buffer[0];
					}
				}

			}
			else
			{
				//?��??��? rx_count �?��Host 要寫??MCU ?��??�數??
				//Execute Write Operation if not table select write operation
				Write_To_Memory();
			}
		}
		rx_buffer_address = 0;
		rx_count = 0;//For i2c_rx_buffer index using, u8 size can avoid write over this array size.
		firstByte = 1;
	}
	else
	{
		// clear tx count
		if (current_read_flag)
		{
			mem_address--;
			current_read_flag = 0;
		}

	#if CMIS_TWO_BYTE_PROTECTION == 1
		if((LOWER_MEMORY.PAGE == 0x11) && (start_address > 0x7F))
		{
			uint8_t clear_length = 0;
			uint8_t stop_temp = mem_address & 0x7F;
			uint8_t start_temp = start_address & 0x7F;

			//Backup Memory, only backup the last addr
			switch(stop_temp)
			{
				case 27:	//TxP 1, 2nd register, Byte 155
				case 29:	//TxP 2, 2nd register, Byte 157
				case 31:	//TxP 3, 2nd register, Byte 159
				case 33:	//TxP 4, 2nd register, Byte 161
				case 35:	//TxP 5, 2nd register, Byte 163
				case 37:	//TxP 6, 2nd register, Byte 165
				case 39:	//TxP 7, 2nd register, Byte 167
				case 41:	//TxP 8, 2nd register, Byte 169

				case 43:	//Bias 1, 2nd register, Byte 171
				case 45:	//Bias 2, 2nd register, Byte 173
				case 47:	//Bias 3, 2nd register, Byte 175
				case 49:	//Bias 4, 2nd register, Byte 177
				case 51:	//Bias 5, 2nd register, Byte 179
				case 53:	//Bias 6, 2nd register, Byte 181
				case 55:	//Bias 7, 2nd register, Byte 183
				case 57:	//Bias 8, 2nd register, Byte 185

				case 59:	//RxP 1, 2nd register, Byte 187
				case 61:	//RxP 2, 2nd register, Byte 189
				case 63:	//RxP 3, 2nd register, Byte 191
				case 65:	//RxP 4, 2nd register, Byte 193
				case 67:	//RxP 5, 2nd register, Byte 195
				case 69:	//RxP 6, 2nd register, Byte 197
				case 71:	//RxP 7, 2nd register, Byte 199
				case 73:	//RxP 8, 2nd register, Byte 201
					U11h_TWO_Byte_Flag[stop_temp] = 1;
					//2022.09.14 Brian Update
					memcpy((uint8_t*)&Dummy_Page11_Memory[stop_temp], (uint8_t*)&sync_Page11_Memory[stop_temp], 1);
					//memcpy((uint8_t*)&Dummy_Page11_Memory[stop_temp], (uint8_t*)&PAGE11_MEMORY.DATAPATH_STATE[0] + stop_temp, 1);
					break;

				default:
					break;
			}

			//Update Flag State, clear all read range registers
			if(stop_temp < start_temp)
			{
				//Over flow case
				clear_length = 0x7F - start_temp + 1;
				//Clear "Start" -> "0x7F" (N~255)
				memset((uint8_t*)&U11h_TWO_Byte_Flag[start_temp], 0, clear_length);
				//Clear "0" -> "Stop" (128~N)
				if(stop_temp > 1)
				memset((uint8_t*)&U11h_TWO_Byte_Flag[0], 0, stop_temp - 1);
			}
			else
			{
				//normal case
				clear_length = stop_temp - start_temp;
				memset((uint8_t*)&U11h_TWO_Byte_Flag[start_temp], 0, clear_length);
			}

		}
	#endif
		tx_por = 0;
		read_callback_flag = 0;
		clear_latched_flag = 0;


	}
}

static HAL_StatusTypeDef I2C_Slave_ISR_OPT(struct __I2C_HandleTypeDef *hi2c, uint32_t ITFlags, uint32_t ITSources)
{
	// [Linus] I2C相關，根據實際應用修改，後續再加
	uint32_t tmpITFlags = ITFlags;
	uint8_t flag1, flag2;
	/* Process locked */
	__HAL_LOCK(hi2c);
	/* Check if Add is set */
	flag1 = I2C_CHECK_FLAG(tmpITFlags, I2C_FLAG_ADDR);
	flag2 = I2C_CHECK_IT_SOURCE(ITSources, I2C_IT_ADDRI);

	if ((flag1 != RESET) && (flag2 != RESET))
	{
		__HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_ADDR);
		I2C_S_COUNT_RESET();
	}
	flag1 = I2C_CHECK_FLAG(tmpITFlags, I2C_FLAG_AF);
	flag2 = I2C_CHECK_IT_SOURCE(ITSources, I2C_IT_NACKI);
	if ((flag1 != RESET) && (flag2 != RESET))
	{
		__HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_AF);
	}

	/* Check if STOPF is set */
	flag1 = I2C_CHECK_FLAG(tmpITFlags, I2C_FLAG_STOPF);
	flag2 = I2C_CHECK_IT_SOURCE(ITSources, I2C_IT_STOPI);
	if ((flag1 != RESET) && (flag2 != RESET))
	{
	/* Call I2C Slave complete process */
	  /* Clear STOP Flag */
	  __HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_STOPF);
	  hi2c->ListenCpltCallback(hi2c);
	  /* Flush TX register if not empty */
	  if (__HAL_I2C_GET_FLAG(hi2c, I2C_FLAG_TXE) == RESET)
	  {
		__HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_TXE);
	  }
	}

	flag1 = I2C_CHECK_FLAG(tmpITFlags, I2C_FLAG_TXIS);
	flag2 = I2C_CHECK_IT_SOURCE(ITSources, I2C_IT_TXI);
	if ((flag1 != RESET) && (flag1 != RESET))
	{
		hi2c->SlaveTxCpltCallback(hi2c);
	}

	flag1 = I2C_CHECK_FLAG(tmpITFlags, I2C_FLAG_RXNE);
	flag2 = I2C_CHECK_IT_SOURCE(ITSources, I2C_IT_RXI);
	if ((flag1 != RESET) && (flag2 != RESET))
	{
		//Receive data register not empty
		hi2c->SlaveRxCpltCallback(hi2c);
	}

  /* Process Unlocked */
  __HAL_UNLOCK(hi2c);

  return HAL_OK;
}

void I2C_slave_init(void)
{
	// [Linus] I2C相關，根據實際應用修改，後續再加
	struct __I2C_HandleTypeDef *hi2c_tmp = &hi2c1;

	HAL_I2C_RegisterCallback(hi2c_tmp, HAL_I2C_LISTEN_COMPLETE_CB_ID	,I2C_S_stop_complete);
	HAL_I2C_RegisterCallback(hi2c_tmp, HAL_I2C_SLAVE_TX_COMPLETE_CB_ID	,I2C_S_tx_complete);
	HAL_I2C_RegisterCallback(hi2c_tmp, HAL_I2C_SLAVE_RX_COMPLETE_CB_ID	,I2C_S_rx_complete);

    hi2c_tmp->State       = HAL_I2C_STATE_BUSY_TX;
    hi2c_tmp->Mode        = HAL_I2C_MODE_SLAVE;
    hi2c_tmp->ErrorCode   = HAL_I2C_ERROR_NONE;

    /* Enable Address Acknowledge */
    hi2c_tmp->Instance->CR2 &= ~I2C_CR2_NACK;

    /* Prepare transfer parameters */
    hi2c_tmp->pBuffPtr    = 0;
    hi2c_tmp->XferCount   = 0;
    hi2c_tmp->XferSize    = 0;
    hi2c_tmp->XferOptions = I2C_NO_OPTION_FRAME;
    hi2c_tmp->XferISR     = I2C_Slave_ISR_OPT;



	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_ERRI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_TCI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_STOPI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_NACKI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_ADDRI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_RXI);
	__HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_TXI);

}


