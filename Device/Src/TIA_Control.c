#include "TIA_Control.h"
#include "MAP_SRAM.h"

const char *TIA_ID_MATA_40764B = "MATA-40764B";
const char *TIA_ID_None = "None";

uint8_t TIA_CH_MAP[8] = {3, 2, 1, 0, 3, 2, 1, 0};

static void TIA_CH_INIT(uint8_t channel)
{
	uint8_t page_sel = 0x00;
	uint8_t die = (channel < 4) ? 1 : 0;
	uint8_t TIA_Slave = (channel < 4)? TIA1_Slave : TIA2_Slave;
	channel = channel & 0x03;

	switch(channel)
	{
		case 0:
			page_sel = TIA_PAGE_23;
			break;
		case 1:
			page_sel = TIA_PAGE_22;
			break;
		case 2:
			page_sel = TIA_PAGE_21;
			break;
		case 3:
			page_sel = TIA_PAGE_20;
			break;
		default : 
			return ;
	}
	
	LDD_TIA_I2C_M_W(TIA_Slave, TIA_PAGE_SEL	, page_sel);
	
	MACOM_I2C_M_RW(TIA_Slave, TIA_OUTPUT_EQUALIZER				, MACOM_TIA[die].SET_CHANNEL[channel].OUTPUT_EQUALIZER 		, 0xFD	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_REFERENCE_SWING				, MACOM_TIA[die].SET_CHANNEL[channel].REFERENCE_SWING		, 0x0F	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_HIGH_FREQ_EQ					, MACOM_TIA[die].SET_CHANNEL[channel].HIGH_FREQ_EQ			, 0x3F	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_TUNE_REF_SEL_REF_LOW			, MACOM_TIA[die].SET_CHANNEL[channel].TUNE_REF_SEL_REF_LOW  , 0x1F	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_LOS_THRESH_HYST				, MACOM_TIA[die].SET_CHANNEL[channel].LOS_THRESH_HYST		, 0xFC	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_LOS_THRESH					, MACOM_TIA[die].SET_CHANNEL[channel].LOS_THRESH			, 0x0F	);

	MACOM_I2C_M_RW(TIA_Slave, TIA_AGC_VALUE_LOWER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].AGC_VALUE_LOWER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_AGC_VALUE_UPPER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].AGC_VALUE_UPPER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_AGC_FILTER_0					, MACOM_TIA[die].SET_CHANNEL[channel].AGC_FILTER_0			, 0x01	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_AGC_AVERAGED_UP_DN			, MACOM_TIA[die].SET_CHANNEL[channel].AGC_AVERAGED_UP_DN	, 0x01	);

	MACOM_I2C_M_RW(TIA_Slave, TIA_DCD_VALUE_LOWER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].DCD_VALUE_LOWER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_DCD_VALUE_UPPER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].DCD_VALUE_UPPER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_DCD_FILTER_0					, MACOM_TIA[die].SET_CHANNEL[channel].DCD_FILTER_0			, 0x01	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_DCD_AVERAGED_UP_DN			, MACOM_TIA[die].SET_CHANNEL[channel].DCD_AVERAGED_UP_DN	, 0x01	);

	MACOM_I2C_M_RW(TIA_Slave, TIA_BIAS_VALUE_LOWER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].BIAS_VALUE_LOWER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_BIAS_VALUE_UPPER_BYTE			, MACOM_TIA[die].SET_CHANNEL[channel].BIAS_VALUE_UPPER_BYTE	, 0xFF	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_BIAS_FILTER_0					, MACOM_TIA[die].SET_CHANNEL[channel].BIAS_FILTER_0			, 0x01	);
	MACOM_I2C_M_RW(TIA_Slave, TIA_BIAS_AVERAGED_UP_DN			, MACOM_TIA[die].SET_CHANNEL[channel].BIAS_AVERAGED_UP_DN	, 0x01	);

	MACOM_I2C_M_RW(TIA_Slave, TIA_FILTER_LOCK_FREEZE			, MACOM_TIA[die].SET_CHANNEL[channel].FILTER_LOCK_FREEZE	, 0x32	);
}

void TIA_INIT(void)
{
	uint8_t channel = 0;

	/////////////////////////////CH1 ~ CH4////////////////////////////////
	//Page 00h Read
	LDD_TIA_I2C_M_W(TIA1_Slave, TIA_PAGE_SEL	, TIA_PAGE_00);
	LDD_TIA_I2C_M_R(TIA1_Slave, TIA_CHIPID		, &MACOM_TIA[0].CHIPID, 1);
	LDD_TIA_I2C_M_R(TIA1_Slave, TIA_REVID		, &MACOM_TIA[0].REVID, 1);
	
	if(MACOM_TIA[0].CHIPID == TIA_40764_ID)
	{
		memcpy(&IDENTIFY_PAGE[0x1C], TIA_ID_MATA_40764B, strlen(TIA_ID_MATA_40764B));
	}else{
		memcpy(&IDENTIFY_PAGE[0x1C], TIA_ID_None, strlen(TIA_ID_None));
	}
	
	//Page 00h Write
	LDD_TIA_I2C_M_W(TIA1_Slave, TIA_RESET		, 0xAA);//RESET before writing setting.
	delay_ms(10);

	for(channel = 0; channel < 4; channel++)
		TIA_CH_INIT(channel);

	/////////////////////////////CH5 ~ CH8////////////////////////////////
	//Page 00h Read
	LDD_TIA_I2C_M_W(TIA2_Slave, TIA_PAGE_SEL	, TIA_PAGE_00);
	LDD_TIA_I2C_M_R(TIA2_Slave, TIA_CHIPID		, &MACOM_TIA[1].CHIPID, 1);
	LDD_TIA_I2C_M_R(TIA2_Slave, TIA_REVID		, &MACOM_TIA[1].REVID	, 1);

	//Page 00h Write
	LDD_TIA_I2C_M_W(TIA2_Slave, TIA_RESET		, 0xAA);//RESET before writing setting.
	delay_ms(10);

	for(channel = 4; channel < 8; channel++)
		TIA_CH_INIT(channel);
	
}

