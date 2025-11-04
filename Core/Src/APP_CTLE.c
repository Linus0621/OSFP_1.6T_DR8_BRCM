
#include "All_Include.h"



void CTLE_Index(uint8_t cmd)	//[Done]
{
// [Linus] DSP¨€√ˆ°A´·ƒÚ¶A•[
//#if EMPHASIS
//    if(cmd & EMPHASIS_SET)
//    {
//		PAGE10_MEMORY.S0_RX_PRE_EQ[0] = RX_PRE_Index(&DSP_HOST_TRX_CONFIG[0].tx.fir_tap[1]);
//		PAGE10_MEMORY.S0_RX_PRE_EQ[1] = RX_PRE_Index(&DSP_HOST_TRX_CONFIG[2].tx.fir_tap[1]);
//		PAGE10_MEMORY.S0_RX_PRE_EQ[2] = RX_PRE_Index(&DSP_HOST_TRX_CONFIG[4].tx.fir_tap[1]);
//		PAGE10_MEMORY.S0_RX_PRE_EQ[3] = RX_PRE_Index(&DSP_HOST_TRX_CONFIG[6].tx.fir_tap[1]);
//    }
//    if(cmd & EMPHASIS_SET)
//    {
//	    PAGE10_MEMORY.S0_RX_POST_EQ[0] = RX_POST_Index(&DSP_HOST_TRX_CONFIG[0].tx.fir_tap[3]);
//	    PAGE10_MEMORY.S0_RX_POST_EQ[1] = RX_POST_Index(&DSP_HOST_TRX_CONFIG[2].tx.fir_tap[3]);
//	    PAGE10_MEMORY.S0_RX_POST_EQ[2] = RX_POST_Index(&DSP_HOST_TRX_CONFIG[4].tx.fir_tap[3]);
//	    PAGE10_MEMORY.S0_RX_POST_EQ[3] = RX_POST_Index(&DSP_HOST_TRX_CONFIG[6].tx.fir_tap[3]);
//    }
//#endif
//
//#if AMPLITUDE
//    if(cmd & AMPLITUDE_SET)
//    {
//		PAGE10_MEMORY.S0_RX_AMPLITUDE[0] = RX_AMP_Index(&DSP_HOST_TRX_CONFIG[0].tx.fir_tap[2]);
//		PAGE10_MEMORY.S0_RX_AMPLITUDE[1] = RX_AMP_Index(&DSP_HOST_TRX_CONFIG[2].tx.fir_tap[2]);
//		PAGE10_MEMORY.S0_RX_AMPLITUDE[2] = RX_AMP_Index(&DSP_HOST_TRX_CONFIG[4].tx.fir_tap[2]);
//		PAGE10_MEMORY.S0_RX_AMPLITUDE[3] = RX_AMP_Index(&DSP_HOST_TRX_CONFIG[6].tx.fir_tap[2]);
//    }
//#endif
//
//#if EQUALIZATION
//    if(cmd & EQUALIZATION_SET){
//    	//
//    	/*
//		PAGE10_MEMORY.S0_TX_EQ[0] = TX_EQU_Index(&DSP_HRX[0].hrx[0].ctle_override);
//		PAGE10_MEMORY.S0_TX_EQ[1] = TX_EQU_Index(&DSP_HRX[0].hrx[2].ctle_override);
//		PAGE10_MEMORY.S0_TX_EQ[2] = TX_EQU_Index(&DSP_HRX[1].hrx[0].ctle_override);
//		PAGE10_MEMORY.S0_TX_EQ[3] = TX_EQU_Index(&DSP_HRX[1].hrx[2].ctle_override);
//		*/
//    }
//#endif
}

#if EQUALIZATION
/**************TX Equalization*****************/
uint8_t TX_EQU_Compare(uint16_t Level)
{
	uint8_t i = 1;
    
    while(i < TxEq_Page.Implement){
		if(_16bit_swap(Level) >= _16bit_swap(TxEq_Page.Compare_Level[i])){
			i--;
			break;
		}
		i++;
    }
    if(i == TxEq_Page.Implement)
		i = TxEq_Page.Implement - 1;
    
    return i;
}
uint8_t TX_EQU_Index(uint16_t *Address)
{
    uint8_t Index;
  
    Index = TX_EQU_Compare(*Address);
    Index |= TX_EQU_Compare(*(Address + 0x40)) << 4;
    
    return Index;
}
/**************TX Equalization*****************/
#endif

