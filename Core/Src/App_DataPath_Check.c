/*
 * App_DataPath_Check.c
 *
 * Created: 2021/7/23 下午 12:15:55
 *  Author: Eric_Lu
 */ 

#include "All_Include.h"


Application_Control_Set  App_Set[8] = {0};

/*********************************Associate with DSP function start****************************************/
/*****************AppSel Data Rate table*****************/
//按照APP定義速率照順序填
HOST_BAUD_RATE APP_Data_rate_check(uint8_t appCode) 
{
	uint8_t HostInterfaceID;
		
	if(appCode == 0) //Apsel = 0
	{
		return Unused;
	}
	else if(appCode > 8)//Application 9~15 is in Page01
	{
		HostInterfaceID = PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9].HostInterfaceID;
	}
	else //Apsel = 1~8, go to reference lower 0x56~75
	{
		HostInterfaceID = LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1].HostInterfaceID;
	}
	
	switch(HostInterfaceID)// 往下新增App對照速率
	{

		case 0x11://1x400G		
		case 0x0F://2x200G
		case 0x0D://4x100G
		case 0x0A://8x50G
			return _25G_PAM;

		case 0x0B://2x100G
		case 0x05://8x25G
			return _25G_NRZ;

		case 0x51://1x800G	//800G S C2M
		case 0x52://1x800G	//800G L C2M
		case 0x4F://2x400G	//400GAUI-4-S C2M
		case 0x50://2x400G	//400GAUI-4-L C2M
		case 0x4D://4x200G	//200GAUI-2-S C2M
		case 0x4E://4x200G	//200GAUI-2-L C2M
		case 0x4B://8x100G	//100GAUI-1-S C2M
		case 0x4C://8x100G	//100GAUI-1-L C2M
		case 0x32://2x400G(InfinBand)
			return _100G_PAM;
				
		default:
			return Unused;
	}
}

// [Linus] DSP相關，後續再加
//capi_function_mode_t Application_protocol_check(uint8_t appCode)
//{
//	uint8_t HostInterfaceID;
//
//	if(appCode == 0) //Apsel = 0
//	{
//		return CAPI_MODE_MAX;
//	}
//	else if(appCode > 8)//Application 9~15 is in Page01
//	{
//		HostInterfaceID = PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9].HostInterfaceID;
//	}
//	else //Apsel = 1~8, go to reference lower 0x56~75
//	{
//		HostInterfaceID = LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1].HostInterfaceID;
//	}
//
//
//
//	switch(HostInterfaceID)// ©¹¤U·s¼WApp¹ï·ÓDSP protocol. ¥ÎAPI¼´¹ïÀ³ªºDSP³]©w­È. For BRCM.
//	{
//		case 0x4F://400GAUI-4-S C2M (Annex 120G)
//		case 0x50://400GAUI-4-L C2M (Annex 120G)
//		case 0x32://2x400G(InfinBand)
//			return CAPI_MODE_400G;
//
//		case 0x4B://100GAUI-1-S C2M (Annex 120G)
//		case 0x4C://100GAUI-1-L C2M (Annex 120G)
//			return CAPI_MODE_100G;
//
//		case 0x4D://200GAUI-2-S C2M (Annex 120G)
//		case 0x4E://200GAUI-2-L C2M (Annex 120G)
//			return CAPI_MODE_200G; //App need check, 20211122
//
//		case 0x51://1x800G	//800G S C2M
//		case 0x52://1x800G	//800G L C2M
//			return CAPI_MODE_800G;
//
//		default:
//			return CAPI_MODE_MAX;
//	}
//}
/*********************************Associate with DSP function end****************************************/

uint8_t App_Error_Check(uint8_t channel)//Invalid Code
{
	uint8_t appCode, AppError = 0;
	App_Advertising *appAddress;
	
	
	//read the ApSel ID form P10h-145-152 via host/I2C set	//check Set 0 each lanes's ApSel Code
	appCode = App_Set[channel].APPSel;
	
	if(appCode == 0) //Apsel = 0
		return 0;
	else if(appCode > 8)//Application 9~15 is in Page01
		appAddress = &PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9];
	else //Apsel = 1~8, go to reference lower 0x56~75
		appAddress = &LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1];

	if(appAddress->HostInterfaceID == 0xFF)
	{
		AppError |= 0x01 << channel;
	}
			//Media Lane Count					//Host Lane Count					//First Lane assignment
	else if(!(appAddress->LaneCount & 0x0F) || !(appAddress->LaneCount & 0xF0) || !(appAddress->HostLaneAssignmentOptions) )
	{
		//App code's Lane Count,Host Lane Assignment
		AppError |= 0x01 << channel;
	}
			//Media Lane Count			   >  Host Lane Count
	else if((appAddress->LaneCount & 0x0F) > (appAddress->LaneCount >> 4))
	{
		//Media lanes greater than Host lanes
		AppError |= 0x01 << channel;
	}
			//Host Lane Count		     > 8 lane
	else if((appAddress->LaneCount >> 4) > 8)
	{
		//Host lanes > 8, In DD form factor, electrical port only have 8 lane.
		AppError |= 0x01 << channel;
	}
	
	return AppError;
}

