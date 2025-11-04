#include "All_Include.h"

_VDM_CONFIG Page20_23h_And_bank[4]		__attribute__((section(".PAGE20_23_MEMORY")));
_VDM_REAL_TIME Page24h_And_bank0		__attribute__((section(".PAGE24_MEMORY")));
_VDM_THRESHOLD Page28h_And_bank0		;
_VDM_THRESHOLD Page29h_And_bank0		;
_VDM_THRESHOLD Page2Ah_And_bank0		;
_VDM_THRESHOLD Page2Bh_And_bank0		;
_VDM_AW Page2Ch_And_bank0				__attribute__((section(".PAGE2C_MEMORY")));
_VDM_MASK Page2Dh_And_bank0				__attribute__((section(".PAGE2D_MEMORY")));
_VDM_CONTROL Page2Fh_And_bank0			__attribute__((section(".PAGE2F_MEMORY")));
//struct _vdm_value vdm_value;
//For Statistic item with freeze function
_VDM_FEC_Buffer VDM_FEC_Buffer;


#if VDM_Funtion

//page 0x20-23 Parameter implement define
/***************************************************************************************************
*Byte		Bits					Description
*MSB		7-4						Threshold ID.
*									parameter configuration.
*									Page 20h: (group 1) Threshold ID = 1 + value of this field.
*									Page 21h: (group 2): Threshold ID = 17 + value of this field
*									Page 22h: (group 3): Threshold ID = 33 + value of this field
*									Page 23h: (group 4): Threshold ID = 49 + value of this field
*
*			3-0						0: Lane 1 or data path starting on lane 1
*									1: Lane 2 or data path on lane 2
*									2: Lane 3 or data path on lane 3
*									3: Lane 4 or single-host-lane data path on lane 4
*									4: Lane 5 or single-host-lane data path on lane 5
*									5: Lane 6 or single-host-lane data path on lane 6
*									6: Lane 7 or single-host-lane data path on lane 7
*									7: Lane 8 or single-host-lane data path on lane 8
*									15: Module
*LSB:		Parameter type
******************************************************************************************/
const unsigned char group_1_defalut_value[] =
{
	//Threshold ID:1, Parameter type:MEDIA_SNR
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x00), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x01), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x02), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x03), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x04), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x05), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x06), MEDIA_SNR,
	(THRESHOLD_ID_MEDIA_SNR << 4 | 0x07), MEDIA_SNR,
	
	//Threshold ID:2, Parameter type:HOST_SNR
	(THRESHOLD_ID_HOST_SNR << 4 | 0x00), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x01), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x02), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x03), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x04), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x05), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x06), HOST_SNR,
	(THRESHOLD_ID_HOST_SNR << 4 | 0x07), HOST_SNR,

#if	LTP_EN
	//Threshold ID:3, Parameter type:MEDIA_LTP
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x00), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x01), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x02), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x03), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x04), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x05), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x06), MEDIA_LTP,
	(THRESHOLD_ID_MEDIA_LTP << 4 | 0x07), MEDIA_LTP,

	//Threshold ID:4, Parameter type:HOST_LTP
	(THRESHOLD_ID_HOST_LTP << 4 | 0x00), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x01), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x02), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x03), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x04), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x05), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x06), HOST_LTP,
	(THRESHOLD_ID_HOST_LTP << 4 | 0x07), HOST_LTP,
#endif

#if DSP_FEC_Monitor
	//FEC BER
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_MIN_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_MAX_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_AVE_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_CUR_BER,

	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x01), MEDIA_MIN_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x01), MEDIA_MAX_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x01), MEDIA_AVE_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x01), MEDIA_CUR_BER,
	
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x02), MEDIA_MIN_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x02), MEDIA_MAX_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x02), MEDIA_AVE_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x02), MEDIA_CUR_BER,
	
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x03), MEDIA_MIN_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x03), MEDIA_MAX_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x03), MEDIA_AVE_BER,
	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x03), MEDIA_CUR_BER,