#if EMPHASIS
/***************RX Pre Cursor******************/
uint8_t RX_RRE_Compare(int16_t Level)	//[Done]
{
    uint8_t i = 1;
        
    while(i < RxPre_Page.Implement){
		if(Level > RxPre_Page.Compare_Level[i]){
			i--;
			break;
		}
		i++;
    }
    if(i == RxPre_Page.Implement)
		i = RxPre_Page.Implement - 1;
    
    return i;
}
uint8_t RX_PRE_Index(int16_t *Address)	//[Done]
{
    uint8_t Index;
  
    Index = RX_RRE_Compare(*Address);
    Index |= RX_RRE_Compare(*(Address + 0x40)) << 4;
    
    return Index;
  
}
/***************RX Pre Cursor******************/

/***************RX Post Cursor*****************/
uint8_t RX_POST_Compare(int16_t Level)
{
	uint8_t i = 1;
		
	while(i < RxPost_Page.Implement){
		if(Level < RxPost_Page.Compare_Level[i]){
			i--;
			break;
		}
		i++;
	}
	if(i == RxPost_Page.Implement)
		i = RxPost_Page.Implement - 1;
	
	return i;
}
uint8_t RX_POST_Index(int16_t *Address)
{
	uint8_t Index;
	
	Index = RX_POST_Compare(*Address);					//Bit 3-0 for Lane 1,3,5,7
	Index |= RX_POST_Compare(*(Address + 0x40)) << 4;	//Bit 7-4 for Lane 2,4,6,8
	
	return Index;
	
}
/***************RX Post Cursor*****************/
#endif

#if AMPLITUDE
/***************RX Amplitude*******************/
uint8_t RX_AMP_Compare(int16_t Level)
{
    uint8_t i = 1;
    
    while(i < RxAmp_Page.Implement){
		if(Level < RxAmp_Page.Compare_Level[i]){
			i--;
			break;
		}
		i++;
    }
    if(i == RxAmp_Page.Implement)
		i = RxAmp_Page.Implement - 1;
    
    return i;
}
uint8_t RX_AMP_Index(int16_t *Address)
{
    uint8_t Index;
    
    Index = RX_AMP_Compare(*Address);
    Index |= RX_AMP_Compare(*(Address + 0x40)) << 4;
    
    return Index;
}
/***************RX Amplitude*******************/
#endif