uint8_t Invalid_Combo_Error_Check(uint8_t channel)
{
	uint8_t appCode, LaneError = 0, new_datapath = 0, lanes_location;
	uint8_t i;
	App_Advertising *appAddress;
		
	//read the ApSel ID form P10h-145-152 via host/I2C set	//check Set 0 each lanes's ApSel Code
	appCode = App_Set[channel].APPSel;	
	
	for(i = 0; i < App_Set[channel].Lane_Width; i++)
	{
		new_datapath |= ((0x01 << App_Set[channel].DataPath_Start) << i);
	}
	lanes_location = 0x01 << channel;
	
	if(appCode == 0) //Apsel = 0, do not check this lane
		return 0;
	else if(appCode > 8)//Application 9~15 is in Page01
		appAddress = &PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9];
	else //Apsel = 1~8, go to reference lower 0x56~75
		appAddress = &LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1];

	if(!(new_datapath & lanes_location))//確認該lane是否屬於新datapath
	{
		LaneError |= lanes_location;
	}
	else if (!((0x01<<(App_Set[channel].DataPath_Start) & (appAddress->HostLaneAssignmentOptions) & new_datapath)))
	{//確認該lane的起始位置是否正確
		LaneError |= lanes_location;
	}
	
	return LaneError;
}

uint8_t SI_Error_Check(uint8_t channel, uint8_t checkByte, uint8_t checkLane)//Invalid SI
{
	uint8_t SIerror = 0;
	SI_SETTING_MAP *set_buffer;

	set_buffer = &SET0_BUFFER2;
	
	//read the ApSel ID form P10h-145-152 via host/I2C set	//check Set 0 each lanes's ApSel Code
	
// 	if( ((set_buffer->ACTIVE_CONTROL[channel] & 0xF0) == 0) && ((PAGE11_MEMORY.ACTIVE_CONTROL[channel] & 0xF0)==0) )
// 	{
// 		//Ignore SI settings for Apsel 0
// 		return 0;			
// 	}
// 	else 
	//跟寧波討論,APP0也要能設定SI. 20221206 Eric
#if DSP_FFETAP_TP4_EN
	if(((set_buffer->RX_PRE_EQ[checkByte] >> checkLane) & 0x0F) >= 0x09)
#else
    if(((set_buffer->RX_PRE_EQ[checkByte] >> checkLane) & 0x0F) >= 0x08)//RxPre_Page.Implement) //Mxl C-1佔用空間，所以取消Implement.
#endif
	{
		//invalid SI
		//errorCode = INVALID_SI;
		SIerror |= (0x01 << channel);
	}
    else if(((set_buffer->RX_POST_EQ[checkByte] >> checkLane) & 0x0F) >= 0x08)//RxPost_Page.Implement)//Mxl C-0佔用空間，所以取消Implement.
	{
		//invalid SI
		//errorCode = INVALID_SI;
		SIerror |= (0x01 << channel);
	}
    else if(((set_buffer->RX_AMPLITUDE[checkByte] >> checkLane) & 0x0F) >= 0x04)
	{
		//invalid SI
		//errorCode = INVALID_SI;
		SIerror |= (0x01 << channel);
	}
		
	return SIerror;
}


uint8_t GetAppSelCount(uint8_t appCode)// appCode Change 191028
{
	uint8_t appSelCount;
	appCode >>= 4;
	//If appCode is 0, the lane is unused, return 1 lane
	if(appCode == 0)
		appSelCount = 1;
	else if(appCode > 8)//Application 9~15 is in Page01
		appSelCount = PAGE01_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 9].LaneCount >> 4;
	else
		appSelCount = LOWER_MEMORY.MODULE_HOST_INTERFACE_CODE[appCode - 1].LaneCount >> 4;
	
	if(appSelCount == 0)//Unsupport APP check per channel. 20221012 Eric Lu.
		appSelCount = 1;
	
	return appSelCount;
}







/**************************************ErrorCode Check Start**************************************/