//	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_MIN_BER,
//	(THRESHOLD_ID_HOST_FEC_BER  << 4 | 0x00), HOST_MIN_BER ,
//	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_MAX_BER,
//	(THRESHOLD_ID_HOST_FEC_BER  << 4 | 0x00), HOST_MAX_BER ,
//	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_AVE_BER,
//	(THRESHOLD_ID_HOST_FEC_BER  << 4 | 0x00), HOST_AVE_BER ,
//	(THRESHOLD_ID_MEDIA_FEC_BER << 4 | 0x00), MEDIA_CUR_BER,
//	(THRESHOLD_ID_HOST_FEC_BER  << 4 | 0x00), HOST_CUR_BER ,
//	//FERC
//	(THRESHOLD_ID_MEDIA_FERC << 4 | 0x00), MEDIA_MIN_ERR_FRAMES,
//	(THRESHOLD_ID_HOST_FERC  << 4 | 0x00), HOST_MIN_ERR_FRAMES ,
//	(THRESHOLD_ID_MEDIA_FERC << 4 | 0x00), MEDIA_MAX_ERR_FRAMES,
//	(THRESHOLD_ID_HOST_FERC  << 4 | 0x00), HOST_MAX_ERR_FRAMES ,
//	(THRESHOLD_ID_MEDIA_FERC << 4 | 0x00), MEDIA_AVE_ERR_FRAMES,
//	(THRESHOLD_ID_HOST_FERC  << 4 | 0x00), HOST_AVE_ERR_FRAMES ,
//	(THRESHOLD_ID_MEDIA_FERC << 4 | 0x00), MEDIA_CUR_ERR_FRAMES,
//	(THRESHOLD_ID_HOST_FERC  << 4 | 0x00), HOST_CUR_ERR_FRAMES ,
#endif
};