void setToActiveCTLE(uint8_t acceptCh)	//[Done] ?ÔøΩËÄÉQ112 FR4ÂØ´ÔøΩ???
{
// [Linus] DSP¨€√ˆ°A´·ƒÚ¶A•[
//	uint8_t Channel, temp, checkLane, checkBit, checkByte, eraseRange;
//	uint8_t *SetValue;
//	uint8_t set_flag = 0;
//	int16_t pre_temp,pre_temp_2, post_temp, post_temp_2, post_temp_3,main_temp;
//
//	uint8_t Rx_AMP_Slope_Sel = 0;	//v1.14 add, recode the RxAMP select Index
//	static uint8_t Slope_M[4] = {22,25,28,32};	//v00.23 revise     800/850/900/950,  default 950
//	static uint8_t Slope_D[4] = { 5, 5, 5, 5};	//v00.23 revise
//	//v1.14 //2019.06.07 EE ask change RxAMP default to 700mV and
//	//also need multiple the new main course level with slope, see the Slope
//
//	#if CMIS5_0
//	SetValue = SET0_BUFFER2.TX_EQ;
//	#else
//	if(SW_Flag.SET0_APPLY_FLAG)
//	SetValue = SET0_BUFFER1.TX_EQ;
//	else
//	SetValue = SET0_BUFFER2.TX_EQ;
//	#endif
//	//v1.14 revise for get better RX CTLE
//	for(Channel=0;Channel<CHANNEL_NUM;Channel++)
//	{
//		checkBit = 0x01 << Channel;
//		if(acceptCh & checkBit)
//		{
//			checkLane = (Channel & 0x01) << 2;
//			checkByte = Channel >> 1;
//			eraseRange = 0x0F << checkLane;
//
//			if(PAGE11_MEMORY.ACTIVE_CONTROL[Channel] & 0x01)//ExplicitCtrl = 1
//			{
//				//Main Tap
//				temp = (SetValue[checkByte + 14] & eraseRange) | (PAGE11_MEMORY.RX_AMPLITUDE[checkByte] & ~eraseRange);//clean the lane's main_EQ/AMP
//				PAGE11_MEMORY.RX_AMPLITUDE[checkByte] = temp;//update new lane's main_EQ/AMP
//				temp = (temp >> checkLane) & 0x0F;			//recode the final AMPLITUDE Select
//				main_temp = RxAmp_Page.Level[temp];
//				Rx_AMP_Slope_Sel = temp;
//
//				//Pre Tap
//				temp = (SetValue[checkByte + 6] & eraseRange) | (PAGE11_MEMORY.RX_PRE_EQ[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_PRE_EQ[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				pre_temp 		= (RxPre_Page.Level[temp]		*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				pre_temp_2 	= (RxPre_Page.Level_2[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				//Post Tap
//				temp = (SetValue[checkByte + 10] & eraseRange) | (PAGE11_MEMORY.RX_POST_EQ[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_POST_EQ[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				post_temp 	= (RxPost_Page.Level[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_2	= (RxPost_Page.Level_2[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_3	= (RxPost_Page.Level_3[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY_STATE)
//				{
//					if ((DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] != pre_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] != pre_temp) 		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] != main_temp) 	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] != post_temp)		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] != post_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] != post_temp_3)		)
//					{
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] = pre_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] = pre_temp	 ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] = main_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] = post_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] = post_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] = post_temp_3;
//						set_flag = 1;
//					}
//				}
//
//			}
//			else//ExplicitCtrl = 0
//			{
//				temp = (SI_DEFAULT.RX_AMPLITUDE[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_AMPLITUDE[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_AMPLITUDE[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				main_temp = RxAmp_Page.Level[temp];
//				Rx_AMP_Slope_Sel = temp;
//
//				temp = (SI_DEFAULT.RX_PRE_EQ[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_PRE_EQ[checkByte] & ~eraseRange);		//clean the lane's PRE_EQ
//				PAGE11_MEMORY.RX_PRE_EQ[checkByte] = temp;	//update new lane's PRE_EQ
//				temp = (temp >> checkLane) & 0x0F;			//recode the final PRE_EQ Select
//				pre_temp 		= (RxPre_Page.Level[temp]		*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				pre_temp_2 	= (RxPre_Page.Level_2[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				temp = (SI_DEFAULT.RX_POST_EQ[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_POST_EQ[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_POST_EQ[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				post_temp 	= (RxPost_Page.Level[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_2	= (RxPost_Page.Level_2[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_3	= (RxPost_Page.Level_3[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY_STATE)
//				{
//					if ((DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] != pre_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] != pre_temp) 		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] != main_temp) 	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] != post_temp)		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] != post_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] != post_temp_3)		)
//					{
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] = pre_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] = pre_temp	 ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] = main_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] = post_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] = post_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] = post_temp_3;
//						set_flag = 1;
//					}
//				}
//			}
//		}
//		//v01.29 CMIS 5.0 RC says immediately also need set value to DSP
//		if(set_flag)
//		{
//			set_flag = 0;
//			//v00.21 add for immediately control tap value set
//			//?ÔøΩBrian Ôø?arista Ë¶Åimmediately Ë®≠ÔøΩ??ÔøΩÔøΩ?Â∞±ÂØ´?ÔøΩDSP
//			DSP_SET_HTX_CONFIG(Channel);
//			DSP_GET_HTX_CONFIG(Channel);
//		}
//	}
}