uint16_t Apply_DPInit_CheckSetValid(uint8_t apply_Init)
{
	uint8_t lanes, check_channel, check_channel_bit;
	uint8_t datapath_count = 0; 
	uint8_t new_datapath_index = 0, active_datapath_index = 0;//Datapath index
	uint8_t newApp_group[CHANNEL_NUM] = {0}; //New APP datapath set & lanes count
	uint8_t activeApp_group[CHANNEL_NUM] = {0};//Active APP datapath set & datapath count
	uint8_t AppChange = 0, activeApp = 0;
	uint8_t checkLane, checkByte=0;
	uint8_t Weights_Sum = 0;
	uint8_t SIerror_bit = 0;
	uint8_t width_check = 1;
	uint16_t  acceptCh = 0;
	HOST_BAUD_RATE DataRate_check = Unused;

//	capi_function_mode_t DSP_protocol_mode = CAPI_MODE_MAX;	// [Linus] DSP相關，後續再加
	
#if CMIS5_0
	memcpy((uint8_t*)&SET0_BUFFER2, (uint8_t*)&SET0_BUFFER1, 29);
#endif	
	
 	memcpy(activeApp_group, SM_Reg.Dp_Group, 8);
/**************************************Sort Setting Start***************************************************/	
	for(lanes=0;lanes<CHANNEL_NUM;lanes++)
	{	
	#if CMIS5_0
		App_Set[lanes].APP_Control_Set	= SET0_BUFFER1.ACTIVE_CONTROL[lanes];
	#else
		if(SW_Flag.SET0_APPLY_FLAG)
			App_Set[lanes].APP_Control_Set = SET0_BUFFER1.ACTIVE_CONTROL[lanes];
		else
			App_Set[lanes].APP_Control_Set = SET0_BUFFER2.ACTIVE_CONTROL[lanes];
	#endif
		
		checkLane = (lanes & 0x01) << 2;	//shit bit number: 0 or 4
		checkByte = lanes >> 1;				//lane 1-2 save in first Byte / lane3-4 save in second Byte
		
		App_Set[lanes].APPSel					= ((App_Set[lanes].APP_Control_Set & 0xF0) >> 4);
		App_Set[lanes].DataPath_Start	= App_Set[lanes].APPSel ? ((App_Set[lanes].APP_Control_Set & 0x0F) >> 1) : lanes;
		App_Set[lanes].EC							= App_Set[lanes].APP_Control_Set & 0x01;
		App_Set[lanes].Lane_Width			= GetAppSelCount(App_Set[lanes].APP_Control_Set);
		App_Set[lanes].Lane_Weights		= (CHANNEL_NUM / App_Set[lanes].Lane_Width);
		App_Set[lanes].Data_Rate_Type	= APP_Data_rate_check(App_Set[lanes].APPSel);
		App_Set[lanes].ErrorCode			= NO_STATUS;
		App_Set[lanes].Active_Group		= 0;
		
		
		activeApp = PAGE11_MEMORY.ACTIVE_CONTROL[lanes];// Active Set ApSel Code from P11h

		if((activeApp & 0xFE) ^ (App_Set[lanes].APP_Control_Set & 0xFE))//if ActiveSet != Set0 (P11h != P10h)
		{
			//Check If Application Change or not
			AppChange |= 0x01 << lanes;
		}
		if (SI_Error_Check(lanes, checkByte, checkLane) && App_Set[lanes].EC)
		{
			SIerror_bit |= 0x01 << lanes;
			
		}
		
		
		
			
		//-----------------------------------------Check Active Group-------------------------------------------//
		//check channel in which active datapath group.
		if(!(activeApp_group[active_datapath_index] & (0x01 << lanes)))
		{
			active_datapath_index ++;
		}

		App_Set[lanes].Active_Group = activeApp_group[active_datapath_index];
		
	}
		//----------------------------------------Check Active Group---------------------------------------------//


		//------------------------------------------Error Start----------------------------------------//
	for(lanes=0;lanes<8;lanes++)
	{
		checkLane = (lanes & 0x01) << 2;	//shit bit number: 0 or 4
		checkByte = lanes >> 1;				//lane 1-2 save in first Byte / lane3-4 save in second Byte

		if(apply_Init & (0x01 << lanes))
		{
			if(App_Error_Check(lanes))//Invalid Code
			{
				App_Set[lanes].ErrorCode = INVALID_CODE;
			}
			else if(Invalid_Combo_Error_Check(lanes))//Invalid Combo
			{
				App_Set[lanes].ErrorCode = INVALID_COMBO;
			}
			else if(!(AppChange & App_Set[lanes].Active_Group & apply_Init) && (SIerror_bit & App_Set[lanes].Active_Group & apply_Init))
			{
				App_Set[lanes].ErrorCode = INVALID_SI;
			}
			else//Incomplete
			{
				App_Set[lanes].ErrorCode = INCOMPLETE_LANE_INFO;
			}
		}
		//------------------------------------------Error End----------------------------------------//
		
		//------------------------------------------Set APP Group Start----------------------------------------//
		if (lanes != 0)
		{	
			if (App_Set[lanes-1].Lane_Width == 1)
			{
				width_check = App_Set[lanes].Lane_Width -1;
				datapath_count++;
			}
			else if (lanes == App_Set[lanes].DataPath_Start)
			{
				width_check = App_Set[lanes].Lane_Width -1;
				datapath_count++;
			}
			else if (App_Set[lanes].ErrorCode == INVALID_COMBO || App_Set[lanes].ErrorCode == INVALID_CODE)
			{
				width_check = App_Set[lanes].Lane_Width -1;
				datapath_count++;
			}
			else if((App_Set[lanes].APP_Control_Set & 0xFE) != (App_Set[lanes - 1].APP_Control_Set & 0xFE))
			{
				width_check = App_Set[lanes].Lane_Width -1;
				datapath_count++;
			}
			else
			{
				if (!width_check)
				{
					width_check = App_Set[lanes].Lane_Width;
					datapath_count ++;
				}
				width_check -= 1;
			}
			
		}
		else
			width_check = App_Set[lanes].Lane_Width -1;
							
		newApp_group[datapath_count] |= (0x01 << lanes);
		//------------------------------------------Set APP Group End----------------------------------------//		
		
// #if CHECK_DATARATE_ALL_SAME	//DSP¬O§_¤ä´©¤£¦P³t²v²V¦X¨Ï¥Î
// 		
// 																//Appsel 0 ¤£¤ñ¸û
// 		if((App_Set[lanes].Data_Rate_Type != DataRate_check) && (App_Set[lanes].Data_Rate_Type != Unused))
// 		{//¦pªG¥þ³¡datapath³£©M­ì¥»³]©w¤£¤@¼Ë¡A¥H²Ä¤@­Ó¶}±Òªºdatapath³]©w¬°·Ç¡A¦³¤@­Ólane¤£¤@¼Ë´N­n¥þ³](INPHI)
// 			DataRate_checklane_new |= 0xFF;
// 		}
// 																	//Appsel 0 ¤£¤ñ¸û
// 		if((App_Set[lanes].Data_Rate_Type == SM_Reg.DSP_DataRate) || (App_Set[lanes].Data_Rate_Type == Unused))//½T»{¦³¨S¦³©M²{¦b³t²v³]©w¤@¼Ëªºdatapath
// 		{
// 			DataRate_checklane_active |= 0x01 << lanes;
// 		}
// 		if(lanes == 7)
// 		{
// 			if(DataRate_checklane_active)//©M²{¦b³t²v³]©w¤@¼Ëªºdatapath¤£³]UnknownError
// 			{
// 				UnknownError |= ~DataRate_checklane_active;
// 			}
// 			else//¦pªG¥þ³¡datapath³£©M­ì¥»³]©w¤£¤@¼Ë¡A¥H²Ä¤@­Ódatapath³]©w¬°·Ç
// 			{
// 				if(LaneError || AppError)
// 					UnknownError |= 0xFF;//¦pªG­n§ï³t²v¤@©w­n¥þ³¡Datapath³£¥¿½T
// 				else
// 					UnknownError |= DataRate_checklane_new;
// 			}
// 		}
// 		
// 		if(apply_Init != 0xFF)//¦pªG¤£¬O¥þ§ï­n½T»{³t²v¦³¨S¦³©M²{¦b³]©w¤@­P
// 		{																//Appdel 0 ¤£¤ñ¸û³t²v
// 			if((App_Set[lanes].Data_Rate_Type != SM_Reg.DSP_DataRate) && (App_Set[lanes].Data_Rate_Type != Unused))
// 			{
// 				UnknownError |= 0x01 << lanes;
// 			}
// 		}
// #endif

		
	}
/**************************************Sort Setting End***************************************************/
 	datapath_count++;
	
	lanes = 0;

/*********************************Check DataPath Group Start**********************************************/		
	for(new_datapath_index = 0; new_datapath_index < datapath_count; new_datapath_index++)
	{				
		Weights_Sum = 0;
				
		//DataPath ¥[Åv­pºâ¡A¦pªG¥[Á`¤£µ¥©ó8ªº­¿¼Æ¥Nªí³]©w¿ù»~
		for(check_channel = 0; check_channel < App_Set[lanes].Lane_Width; check_channel++)
		{
			check_channel_bit = 0x01 << (lanes + check_channel);
			checkLane = ((lanes + check_channel) & 0x01) << 2;	//¥ÑcheckLane ¨Ó¦sdatapathªº
			checkByte = (lanes + check_channel) >> 1;
			if(!(newApp_group[new_datapath_index] & check_channel_bit))
			{	//Data Path ³]©w¤£§¹¾ã
				break;
			}
			else if(App_Set[lanes + check_channel].ErrorCode != INCOMPLETE_LANE_INFO)
			{
				continue;
			}
				
				
			Weights_Sum += App_Set[lanes + check_channel].Lane_Weights;			
		}
		
		if((!(Weights_Sum & DataPath_Weight_check)) && Weights_Sum)
		{
			for(check_channel = 0; check_channel < App_Set[lanes].Lane_Width; check_channel++)
			{
				if (SIerror_bit & (0x01 << (lanes + check_channel)))
				{
					App_Set[lanes + check_channel].ErrorCode = INVALID_SI;
				}
				else if (newApp_group[new_datapath_index] & SIerror_bit)
				{
					continue;
				}
				else if(App_Set[lanes + check_channel].ErrorCode == INCOMPLETE_LANE_INFO)
				{
					App_Set[lanes + check_channel].ErrorCode = ACCEPTED;
// [Linus] DSP相關，後續再加
//					SM_Reg.DSP_Protocol[new_datapath_index] = Application_protocol_check(App_Set[lanes + check_channel].APPSel);
				}
			}
		}
		
		lanes += check_channel;
						
	}

/*********************************Check DataPath Group End**********************************************/
	lanes = 0;
/*********************************New Error Code Check Start *******************************************/
	for(lanes=0;lanes<8;lanes++)
	{	
		checkLane = (lanes & 0x01) << 2;	//¥ÑcheckLane ¨Ó¦sdatapathªº
		checkByte = lanes >> 1;
		if (App_Set[lanes].ErrorCode == NO_STATUS)
			continue;	
		ERRORCODE_BUFFER[checkByte] &= ~(0x0F << checkLane); //clear buffer
		ERRORCODE_BUFFER[checkByte] |= (App_Set[lanes].ErrorCode << checkLane); //Update Replies
		if(App_Set[lanes].ErrorCode == ACCEPTED)
		{
			acceptCh |= (0x0101 << lanes);
		}
		
	}

/*********************************New Error Code Check End*********************************************/	
		
/*********************************Copy to Active Control Set Start*********************************************/			
	//Update Available lanes with Unused lane Checking
	for(lanes=0;lanes<CHANNEL_NUM;lanes++)
	{
		//check if the lane is unused (Accepted channel ; Unused lanes)
		if( (acceptCh & (0x01<<lanes)) && (App_Set[lanes].APPSel == 0))
		{
			//Do not Accept Initial for unused lanes
			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] &= 0x00;
		#if CMIS5_0
			PAGE11_MEMORY.DPInitPendingLane |= (0x01 << lanes);
		#endif
			
		}
		else if(acceptCh & (0x01<<lanes))
		{
			//Update Application code for DataPath State Machine
			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] = App_Set[lanes].APP_Control_Set;
		#if CMIS5_0
			PAGE11_MEMORY.DPInitPendingLane |= (0x01 << lanes);
		#endif	
			
		}
		else if(AppChange & App_Set[lanes].Active_Group & apply_Init)
		{
			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] &= 0x01;
		#if CMIS5_0
			PAGE11_MEMORY.DPInitPendingLane |= (0x01 << lanes);
		#endif
			acceptCh |= 0x0100 << lanes;
		}
		
	}
	