void VDM_init(void)
{
	//page 0x20-23 Parameter clean
	memset((uint8_t*)&Page20_23h_And_bank, 0, sizeof(Page20_23h_And_bank));
	//page 0x20 Config Parameter 1-64
	memcpy((uint8_t*)&Page20_23h_And_bank, (uint8_t*)&group_1_defalut_value[0], 128);
	
	//page 0x24 Real-Time Value
	memset((uint8_t*)&Page24h_And_bank0, 0, sizeof(Page24h_And_bank0));
	memset((uint8_t*)&VDM_FEC_Buffer, 0, sizeof(VDM_FEC_Buffer));
	//page 0x25-0x27 empty
	

	//page 0x28 Threshold for Parameter
	memcpy((uint8_t*)&Page28h_And_bank0, &Flash_PAGE28_VDM_Threshold, 128);
	memcpy((uint8_t*)&Page29h_And_bank0, &Flash_PAGE29_VDM_Threshold, 128);
	memcpy((uint8_t*)&Page2Ah_And_bank0, &Flash_PAGE2A_VDM_Threshold, 128);
	memcpy((uint8_t*)&Page2Bh_And_bank0, &Flash_PAGE2B_VDM_Threshold, 128);
	

	
	//page 0x2C Alarm
	memset((uint8_t*)&Page2Ch_And_bank0, 0, sizeof(Page2Ch_And_bank0));
	//page 0x2D Mask
	memset((uint8_t*)&Page2Dh_And_bank0, VDM_Mask_default, sizeof(Page2Dh_And_bank0));
	
	//page 0x2E empty
	
	//page 0x2F Control Registers Summary
	memset((uint8_t*)&Page2Fh_And_bank0, 0, sizeof(Page2Fh_And_bank0));
	Page2Fh_And_bank0.Page_Support = 0;					//only Group 1
	Page2Fh_And_bank0.Fine_Interval_Length_MSB = 0x27;	//0x2710 = 10000*0.1ms
	Page2Fh_And_bank0.Fine_Interval_Length_LSB = 0x10;	//indicate 1000ms
	Page2Fh_And_bank0.Latch_Done_or_Clear = 0x00;		//indicate update finish

}
void VDM_AW(uint8_t update_count)
{	
	//Latch buffer, Used to update A/W; Parameter number; A/W Location in the byte
	uint8_t Latch/*, para_num, check_byte, para_AW*/;
	//Verify buffer for signed value
// 	int16_t verify_int;
	//Verify buffer for unsigned value
	uint16_t verify_uint, Flag_Set;
	//Channel index
	uint8_t chanel_index;
	//Threshold_ID
	uint8_t ID;
	//RT value Parameter offset
	uint8_t RT_Parameter_offset = 0;
	
	uint8_t datapath_allowed = 0;
	//Check Unsigned Parameters SNR

	//Clear A/W Flag Latch
	Latch = 0;
	Flag_Set = 0;
	//check_byte = 0;
	
	if( update_count & 0x03 )
	{
		
		//Media SNR=====================================================================================
		if(update_count & 0x01)
		{
			#if CMIS4_1
				ID = 0;
			#else
				ID = 1;//for Media SNR	//v11.25 revise for con-call meeting in 2019.12.06, decide this VDM threshold start from ID 1
			#endif
			RT_Parameter_offset = 0;
			Flag_Set = PARAMETER_1;
			datapath_allowed =(	ALLOW_DATA_PATH_DEACTIVATED	|
													ALLOW_DATA_PATH_Initialized |
													ALLOW_DATA_PATH_INIT				|
													ALLOW_DATA_PATH_DEINIT			|
													ALLOW_DATA_PATH_Tx_Turn_On	|
													ALLOW_DATA_PATH_Tx_Turn_Off	|
													ALLOW_DATA_PATH_ACTIVATED
													);
		}
		//Host SNR=====================================================================================
		else if(update_count & 0x02)
		{
			#if CMIS4_1
				ID = 1;
			#else
				ID = 2;//for Media SNR	//v11.25 revise for con-call meeting in 2019.12.06, decide this VDM threshold start from ID 1
			#endif

			RT_Parameter_offset = 8;
			Flag_Set = PARAMETER_2;
			datapath_allowed =(	ALLOW_DATA_PATH_Initialized |
								ALLOW_DATA_PATH_INIT		|
								ALLOW_DATA_PATH_Tx_Turn_On	|
								ALLOW_DATA_PATH_Tx_Turn_Off	|
								ALLOW_DATA_PATH_ACTIVATED
								);
		}
		else
			return;
		
		for(chanel_index=0;chanel_index<4;chanel_index++)//each chanel_index indicate 2 channel
		{
			Latch = 0;
			//check_byte = 0;
			
			verify_uint = _16bit_swap( Page24h_And_bank0.RT_Value[ (chanel_index << 1) + RT_Parameter_offset ] );
			//High Alarm
			if(verify_uint > (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][0]))
				Latch |= BIT0;
			//Low Alarm
			if(verify_uint < (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][1]))
				Latch |= BIT1;
			
			//High Warning
			if(verify_uint > (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][2]))
				Latch |= BIT2;
					
			//Low Warning
			if(verify_uint < (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][3]))
				Latch |= BIT3;
			
			verify_uint = _16bit_swap( Page24h_And_bank0.RT_Value[ (chanel_index << 1) + RT_Parameter_offset + 1 ] );
			//High Alarm
			if(verify_uint > (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][0]))
				Latch |= BIT4;
			//Low Alarm
			if(verify_uint < (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][1]))
				Latch |= BIT5;
		
			//High Warning
			if(verify_uint > (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][2]))
				Latch |= BIT6;
		
			//Low Warning
			if(verify_uint < (uint16_t)_16bit_swap(Page28h_And_bank0.VDM_TH[ID][3]))
				Latch |= BIT7;
			
			//for the flagging access can refer CDR_RX_LOL
			//CMIS4.1 ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
			Latch &= CheckVDMFlagAllowed((chanel_index << 1), datapath_allowed);

			//clean A/W value
			MSA_FLAG.Parm_AW[chanel_index + (RT_Parameter_offset >> 1)] = 0x00;
			//Copy to Latch buffer, and wait for Host read away old value to update
			MSA_FLAG.Parm_AW[chanel_index + (RT_Parameter_offset >> 1)] = Latch;
			//Page2Ch_And_bank0.VDM_Flag[chanel_index] = Latch;
	
			//If A/W Assert, set up INTL
			Check_VDM_Mask(MSA_FLAG.Parm_AW[chanel_index + (RT_Parameter_offset >> 1)],				//LatchValue , 
						   Flag_Set,									//set to MSA_FLAG.allLatchSum[3] for VDM
						   Page2Dh_And_bank0.VDM_Mask[chanel_index + (RT_Parameter_offset >> 1)]);	//mask value	   
		
			if (Latch != 0x00)
			{
				Page2Ch_And_bank0.VDM_Flag[chanel_index + (RT_Parameter_offset >> 1)] |= Latch;
				#if CMIS5_0
					LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage2Ch;
				#endif
			}
		}
	}
}