void TIA_RSSI_switch_channel(uint8_t die, uint8_t ADC_CH_switch)
{
	uint8_t TIA_Slave = (die == 0)? TIA2_Slave : TIA1_Slave;
	
	MACOM_TIA[die].PIN_MODE &= 0xF1;
	MACOM_TIA[die].PIN_MODE |= ADC_CH_switch << 1;

	//Page 00h Read
	LDD_TIA_I2C_M_W(TIA_Slave, TIA_PAGE_SEL	, TIA_PAGE_00);
	MACOM_I2C_M_RW(TIA_Slave, TIA_PIN_MODE		, MACOM_TIA[die].PIN_MODE 	, 0xDE);
}

void TIA_read_All(uint8_t die)
{
//	uint8_t pagesel = MACOM_TIA[die].read_page;
//	uint8_t Addrsel = MACOM_TIA[die].data_addr;
	uint8_t data[128] = {0};
	uint8_t data2[128] = {0};
	uint8_t TIA_Slave = (die == 0)? TIA1_Slave : TIA2_Slave;
	
	
//	LDD_TIA_I2C_M_W(TIA_Slave, TIA_PAGE_SEL	, pagesel);
	for(uint8_t addr = 0; addr < 128; addr++)
	{
		LDD_TIA_I2C_M_R(TIA_Slave, addr			, &data[addr], 1);
		Read_Temp[0][addr] = data[addr];
	}
	
	for(uint8_t addr = 0; addr < 128; addr++)
	{
		LDD_TIA_I2C_M_R(TIA_Slave, addr + 128	, &data2[addr], 1);
		Read_Temp[1][addr] = data2[addr];
	}
//for direct read debug
//	if(MACOM_TIA[0].RSVD[9] == 1)
//	{
//		MACOM_I2C_M_RW(TIA_Slave, AGC_VALUE_LOWER_BYTE			, MACOM_TIA[0].SET_CHANNEL[0].Agc_Value_Lower_Byte	, 0xFF	);
//		MACOM_I2C_M_RW(TIA_Slave, AGC_VALUE_UPPER_BYTE			, MACOM_TIA[0].SET_CHANNEL[0].Agc_Value_Upper_Byte	, 0xFF	);
//	}
//
//	if(Addrsel >= 128)
//		MACOM_TIA[die].RSVD[0] = data2[Addrsel-128];
//	else
//		MACOM_TIA[die].RSVD[0] = data[Addrsel];

//	MACOM_TIA[die].RSVD[0] = data2[64]; //Agc_Value_Lower_Byte
//	MACOM_TIA[die].RSVD[1] = data2[65];	//Agc_Value_Upper_Byte
//	MACOM_TIA[die].RSVD[2] = data2[66];	//Agc_Filter_Enable
//	MACOM_TIA[die].RSVD[3] = data2[80];	//Dcd_Value_Lower_Byte
//	MACOM_TIA[die].RSVD[4] = data2[81];	//Dcd_Value_Upper_Byte
//	MACOM_TIA[die].RSVD[5] = data2[82];	//Dcd_Filter_Enable
//	MACOM_TIA[die].RSVD[6] = data2[96];	//Bias_Value_Lower_Byte
//	MACOM_TIA[die].RSVD[7] = data2[97];	//Bias_Value_Upper_Byte
//	MACOM_TIA[die].RSVD[8] = data2[98];	//Bias_Filter_Enable
//	MACOM_TIA[die].RSVD[9] = data2[98];	//Bias_Filter_Enable
}

READ_STATUS TIA_Direct_Control(uint8_t page, uint8_t address, uint8_t* data, uint8_t RW)
{
	uint8_t status = 0;
	uint8_t TIA_Slave = (LOWER_MEMORY.PAGE == 0xB4)? TIA1_Slave : TIA2_Slave;

	if((page!= TIA_PAGE_00) && (page!= TIA_PAGE_20) && (page!= TIA_PAGE_21) && (page!= TIA_PAGE_22) && (page!= TIA_PAGE_23) && (page!= 0x1F))
		return page_err;

	status = LDD_TIA_I2C_M_W(TIA_Slave, TIA_PAGE_SEL	, page);
	if(status)
		return read_fail;

	delay_us(50);

	if(RW == 0)//Write data
	{
		status = LDD_TIA_I2C_M_W(TIA_Slave, address	, *data);
	}
	else
	{
		status = LDD_TIA_I2C_M_R(TIA_Slave, address	, data, 1);
	}

	if(status)
		return read_fail;
	else
		return success;

}