void setActiveCTLE(uint8_t acceptCh)	//[Done] ?ÔøΩËÄÉQ112 FR4ÂØ´ÔøΩ???
{
// [Linus] DSP¨€√ˆ°A´·ƒÚ¶A•[
//	uint8_t Channel, temp, checkLane, checkBit, checkByte, eraseRange;
//	uint8_t *SetValue;
//	uint8_t set_flag = 0;
//	int16_t pre_temp,pre_temp_2, post_temp, post_temp_2, post_temp_3,main_temp;
//
//	uint8_t Rx_AMP_Slope_Sel = 0;	//v1.14 add, recode the RxAMP select Index
//	static uint8_t Slope_M[4] = {22,25,28,32};	//v00.23 revise     800/850/900/950,  default 950
//	static uint8_t Slope_D[4] = { 5, 5, 5, 5};	//v00.23 revise
//	//v1.14 //2019.06.07 EE ask change RxAMP default to 700mV and
//	//also need multiple the new main course level with slope, see the Slope
//
//	#if CMIS5_0
//	SetValue = SET0_BUFFER2.TX_EQ;
//	#else
//	if(SW_Flag.SET0_APPLY_FLAG)
//	SetValue = SET0_BUFFER1.TX_EQ;
//	else
//	SetValue = SET0_BUFFER2.TX_EQ;
//	#endif
//	//v1.14 revise for get better RX CTLE
//	for(Channel=0;Channel<CHANNEL_NUM;Channel++)
//	{
//		checkBit = 0x01 << Channel;
//		if(acceptCh & checkBit)
//		{
//			checkLane = (Channel & 0x01) << 2;
//			checkByte = Channel >> 1;
//			eraseRange = 0x0F << checkLane;
//
//			if(PAGE11_MEMORY.ACTIVE_CONTROL[Channel] & 0x01)//ExplicitCtrl = 1
//			{
//				//Main Tap
//				temp = (PAGE11_MEMORY.RX_AMPLITUDE[checkByte] >> checkLane) & 0x0F;			//recode the final AMPLITUDE Select
//				main_temp = RxAmp_Page.Level[temp];
//				Rx_AMP_Slope_Sel = temp;
//
//				//Pre Tap
//				temp = (PAGE11_MEMORY.RX_PRE_EQ[checkByte] >> checkLane) & 0x0F;
//				pre_temp 		= (RxPre_Page.Level[temp]		*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				pre_temp_2 	= (RxPre_Page.Level_2[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				//Post Tap
//				temp = (PAGE11_MEMORY.RX_POST_EQ[checkByte] >> checkLane) & 0x0F;
//				post_temp 	= (RxPost_Page.Level[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_2	= (RxPost_Page.Level_2[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_3	= (RxPost_Page.Level_3[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY_STATE)
//				{
//					if ((DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] != pre_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] != pre_temp) 		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] != main_temp) 	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] != post_temp)		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] != post_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] != post_temp_3)		)
//					{
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] = pre_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] = pre_temp	 ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] = main_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] = post_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] = post_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] = post_temp_3;
//						set_flag = 1;
//					}
//				}
//
//			}
//			else//ExplicitCtrl = 0
//			{
//				temp = (SI_DEFAULT.RX_AMPLITUDE[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_AMPLITUDE[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_AMPLITUDE[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				main_temp = RxAmp_Page.Level[temp];
//				Rx_AMP_Slope_Sel = temp;
//
//				temp = (SI_DEFAULT.RX_PRE_EQ[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_PRE_EQ[checkByte] & ~eraseRange);		//clean the lane's PRE_EQ
//				PAGE11_MEMORY.RX_PRE_EQ[checkByte] = temp;	//update new lane's PRE_EQ
//				temp = (temp >> checkLane) & 0x0F;			//recode the final PRE_EQ Select
//				pre_temp 		= (RxPre_Page.Level[temp]		*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				pre_temp_2 	= (RxPre_Page.Level_2[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				temp = (SI_DEFAULT.RX_POST_EQ[checkByte] & eraseRange) | (PAGE11_MEMORY.RX_POST_EQ[checkByte] & ~eraseRange);
//				PAGE11_MEMORY.RX_POST_EQ[checkByte] = temp;
//				temp = (temp >> checkLane) & 0x0F;
//				post_temp 	= (RxPost_Page.Level[temp]	*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_2	= (RxPost_Page.Level_2[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//				post_temp_3	= (RxPost_Page.Level_3[temp]*Slope_M[Rx_AMP_Slope_Sel])>> Slope_D[Rx_AMP_Slope_Sel];
//
//				if((LOWER_MEMORY.STATUS[1] & 0x0E) == MODULE_READY_STATE)
//				{
//					if ((DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] != pre_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] != pre_temp) 		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] != main_temp) 	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] != post_temp)		||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] != post_temp_2)	||
//					(DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] != post_temp_3)		)
//					{
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[0] = pre_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[1] = pre_temp	 ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[2] = main_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[3] = post_temp ;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[4] = post_temp_2;
//						DSP_HOST_TRX_CONFIG[Channel].tx.fir_tap[5] = post_temp_3;
//						set_flag = 1;
//					}
//				}
//			}
//		}
//		//v01.29 CMIS 5.0 RC says immediately also need set value to DSP
//		if(set_flag)
//		{
//			set_flag = 0;
//			//v00.21 add for immediately control tap value set
//			//?ÔøΩBrian Ôø?arista Ë¶Åimmediately Ë®≠ÔøΩ??ÔøΩÔøΩ?Â∞±ÂØ´?ÔøΩDSP
//			DSP_SET_HTX_CONFIG(Channel);
//			DSP_GET_HTX_CONFIG(Channel);
//		}
//	}
}