//Update INTL, Input: Check bytes, Parameter number, Mask address
void Check_VDM_Mask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue)
{
	uint8_t latch = LatchValue & (~maskValue);
	
	if(latch)
	{
		UpdateIntLStatus();
		
		//Set Error bit
		MSA_FLAG.allLatchSum[3] |= setBit;
		
		//Enable Global Interrupt
		__enable_irq();
	}
}

// [Linus] DSP¬ÛÃö¡A«áÄò¦A¥[
//void VDM_monitor_SNR_LTP(DSP_SIDE side)	//[Done]
//{
//	/*
//	input :
//	channel = DSP Channel
//	index_offset = page 0x24 Real_Time VDM area offset
//	*/
//	uint16_t snr_buf[8] = {0},ltp_buf[8] = {0};
//	uint8_t i;
//	uint8_t index_offset = (side == ALL_HOST_SIDE)? 8:0;
//	//1.SNR: API unit 0.001 ; msa unit 1/256 (256/1000 ~ 0.25)
//
//	DSP_GET_DIAG_CMIS_SNR_LTP(side);
//	for (i=0;i<CHANNEL_NUM;i++)
//	{
//		snr_buf[i] = _16bit_swap((uint16_t)(req_info.type.cmis_snr_ltp.param.lane_data[i].brcm_snr_value*256));
//		ltp_buf[i] = _16bit_swap((uint16_t)(req_info.type.cmis_snr_ltp.param.lane_data[i].cmis_ltp_value));
//		if ((side == ALL_MEDIA_SIDE) && (DSP_LANE_STATUS.line.cmis_lol & (0x01 << i)))
//		{
//			snr_buf[i] = 0;
//			ltp_buf[i] = 0;
//		}
//	}
//
//	__disable_irq();
//	memcpy(&Page24h_And_bank0.RT_Value[index_offset],&snr_buf[0],sizeof(snr_buf));		//SNR
//	memcpy(&Page24h_And_bank0.RT_Value[(index_offset+8)],&ltp_buf[0],sizeof(ltp_buf));	//LTP
//	__enable_irq();
//
//}