/*********************************Copy to Active Control Set End*********************************************/
//	memset(&ERRORCODE_BUFFER[2], 0, 2);
	memcpy(PAGE11_MEMORY.CONFIG_ERROR, ERRORCODE_BUFFER, 4);

	
	return acceptCh;
}


uint8_t Apply_Immediate_CheckSetValid(uint8_t apply_Immediate)
{
	uint8_t lanes;
	
	uint8_t AppChange = 0, activeApp = 0;
	uint8_t checkLane, checkByte = 0;
	uint8_t activeApp_group[CHANNEL_NUM] = {0};
	HOST_BAUD_RATE DataRate_check = Unused;
	uint8_t acceptCh = 0;

	uint8_t SIerror = 0;
	uint8_t active_datapath_width = 0, active_datapath_start = 0;
	uint8_t check_channel = 0;
	
#if !CMIS5_0 //For CMIS 4.0
	uint8_t datapath_count = 0;
	uint8_t check_channel, check_channel_bit;
	uint8_t new_datapath_index = 0;//Datapath index
	uint8_t newApp_group[CHANNEL_NUM] = {0}, newApp_LanesCount = 0, max_app = 0; //New APP datapath set & lanes count
	uint8_t Weights_Sum = 0;
	uint8_t Check_inUse = 0, LaneError = 0, AppError = 0, UnknownError = 0;
	uint8_t PreState, ChState = 0;
//	e_plr_protocol_mode DSP_protocol_mode = PLR_MODE_PROT_END;
#endif
/*********************************************Parameter Definition************************************************
set_buffer		=> Set 0 Application Select Controls.
AppChange		=> Set 0 has different ApSel with Active Set. True = 1, False = 0.
Check_inUse		=> If the datapath not apply completely, Check_incomplete will set the all lanes of the active datapath to 1.
AppError		=> If the lane has Error of "INVALID_CODE" than AppError will be left shift 1.
LaneError		=> If the lane has Error of "INVALID_COMBO" than AppError will be left shift 1.
UnknownError	=> If the lane has Error of "UNKNOWN" than ApSelError will be left shift 1.
SIerror			=> If the lane has Error of "INVALID_SI" than SIerror will be left shift 1.
*****************************************************************************************************************/
#if CMIS5_0
	memcpy((uint8_t*)&SET0_BUFFER2, (uint8_t*)&SET0_BUFFER1, 29);
#endif	

	memcpy(activeApp_group, SM_Reg.Dp_Group, CHANNEL_NUM);
/**************************************Sort Setting Start***************************************************/
	for(lanes=0;lanes<CHANNEL_NUM;lanes++)
	{
	#if CMIS5_0
		App_Set[lanes].APP_Control_Set	= SET0_BUFFER1.ACTIVE_CONTROL[lanes];
	#else
		if(apply_Immediate & (0x01 << lanes))
		{
			if(SW_Flag.SET0_APPLY_FLAG)
				App_Set[lanes].APP_Control_Set = SET0_BUFFER1.ACTIVE_CONTROL[lanes];
			else
				App_Set[lanes].APP_Control_Set = SET0_BUFFER2.ACTIVE_CONTROL[lanes];
		}
		else
		{
			App_Set[lanes].APP_Control_Set = PAGE11_MEMORY.ACTIVE_CONTROL[lanes];
		}
	#endif
		App_Set[lanes].APPSel					= ((App_Set[lanes].APP_Control_Set & 0xF0) >> 4);
		App_Set[lanes].DataPath_Start	= ((App_Set[lanes].APP_Control_Set & 0x0F) >> 1);
		App_Set[lanes].EC							= App_Set[lanes].APP_Control_Set & 0x01;
		App_Set[lanes].Lane_Width			= GetAppSelCount(App_Set[lanes].APP_Control_Set);
		App_Set[lanes].Lane_Weights		= (CHANNEL_NUM / App_Set[lanes].Lane_Width);
		App_Set[lanes].Data_Rate_Type	= APP_Data_rate_check(App_Set[lanes].APPSel);
		App_Set[lanes].ErrorCode			= NO_STATUS;
		
		if((App_Set[lanes].Data_Rate_Type != Unused) && (DataRate_check == Unused))
		{	//¦s²Ä¤@­Ó¦³®ÄªºDataRate³]©w
			DataRate_check = App_Set[lanes].Data_Rate_Type;
// #if !CMIS5_0
// 			DSP_protocol_mode = Application_protocol_check(App_Set[lanes].APPSel);
// #endif
		}
	
		activeApp = PAGE11_MEMORY.ACTIVE_CONTROL[lanes];// Active Set ApSel Code from P11h

		if((activeApp & 0xFE) ^ (App_Set[lanes].APP_Control_Set & 0xFE))//if ActiveSet != Set0 (P11h != P10h)
		{
			//APP0¥u§ïlaneªº¸Ü¤£°µ§PÂ_ 20201202
			if((activeApp & 0xF0) || (App_Set[lanes].APP_Control_Set & 0xF0))
				//Check If Application Change or not
				AppChange |= 0x01 << lanes;
		}
		
		
		//------------------------------------------invalid SI Start----------------------------------------//
		checkLane = (lanes & 0x01) << 2;	//shit bit number: 0 or 4
		checkByte = lanes >> 1;				//lane 1-2 save in first Byte / lane3-4 save in second Byte .....
		if (apply_Immediate &(0x01 << lanes))
		{
			if (AppChange & (0x01 << lanes))
			{
				App_Set[lanes].ErrorCode = IN_USE;
			}
			else if (SI_Error_Check(lanes, checkByte, checkLane) && App_Set[lanes].EC)
			{
				App_Set[lanes].ErrorCode = INVALID_SI;
			}
			else
				App_Set[lanes].ErrorCode = ACCEPTED;
				
		}
		
		//------------------------------------------invalid SI End-----------------------------------------//
	
		
#if !CMIS5_0//For CMIS 4.0		
		PreState = (PAGE11_MEMORY.DATAPATH_STATE[checkByte] >> checkLane ) & 0x0F;	//temporary store the exist P11h-128-131/datapath State
			
		if (PreState == Encoding_DataPathDeactivated)				//if exist DP State is in Deactiveated
		{
			//DataPath State at Deactivated State or not
			ChState |= 0x01 << lanes;								//ChState is lane in deactivated
		}
	
		if(newApp_LanesCount == 0)
		{
			newApp_group[datapath_count] = 0;
			newApp_LanesCount = App_Set[lanes].Lane_Width - 1;

		}
		else
		{
			if((App_Set[lanes].APP_Control_Set & 0xFE) != (App_Set[lanes - 1].APP_Control_Set & 0xFE))
			{
				newApp_LanesCount = App_Set[lanes].Lane_Width - 1;
				datapath_count++;
			}
			else
			{
				newApp_LanesCount--;
			}
		}
		
		newApp_group[datapath_count] |= (0x01 << lanes);

		//-----------------------------------------Check InUse Start-------------------------------------------//
		//check channel in which active datapath group.
		if(!(activeApp_group[active_datapath_index] & (0x01 << lanes)))
		{
			active_datapath_index ++;
		}
			
		sameApp = activeApp_group[active_datapath_index];
		
		if(AppChange & sameApp)
		{
			if((sameApp & (~ChState)) & (0x01 << lanes))//¨S¦³¦bdeactivatedªºdatapath´N¥ßin Use
			{
				Check_inUse |= sameApp;
				if (apply_Immediate & (0x01 << lanes))
				{				
					App_Set[lanes].ErrorCode = IN_USE;
				}
			}
		}
		
	#if CHECK_DATARATE_ALL_SAME	//DSP¬O§_¤ä´©¤£¦P³t²v²V¦X¨Ï¥Î
		if(lanes > 0)
		{
			//Appsel 0 ¤£¤ñ¸û
			if((App_Set[lanes].Data_Rate_Type != DataRate_check) && (App_Set[lanes].Data_Rate_Type != Unused))
			{
				UnknownError |= 0x01 << lanes;
			}
		}
		if(apply_Immediate != 0xFF)//¦pªG¤£¬O¥þ§ï­n½T»{³t²v¦³¨S¦³¤@­P
		{
			if((App_Set[lanes].Data_Rate_Type != SM_Reg.DSP_DataRate) && (App_Set[lanes].Data_Rate_Type != Unused))
			{
				UnknownError |= 0x01 << lanes;
			}
		}
	#endif
		//-------------------------------------------Unknown Case End-----------------------------------------//
	
		if(newApp_LanesCount == 0)
		{
			datapath_count ++;
		}	
#endif			
	}
	
	//¦P¨B©Ò¦³¬Û¦P³q¹Dªºerror code
	for (lanes = 0; lanes <8; lanes++)
	{
		active_datapath_width = 0;
		active_datapath_width = GetAppSelCount(PAGE11_MEMORY.ACTIVE_CONTROL[lanes]);
		active_datapath_start =  (PAGE11_MEMORY.ACTIVE_CONTROL[lanes] & 0x0E) >> 1;
		if (App_Set[lanes].ErrorCode == IN_USE)
		{
			for(check_channel = active_datapath_start; check_channel< active_datapath_start + active_datapath_width; check_channel++)
			{
				if (apply_Immediate & (0x01 << check_channel))
				{
					App_Set[check_channel].ErrorCode = IN_USE;
				}
			}
		}
		else if(App_Set[lanes].ErrorCode == INVALID_SI)
		{
			for(check_channel = active_datapath_start; check_channel < active_datapath_start + active_datapath_width; check_channel++)
			{
				if (apply_Immediate & (0x01 << check_channel) && App_Set[check_channel].ErrorCode != IN_USE) //IN_USE > INVALID_SI
				{
					App_Set[check_channel].ErrorCode = INVALID_SI;
				}
			}
		}
	}
		
	//Only set applied channel
	SIerror &= apply_Immediate;	

#if !CMIS5_0	//For CMIS4.0
	if(newApp_LanesCount != 0)
	{
		datapath_count++;
	}
	lanes = 0;
	/*********************************Check DataPath Group Start**********************************************/
	for(new_datapath_index = 0; new_datapath_index < datapath_count; new_datapath_index++)
	{
		Weights_Sum = 0;
		//----------------------------------------Unknown Case-----------------------------------------//
		//DataPath ¥[Åv­pºâ¡A¦pªG¥[Á`¤£µ¥©óCHANNEL_NUMªº­¿¼Æ¥Nªí³]©w¿ù»~
		for(check_channel = 0; check_channel < App_Set[lanes].Lane_Width; check_channel++)
		{
			check_channel_bit = 0x01 << (lanes + check_channel);
			if(!(newApp_group[new_datapath_index] & check_channel_bit))
			{	//Data Path ³]©w¤£§¹¾ã
				break;
			}
			Weights_Sum += App_Set[lanes + check_channel].Lane_Weights;
		}
		
		if(Weights_Sum & DataPath_Weight_check)
		{
			UnknownError |= newApp_group[new_datapath_index];
		}
		
		//----------------------------------------Unknown Case-----------------------------------------//
		lanes += check_channel;
		
	}
	/*********************************Check DataPath Group End**********************************************/
#endif
	
/*********************************New Error Code Check Start *******************************************/
	
#if CMIS5_0

	for(lanes=0;lanes<CHANNEL_NUM;lanes++)
	{	
		checkLane = (lanes & 0x01) << 2;	//¥ÑcheckLane ¨Ó¦sdatapathªº
		checkByte = lanes >> 1;
		if (App_Set[lanes].ErrorCode == NO_STATUS)
			continue;	
		ERRORCODE_BUFFER[checkByte] &= ~(0x0F << checkLane); //clear buffer
		ERRORCODE_BUFFER[checkByte] |= (App_Set[lanes].ErrorCode << checkLane); //Update Replies
		if(App_Set[lanes].ErrorCode == ACCEPTED)
		{
			acceptCh |= (0x01 << lanes);
		}
		
	}
#else
	new_datapath_index = 0;

	for(lanes=0;lanes<CHANNEL_NUM;lanes++ )
	{
		//DataPath¤j¤p¤ñ¹ï
		if(!(activeApp_group[active_datapath_index] & (0x01 << lanes)))
		{
			active_datapath_index ++;
		}
		if(!(newApp_group[new_datapath_index] & (0x01 << lanes)))
		{
			new_datapath_index ++;
		}

		if(activeApp_group[active_datapath_index] > newApp_group[new_datapath_index])
		{
			max_app = activeApp_group[active_datapath_index];
		}
		else
		{
			max_app = newApp_group[new_datapath_index];
		}

		sameApp = activeApp_group[active_datapath_index];

		if((!(apply_Immediate & (0x01 << lanes))) && (!(ChState & (0x01 << lanes))))
			continue;

		if(Check_inUse & sameApp)
		{
			//Check the lanes will change ApSel in the same DP has been in Deactivated or not
			errorCode = IN_USE;
		}
		else if(AppError & sameApp)
		{
			errorCode = INVALID_CODE;
		}
		else if(LaneError & sameApp)
		{
			errorCode = INVALID_COMBO;
		}
		else if(UnknownError & sameApp)
		{
			errorCode = INCOMPLETE_LANE_INFO;
		}
		else if(Check_inUse & max_app)//¯¶APPÂà¦¨¼eAPP¦pªG¨S¦³¥þ³¡³B¦bdeactivated¡A¦bdeactivatedªºdatapath¦^³øincomplete. 20221109 Eric.
		{
			errorCode = INCOMPLETE_LANE_INFO;
		}
		else if((apply_Immediate & AppChange & max_app) != (AppChange & max_app))//apply Immediate¨S¤Uº¡³øUnknown
		{
			errorCode = INCOMPLETE_LANE_INFO;
		}
		else if(SIerror & (0x01<<lanes))
		{
			errorCode = INVALID_SI;
		}
		else
		{
			errorCode = ACCEPTED;
			acceptCh |= (0x01 << lanes);
		}

		checkLane = (lanes & 0x01) << 2;
		checkByte = lanes >> 1;

		if((AppChange & sameApp & apply_Immediate) || (((AppChange & sameApp) == 0) && (apply_Immediate & (0x01 << lanes))))
		{
			//§ïAPPªº®É­Ô¦P¤@­Ó­n³s°Ê¡A¨S§ï®É³æ¿W³ø
			ERRORCODE_BUFFER[checkByte] &= ~(0x0F << checkLane); //clear buffer
			ERRORCODE_BUFFER[checkByte] |= (errorCode << checkLane); //Update Replies
		}

	}


#endif
/*********************************New Error Code Check End*********************************************/

// 	acceptCh &= apply_Immediate;
	
	//Update Available lanes with Unused lane Checking
	for(lanes = 0; lanes < CHANNEL_NUM; lanes++)
	{
		//check if the lane is unused (Accepted channel ; Unused lanes)
// 		if( (acceptCh & (0x01 << lanes)) && (App_Set[lanes].APPSel == 0x00))
// 		{
// 			//Do not Accept Initial for unused lanes
// 			//¸ò¹çªi°Q½×,APP0¤]­n¯à³]©wSI. 20221206 Eric
// 			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] &= 0x0E;
// 			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] |= (App_Set[lanes].EC & 0x01);
// 			
// 		}
		/*else */if(acceptCh & (0x01 << lanes))
		{
			//Update Application code for DataPath State Machine
			PAGE11_MEMORY.ACTIVE_CONTROL[lanes] = App_Set[lanes].APP_Control_Set;
			
			#if !CMIS5_0
				if((SM_Reg.DSP_DataRate != DataRate_check) && (App_Set[lanes].Data_Rate_Type != Unused))
				{
					SM_Reg.DSP_DataRate = App_Set[lanes].Data_Rate_Type;
				}
				
			#endif
			
		}
		
	}

//	memset(&ERRORCODE_BUFFER[2], 0, 2);
	memcpy(PAGE11_MEMORY.CONFIG_ERROR, ERRORCODE_BUFFER, 4);

// #if !CMIS5_0	
// 	if(acceptCh)
// 	{
// 		if(DSP_protocol_mode != PLR_MODE_PROT_END)
// 			DSP_GLOBAL.protocol_mode = DSP_protocol_mode;
// 	}
// #endif	
	return acceptCh;
}
/**************************************ErrorCode Check End**************************************/