#if DSP_FEC_Monitor
static uint16_t VDM_FEC_MAX_MIN_COMPARE(uint16_t Pre_Value, uint16_t New_Value, compare_type type)
{
	uint16_t Compare_Value = _16bit_swap(Pre_Value);
	uint16_t Compare_Scale = (Compare_Value & 0xF100) >> 11;
	uint32_t Compare_Mantissa = Compare_Value & 0x07FF;
	
	uint16_t Update_Value = _16bit_swap(New_Value);
	uint16_t Update_Scale = (Update_Value & 0xF100) >> 11;
	uint32_t Update_Mantissa = Update_Value & 0x07FF;
	uint8_t exp_difference = 0;
	
	if(Update_Scale < Compare_Scale)//ï¿½ï¿½ï¿½Æ´ï¿½ï¿½ï¿½Pï¿½ï¿½ï¿½~ï¿½ï¿½ï¿?
	{
		exp_difference = Compare_Scale - Update_Scale;
		if(exp_difference > 4)
			exp_difference = 4;//F16ï¿½ï¿½ì©³ï¿½Ý³Ì¤j2047ï¿½Aï¿½Wï¿½L3ï¿½ï¿½ï¿½Nï¿½Hï¿½Wï¿½Nï¿½ï¿½ï¿½Î¦Aï¿½ï¿½ï¿½F

		for(uint8_t i = 0; i < exp_difference; i++)
		{
			Compare_Mantissa *= 10;
			Compare_Scale -= 1;
		}	
	}
	else if(Update_Scale > Compare_Scale)
	{
		exp_difference = Update_Scale - Compare_Scale;
		if(exp_difference > 4)
			exp_difference = 4;//F16ï¿½ï¿½ì©³ï¿½Ý³Ì¤j2047ï¿½Aï¿½Wï¿½L3ï¿½ï¿½ï¿½Nï¿½Hï¿½Wï¿½Nï¿½ï¿½ï¿½Î¦Aï¿½ï¿½ï¿½F

		for(uint8_t i = 0; i < exp_difference; i++)
		{
			Update_Mantissa *= 10;
			Update_Scale -= 1;
		}
	}

	if(type == MAX)
	{
		if( Update_Mantissa < Compare_Mantissa)//Compare Mantissa
		{
			return Pre_Value;
		}
		else
		{
			return New_Value;
		}
	}
	else//(type == MIN)
	{
// 		if(New_Value == 0)
// 			return Pre_Value;
		/*else*/ if(Update_Mantissa < Compare_Mantissa)//Compare Mantissa
			return New_Value;
		else if(Pre_Value == 0)
			return New_Value;
		else
			return Pre_Value;
	}
}


static void VDM_Freeze_Update(uint8_t ch)//Only for FEC & FERC now. Eric add 20220522
{
	uint8_t Freeze_request = (Page2Fh_And_bank0.Latch_Request & 0x80);
	
	uint8_t index = 8;

	Page24h_And_bank0.RT_Value[index + 3 + ch*4] = VDM_FEC_Buffer.Line_FEC[ch].Cur;//LRx Cur. BER

	
	if(!Freeze_request)
	{
		//LRx FEC
		Page24h_And_bank0.RT_Value[index + 0 + ch*4] = VDM_FEC_MAX_MIN_COMPARE(Page24h_And_bank0.RT_Value[index + 0 + ch*4], VDM_FEC_Buffer.Line_FEC[ch].Min, MIN);
		Page24h_And_bank0.RT_Value[index + 1 + ch*4] = VDM_FEC_MAX_MIN_COMPARE(Page24h_And_bank0.RT_Value[index + 1 + ch*4], VDM_FEC_Buffer.Line_FEC[ch].Max, MAX);
		Page24h_And_bank0.RT_Value[index + 2 + ch*4] = VDM_FEC_Buffer.Line_FEC[ch].Avg;

	}
}


void VDM_monitor_FEC(DSP_SIDE side)
{
	for(uint8_t ch = 0; ch < 4; ch++)
	{
		DSP_FEC_Query_Data(ch, side, &VDM_FEC_Buffer.Line_FEC[ch].Min);
		VDM_Freeze_Update(ch);
	}
}
#endif


void VDM_FLAG_CLEAN(void)
{
	memset(Page24h_And_bank0.RT_Value, 0, sizeof(Page24h_And_bank0.RT_Value));
	memset(&VDM_FEC_Buffer, 0, sizeof(VDM_FEC_Buffer));
	
	memset(MSA_FLAG.Parm_AW, 0, sizeof(MSA_FLAG.Parm_AW));
}

void VDM_Update(uint8_t update_count)	//[Done]
{	
// [Linus] DSP¬ÛÃö¡A«áÄò¦A¥[
//	uint8_t Latch_Request, channel;
//
//
//	//Verify Latch Request
//	Latch_Request = (SW_Flag.VDM_Latch & 0x01)?0x01:0x00;
//
//	//v00.06 revise to ASF4.0 TCC
//	if(CDB_TCC_Flag.F_VDM)
//	{
//		CDB_TCC_Flag.F_VDM = 0;
//		SW_Flag.pastTimer[2]++;
//	}
//
//	//If timer exceed update time(default 1s), and BER/SNR is enabled
//	if( (SW_Flag.pastTimer[2] >= 1) &&  update_count)
//	{
//		if(DEBUG_MEMORY.gateTimer[2] < 5)
//			DEBUG_MEMORY.gateTimer[2] ++;
//		//Delay about 5 seconds waiting for the signal stable
//		update_count &= (DEBUG_MEMORY.gateTimer[2] == 5)?0xFF:0x00;
//
//		SW_Flag.pastTimer[2] = 0;
//
//		//Get BER raw data from DSP
//		//VDM_PRBSCount(update_count);
//
//		//Verify Latch Request
//		update_count &= (Latch_Request)?0x00:0xFF;
//
//		//1. eSNR Media Input
//		//if(update_count & 0x01)
//		if(1)
//		{
//			//v00.17 fix bug, even if Freeze set 1, this current/mealtime monitor need keep update
//			//VDM_monitor_SNR_LTP(ALL_HOST_SIDE);
//			delay_ms(5);
//			VDM_monitor_SNR_LTP(ALL_MEDIA_SIDE);
//
//			//SW_Flag.VDM_1sec_done = 0x01;	//indicate this SNR has been update in this VDM
//			if( (PAGE14_MEMORY.DiagnosticsSelector == 0x06) && (DEBUG_MEMORY.chkPolling == 0x00) )
//			{
//				for(channel=0;channel<CHANNEL_NUM;channel++)
//				{
//					PAGE14_MEMORY.MediaSNR[channel] = _16bit_swap(Page24h_And_bank0.RT_Value[channel]);
//				}
//			}
//
//			if(update_count & 0x01)
//				VDM_AW(0x01);
//			if(update_count & 0x02)
//				VDM_AW(0x02);
//
//		}
//
//	}
//
//	//v00.10 add for link with CDB_PM, if VDM Latch clear, then also clear CDB_PM latch value if CDB_PM in linked mode
//	if(SW_Flag.VDM_Latch_clean_Done_for_CDB_PM_clear_all_Flag == 1)
//	{
//		SW_Flag.VDM_Latch_clean_Done_for_CDB_PM_clear_all_Flag = 0;
//		CDB_PM_all_item_init();
//	}
//
//
//
//	//v00.10 add
//	//response VDM Latch Flag (145)
//	if(SW_Flag.VDM_Latch_Modify)
//	{
//		SW_Flag.VDM_Latch_Modify = 0;
//		if(Page2Fh_And_bank0.Latch_Request & 0x80)
//		{
//			Page2Fh_And_bank0.Latch_Done_or_Clear |= BIT7;	//set bit 7 indicate latch finish
//		}
//		else //if((Page2Fh_And_bank0.Latch_Request & 0x80) == 0x00)
//		{
//			Page2Fh_And_bank0.Latch_Done_or_Clear |= BIT6;	//set bit 7=6 indicate latch Clear finish
//		}
//
//	}
}



#endif //VDM_Funtion

