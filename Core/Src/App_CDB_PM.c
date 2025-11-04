/*
 * App_CDB_PM.c
 *
 * Created: 2020/11/5 上午 09:46:31
 *  Author: Rick_Chen
 FW Version: v00.06 create
 */ 
#include <All_Include.h>

CDB_Monitor				CDB_M;
CDB_Monitor				CDB_M_RT;	//final report to CDB_PM LPL/EPL area
Global_Counter_Flag		CDB_TCC_Flag;
uint8_t					CDB_PM_Fun_Sel_array[128];

uint32_t*				CDB_PM_Current_Address_index[128];
const uint16_t			CDB_empty_data[8] = {0};	//keep this value as 0 as fake current value
uint8_t					object_array_size;
uint8_t					object_array_size_element;


void CDB_PM_Mode_init(void)
{
	//CMIS define as 0 with independent
	CDB_M.Mode = 0;
}


void CDB_PM_all_item_init(void)	//here is const value for later use
{
	object_array_size			= sizeof(CDB_M.DD_Temp);
	object_array_size_element	= sizeof(CDB_M.DD_Temp)/sizeof(CDB_M.DD_Temp.sMin);
	
	for(uint8_t Sel_index = 0; CDB_PM_Fun_Sel_array[Sel_index] < sel_End; Sel_index++ )
	{
		CDB_PM_each_item_init(CDB_PM_Fun_Sel_array[Sel_index]);
	}
}

void CDB_PM_each_item_init(CDB_PM_Fun_Sel CDB_PM_Sel)
{
	uint8_t channel;	
	_CDB_PM_Value* pAddress;	//the PM object address
	uint16_t*		pAddress_current;//fetch value's address
		
	pAddress = (uint8_t*)&(CDB_M.DD_Temp.sMin) + ((CDB_PM_Sel-sel_DD_Temp)*object_array_size) ;
	pAddress_current = CDB_PM_Current_Address_index[CDB_PM_Sel];

	switch (CDB_PM_Sel)
	{		
		case sel_DD_Temp:		//1ch s16
			//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
			pAddress->sMin = *pAddress_current;
			pAddress->sAvg = *pAddress_current;
			pAddress->sMax = *pAddress_current;
			pAddress->sCurr= *pAddress_current;
			pAddress->sSum = _64bit_swap(((int64_t)((int16_t)(_16bit_swap(*pAddress_current)))));
			pAddress->uCount= 1;
			SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag[sel_DD_Temp] = 1;	//no use in DD_Temp
			break;
		case sel_DD_Vcc:		//1ch u16
			//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
			pAddress->uMin = *pAddress_current;
			pAddress->uAvg = *pAddress_current;
			pAddress->uMax = *pAddress_current;
			pAddress->uCurr= *pAddress_current;
			pAddress->uSum = _64bit_swap(((uint64_t)((uint16_t)(_16bit_swap(*pAddress_current)))));
			pAddress->uCount= 1;
			SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag[sel_DD_Temp] = 1;	//no use in DD_Vcc
			break;
		case sel_DD_TxB:		//8ch u16
		case sel_DD_TxP:
		case sel_DD_RxP:
		case sel_PAM_Line_SNR:
			for(channel = 0; channel <8; channel++)
			{
				//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
				pAddress->uMin = *(pAddress_current+channel);
				pAddress->uAvg = *(pAddress_current+channel);
				pAddress->uMax = *(pAddress_current+channel);
				pAddress->uCurr= *(pAddress_current+channel);
				pAddress->sSum = _64bit_swap(((uint64_t)((uint16_t)(_16bit_swap(*(pAddress_current+channel))))));
				pAddress->uCount= 1;
				SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag[sel_DD_Temp+channel] = 1;	//no use in Line SNR
				pAddress += 1;
			}
			break;
		case sel_DD_Aux1:			//those three are no use, set all 0
		case sel_DD_Aux2:
		case sel_DD_Aux3:
		case sel_PerLaneTemp:		//this perlane laser tmep no use
		case sel_PAM_Host_SNR:		//those PAM monitor not support, set all 0
		case sel_PAM_Host_LTP:
		case sel_PAM_Line_LTP:
		case sel_PAM_Host_BER:
		case sel_PAM_ErroredFramRate:
		case sel_PAM_Line_BER:
// 			for(channel = 0; channel <8; channel++)
// 			{
// 				//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
// 				pAddress->uMin = *(pAddress_current+channel);
// 				pAddress->uAvg = *(pAddress_current+channel);
// 				pAddress->uMax = *(pAddress_current+channel);
// 				pAddress->uCurr= *(pAddress_current+channel);
// 				pAddress->sSum = _64bit_swap(((uint64_t)((uint16_t)(_16bit_swap(*(pAddress_current+channel))))));
// 				pAddress->uCount= 1;
// 				SW_Flag.CDB_PM_clean_for_VDM_clear_all_Flag[sel_DD_Temp+channel] = 1;
// 				pAddress += 1;
// 			}
			break;
		/*
		//this area is feature use, is all PAM's monitor is ready
		case sel_PAM_Host_SNR:	//U16 formate reference VDM configuration parameter (Type Coding)
		case sel_PAM_Host_LTP:
		case sel_PAM_Line_SNR:
		case sel_PAM_Line_LTP:
			for(channel = 0; channel <8; channel++)
			{
				//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
				pAddress->uMin = *pAddress_current;
				pAddress->uAvg = *pAddress_current;
				pAddress->uMax = *pAddress_current;
				pAddress->uCurr= *pAddress_current;
				pAddress->sSum = _64bit_swap(((uint64_t)((uint16_t)(_16bit_swap(*(pAddress_current+channel))))));
				pAddress->uCount= 1;
				pAddress += 1;
			}
			break;

		case sel_PAM_Host_BER:	//F16 formate reference VDM configuration parameter (Type Coding)
		case sel_PAM_ErroredFramRate:
		case sel_PAM_Line_BER:
			for(channel = 0; channel <8; channel++)
			{
				//memset( pAddress, 0x00, sizeof(CDB_M.DD_Temp) );	//clean monitor structure [CDB_PM_Value] as 0
				pAddress->uMin = *(pAddress_current+channel);
				pAddress->uAvg = *(pAddress_current+channel);
				pAddress->uMax = *(pAddress_current+channel);
				pAddress->uCurr= *(pAddress_current+channel);
				pAddress->sSum = _64bit_swap(((uint64_t)((uint16_t)(_16bit_swap(*(pAddress_current+channel))))));
				pAddress->uCount= 1;
				pAddress += 1;
			}
			break;
		*/
		default:
			//this pointer maybe wrong, do nothing
			//*(pAddr+0) = 0x0000;	//
			//*(pAddr+1) = 0x0000;	//
			//*(pAddr+2) = 0x0000;	//
			break;
	}	
}

//put your project's current pointer to here
//CDM_PM's current monitor will fetch from this pointer
void CDB_PM_current_value_address_init(void)
{
	CDB_PM_Current_Address_index[sel_DD_Temp]			= (uint16_t *)&LOWER_MEMORY.TEMPERATURE;
	CDB_PM_Current_Address_index[sel_DD_Vcc]			= &LOWER_MEMORY.VCC;
	
	CDB_PM_Current_Address_index[sel_DD_Aux1]			= &LOWER_MEMORY.AUX[0];		//x
	CDB_PM_Current_Address_index[sel_DD_Aux2]			= &LOWER_MEMORY.AUX[1];		//x
	CDB_PM_Current_Address_index[sel_DD_Aux3]			= &LOWER_MEMORY.AUX[2];		//x
	
	CDB_PM_Current_Address_index[sel_PAM_Host_SNR]		= &CDB_empty_data[0];			//x
	CDB_PM_Current_Address_index[sel_PAM_Host_LTP]		= &CDB_empty_data[0];			//x
	CDB_PM_Current_Address_index[sel_PAM_Host_BER]		= &CDB_empty_data[0];			//x
	
	CDB_PM_Current_Address_index[sel_PAM_Line_SNR]		= &Page24h_And_bank0.RT_Value[0];
	CDB_PM_Current_Address_index[sel_PAM_Line_LTP]		= &CDB_empty_data[0];			//x
	
	CDB_PM_Current_Address_index[sel_DD_TxB]			= &PAGE11_MEMORY.TX_BIAS_CURR[0];
	CDB_PM_Current_Address_index[sel_DD_TxP]			= &PAGE11_MEMORY.TX_POWER[0];
	CDB_PM_Current_Address_index[sel_DD_RxP]			= &PAGE11_MEMORY.RX_POWER[0];
	CDB_PM_Current_Address_index[sel_PerLaneTemp]		= &CDB_empty_data[0];			//x
	
	
	CDB_PM_Current_Address_index[sel_PAM_ErroredFramRate]	= &CDB_empty_data[0];		//x
	CDB_PM_Current_Address_index[sel_PAM_Line_BER]			= &CDB_empty_data[0];		//x
	CDB_PM_Current_Address_index[sel_End]					= &CDB_empty_data[0];		//x

	CDB_PM_Fun_Sel_array[0]=sel_DD_Temp;
	CDB_PM_Fun_Sel_array[1]=sel_DD_Vcc;
	CDB_PM_Fun_Sel_array[2]=sel_DD_Aux1;
	CDB_PM_Fun_Sel_array[3]=sel_DD_Aux2;
	CDB_PM_Fun_Sel_array[4]=sel_DD_Aux3;
	CDB_PM_Fun_Sel_array[5]=sel_PAM_Host_SNR;
	CDB_PM_Fun_Sel_array[6]=sel_PAM_Host_LTP;
	CDB_PM_Fun_Sel_array[7]=sel_PAM_Host_BER;
	
	CDB_PM_Fun_Sel_array[8]=sel_PAM_Line_SNR;
	CDB_PM_Fun_Sel_array[9]=sel_PAM_Line_LTP;
	CDB_PM_Fun_Sel_array[10]=sel_DD_TxB;
	CDB_PM_Fun_Sel_array[11]=sel_DD_TxP;
	CDB_PM_Fun_Sel_array[12]=sel_DD_RxP;
	CDB_PM_Fun_Sel_array[13]=sel_PerLaneTemp;
	CDB_PM_Fun_Sel_array[14]=sel_PAM_ErroredFramRate;
	CDB_PM_Fun_Sel_array[15]=sel_PAM_Line_BER;
	CDB_PM_Fun_Sel_array[16]=sel_End;	
		
}


void CDB_PM_all_item_update(void)
{	
	if(CDB_TCC_Flag.F_CDB_PM_all)
	{
		CDB_TCC_Flag.F_CDB_PM_all = 0;	//clean Flag

		for(uint8_t Sel_index = 0; CDB_PM_Fun_Sel_array[Sel_index] < sel_End; Sel_index++ )
			CDB_PM(CDB_PM_Fun_Sel_array[Sel_index]);
	}

}

void CDB_PM_itam_update(_CDB_PM_Sel_Flag Sel)
{
	switch (Sel)
	{
		case CDB_PM_5DDMI_AUX:
			if(CDB_TCC_Flag.F_CDB_PM_5DDMI_AUX)
			{
				CDB_TCC_Flag.F_CDB_PM_5DDMI_AUX = 0;
				CDB_PM(sel_DD_Temp);
				CDB_PM(sel_DD_Vcc);
				CDB_PM(sel_DD_Aux1);
				CDB_PM(sel_DD_Aux2);
				CDB_PM(sel_DD_Aux3);
				CDB_PM(sel_DD_TxB);
				CDB_PM(sel_DD_TxP);
				CDB_PM(sel_DD_RxP);
			}
			break;
	
		case CDB_PM_PAM:
			if(CDB_TCC_Flag.F_CDB_PM_PAM)
			{
				CDB_TCC_Flag.F_CDB_PM_PAM = 0;
				CDB_PM(sel_PAM_Host_SNR);
				CDB_PM(sel_PAM_Host_LTP);
				CDB_PM(sel_PAM_Host_BER);
				CDB_PM(sel_PAM_Line_SNR);
				CDB_PM(sel_PAM_Line_LTP);
				CDB_PM(sel_PerLaneTemp);
				CDB_PM(sel_PAM_ErroredFramRate);
				CDB_PM(sel_PAM_Line_BER);
			}
			break;
		default:
			break;
		
	}	
}





void CDB_PM(CDB_PM_Fun_Sel CDB_PM_Sel)
{
	uint16_t uCurr_temporary;
	int16_t  sCurr_temporary;
	
	volatile uint64_t uSum_temporar;
	volatile int64_t  sSum_temporar;
	
	_CDB_PM_Value*	pAddress;		//the PM object address
	_CDB_PM_Value*	pAddress_RT;	//the PM object address
	uint16_t*		pAddress_current;//fetch value's address
	uint8_t			channel;
	
// 	uint8_t			linked;			//for record if CMD_PM is linked to VDM or not , only impact BER / ERROR FRAM
	uint8_t			freeze_data;	//for freeze the date, do not update
	
	pAddress = (uint8_t*)&(CDB_M.DD_Temp.sMin) + ((CDB_PM_Sel-sel_DD_Temp)*object_array_size) ;
	pAddress_RT = (uint8_t*)&(CDB_M_RT.DD_Temp.sMin) + ((CDB_PM_Sel-sel_DD_Temp)*object_array_size) ;
	pAddress_current = CDB_PM_Current_Address_index[CDB_PM_Sel];
	
	//v00.10 add
// 	linked = CDB_M.Mode & BIT0;
	
	//v00.10 add for link VDM Latch/Freeze min/avg/max
	if(((SW_Flag.VDM_Latch & BIT0) == BIT0) && ((CDB_M.Mode & BIT0) == BIT0))
		freeze_data = 1;	//need latch , no update
	else
		freeze_data = 0;	//update to RT variable
	
	switch(CDB_PM_Sel)
	{
		case sel_DD_Temp:
			pAddress->uCount++;
			sCurr_temporary = (int16_t) _16bit_swap(*pAddress_current);
			if( ((int16_t) _16bit_swap(pAddress->sMax)) < sCurr_temporary)
				pAddress->sMax = *pAddress_current;
		
			if( ((int16_t) _16bit_swap(pAddress->sMin)) > sCurr_temporary)
				pAddress->sMin = *pAddress_current;
		
			sSum_temporar = (int64_t)_64bit_swap(pAddress->sSum);
			sSum_temporar += sCurr_temporary;
			pAddress->sSum = _64bit_swap(sSum_temporar);
	
			pAddress->sAvg = _16bit_swap((int16_t)(((int64_t)sSum_temporar) / ((int64_t)pAddress->uCount)));
			pAddress->sCurr = *pAddress_current;
			
			if(freeze_data == 0)
				memcpy(pAddress_RT,pAddress,sizeof(CDB_M.DD_Temp));//update all value to RT variable
			else
				pAddress_RT->sCurr = *pAddress_current;	//on update current

			break;
		case sel_DD_Vcc:		//1ch u16
			pAddress->uCount++;
			uCurr_temporary = (uint16_t) _16bit_swap(*pAddress_current);
			if( ((uint16_t) _16bit_swap(pAddress->uMax)) < uCurr_temporary)
				pAddress->uMax = *pAddress_current;
		
			if( ((uint16_t) _16bit_swap(pAddress->uMin)) > uCurr_temporary)
				pAddress->uMin = *pAddress_current;
		
			uSum_temporar = (uint64_t)_64bit_swap(pAddress->uSum);
			uSum_temporar += uCurr_temporary;
			pAddress->uSum = _64bit_swap(uSum_temporar);
	
			pAddress->uAvg = _16bit_swap((int16_t)(uSum_temporar / pAddress->uCount));
			pAddress->uCurr = *pAddress_current;
			
			if(freeze_data == 0)
				memcpy(pAddress_RT,pAddress,sizeof(CDB_M.DD_Temp));//update all value to RT variable
			else
				pAddress_RT->uCurr = *pAddress_current;	//on update current

			break;
		case sel_DD_TxB:		//8ch u16
			for(channel = 0; channel <8; channel++)
			{
				//offset channel
				//pAddress += channel*object_array_size;
				
				pAddress->uCount++;
				uCurr_temporary = (uint16_t) _16bit_swap(*(pAddress_current + channel));
				if( ((uint16_t) _16bit_swap(pAddress->uMax)) < uCurr_temporary)
				pAddress->uMax = *(pAddress_current+channel);
				
				if( ((uint16_t) _16bit_swap(pAddress->uMin)) > uCurr_temporary)
				pAddress->uMin = *(pAddress_current+channel);
				
				uSum_temporar = (uint64_t)_64bit_swap(pAddress->uSum);
				uSum_temporar += uCurr_temporary;
				pAddress->uSum = _64bit_swap(uSum_temporar);
				
				pAddress->uAvg = _16bit_swap((int16_t)(uSum_temporar / pAddress->uCount));
				pAddress->uCurr = *(pAddress_current+channel);
				
				if(freeze_data == 0)
				memcpy(pAddress_RT,pAddress,sizeof(CDB_M.DD_Temp));//update all value to RT variable
				else
				pAddress_RT->uCurr = *(pAddress_current+channel);	//on update current
				
				//switch to next channel
				pAddress += 1;
				pAddress_RT += 1;
			}

			break;
		
		case sel_DD_TxP:
		case sel_DD_RxP:
		case sel_PAM_Line_SNR:
			for(channel = 0; channel <8; channel++)
			{
				//offset channel
				//pAddress += channel*object_array_size;
				
				pAddress->uCount++;
				uCurr_temporary = (uint16_t) _16bit_swap(*(pAddress_current + channel));
				if( ((uint16_t) _16bit_swap(pAddress->uMax)) < uCurr_temporary)
					pAddress->uMax = *(pAddress_current+channel);
							
				if( ((uint16_t) _16bit_swap(pAddress->uMin)) > uCurr_temporary)
					pAddress->uMin = *(pAddress_current+channel);
							
				uSum_temporar = (uint64_t)_64bit_swap(pAddress->uSum);
				uSum_temporar += uCurr_temporary;
				pAddress->uSum = _64bit_swap(uSum_temporar);
							
				pAddress->uAvg = _16bit_swap((int16_t)(uSum_temporar / pAddress->uCount));
				pAddress->uCurr = *(pAddress_current+channel);
				
				if(freeze_data == 0)
					memcpy(pAddress_RT,pAddress,sizeof(CDB_M.DD_Temp));//update all value to RT variable
				else
					pAddress_RT->uCurr = *(pAddress_current+channel);	//on update current
				
				//switch to next channel
				pAddress += 1;
				pAddress_RT += 1;
			}

			break;
		case sel_DD_Aux1:			//those three are no use, set all 0
		case sel_DD_Aux2:
		case sel_DD_Aux3:
		case sel_PerLaneTemp:		//this perlane laser tmep no use
		case sel_PAM_Host_SNR:		//those PAM monitor not support, set all 0
		case sel_PAM_Host_LTP:
		case sel_PAM_Line_LTP:
			//no use, 這些功能不支援
			break;
		case sel_PAM_Host_BER:
		case sel_PAM_ErroredFramRate:
		case sel_PAM_Line_BER:
			//no use, 這些功能不支援, 但下面已經先寫好 F16 的比較, 但未驗證
// 			for(channel = 0; channel <8; channel++)
// 			{						
// 				pAddress->uCount++;
// 				//this is F16 Type, 
// 				uCurr_temporary = (uint16_t) _16bit_swap(*pAddress_current);
// 				if( CDB_PM_F16_Compare( (_16bit_swap(pAddress->uMax)) , uCurr_temporary) < 0 )
// 					pAddress->uMax = *pAddress_current;
// 				
// 				if( CDB_PM_F16_Compare( (_16bit_swap(pAddress->uMin)) , uCurr_temporary) > 0 )
// 					pAddress->uMin = *pAddress_current;
// 						
// 				uSum_temporar = (uint64_t)_64bit_swap(pAddress->uSum);
// 				
// 				pAddress->uAvg = _16bit_swap( CDB_PM_F16_avg( &uSum_temporar , uCurr_temporary , pAddress->uCount) );
// 				pAddress->uSum = _64bit_swap(uSum_temporar);
// 				pAddress->uCurr = *pAddress_current;
// 				if(freeze_data == 0)
// 					memcpy(pAddress_RT,pAddress,sizeof(CDB_M.DD_Temp));//update all value to RT variable
// 				else
// 					pAddress_RT->uCurr = *(pAddress_current+channel);	//on update current
// 				//switch to next channel
// 				pAddress += 1;
// 			}			
			break;
		default:
			if(CDB_PM_Sel >= sel_End)	//if Select number over the latest sel, return the first Sel item
				CDB_PM_Sel = sel_DD_Temp;
			break;
	}
	

	
	
	
}


//reference VDM Parameter formate for F16:BER floating point format
//if   data1 > data2  ->>>  return  1
//else data1 < data2  ->>>  retunr -1
int8_t CDB_PM_F16_Compare(uint16_t data_1, uint16_t data_2)
{
	double BER_value[2];
	uint16_t mantissa[2];
	uint8_t s_exponent[2];
	uint8_t s_exponent_min;
	
	//前 5bit 為次方exponent , 會fix + 24, 故取真正的數值時要 -24 次
	//後11bit 為數值mantissa , 0~2047
	s_exponent[0]	=  (uint8_t)(data_1 >> 11);
	mantissa[0]		= (uint16_t)(data_1 & 0x07FF);
	s_exponent[1]	=  (uint8_t)(data_2 >> 11);
	mantissa[1]		= (uint16_t)(data_2 & 0x07FF);
	
	//F16 date is combine with mantissa[i] *(10 ^ (s_exponent[i] - 24) )
	//但如果在指數部分由於o的數值會很大 (計算真正的數值需扣掉24, 若BER 1E-9, 此時 o = 16 -> 代表要乘16次 10)
	//故在此先對齊o的部分, 來加速比較  --> 扣掉比較小的o, 使其中一組 s_exponent 次方 = 0

	if(s_exponent[0] == s_exponent[1])
		s_exponent_min = s_exponent[0];
	else
		s_exponent_min = MIN(s_exponent[0] , s_exponent[1]);
	s_exponent[0] -= s_exponent_min;
	s_exponent[1] -= s_exponent_min;

	//F16 date is combine with mantissa[i] *(10 ^ (s_exponent[i] - s_exponent_min) )
	//multiple by 10 exponent and het F16 Value
	for(uint8_t i=0; i < 2; i++)
	{
		BER_value[i] = mantissa[i];
		while(s_exponent[i])
		{
			s_exponent[i]--;
			BER_value[i] *= 10;
		}
	}
	
	//BER_1 = mantissa[0] *(10 ^ (s_exponent[0]) );
	//BER_2 = mantissa[1] *(10 ^ (s_exponent[1]) );
	if(BER_value[0] >= BER_value[1])
		return 1;
	else /*if(BER_value[0] < BER_value[1])*/
		return -1;	
}


//reference VDM Parameter formate for F16:BER floating point format
// input *sum & current value & count
// return avg
uint16_t CDB_PM_F16_avg(uint16_t* uSum_temporar, uint16_t uCurr_temporary, uint64_t uCount)
{
	double BER_value[2];
	uint16_t mantissa[2];
	int8_t s_exponent[2];
// 	uint8_t s_exponent_min;
		
	//前 5bit 為次方exponent 32
	//後11bit 為數值mantissa , 0~2047
	//sum
	s_exponent[0]	=  (uint8_t)(*uSum_temporar >> 11)-24;
	mantissa[0]		= (uint16_t)(*uSum_temporar & 0x07FF);
	//current value
	s_exponent[1]	=  (uint8_t)(uCurr_temporary >> 11)-24;
	mantissa[1]		= (uint16_t)(uCurr_temporary & 0x07FF);
	
	//F16 date is combine with mantissa[i] *(10 ^ s_exponent[i] )
	//multiple by 10 exponent and het F16 Value
	//轉成無小數點的狀態
	for(uint8_t i=0; i < 2; i++)
	{
		BER_value[i] = mantissa[i];
		while(s_exponent[i] > 0)
		{
			s_exponent[i]--;
			BER_value[i] *= 10;
		}
		while(s_exponent[i] < 0)
		{
			s_exponent[i]++;
			BER_value[i] /= 10;
		}
	}
	BER_value[0] = BER_value[0] + BER_value[1];	//new_sum = sum + current value
	BER_value[1] = BER_value[0] / uCount;		//avg = new_sum / counter
	
	*uSum_temporar = BER_Format_Double(BER_value[0]);
	return ( BER_Format_Double(BER_value[1]) );
	
}

uint16_t BER_Format_Double(double BER_value)
{
	double calTemp;
	uint16_t berTemp;
	
	calTemp = BER_value;
	
	if(calTemp == 0)
	{
		berTemp = 0;//Error free
	}
	else if(calTemp <= 2047)
	{
		for(uint8_t s=1;;s++)
		{
			calTemp *= 10;
			if(calTemp > 2047)
			{
				s -= 1;
				calTemp /= 10;
				if(s > 24)
				{
					berTemp = 0x0001;//Too small to indicate
				}
				else
				{
					berTemp = (uint16_t)calTemp;
					berTemp |= (24 - s) << 11;
				}
				break;
			}
		}
	}
	else
	{
		for(uint8_t s=1;;s++)
		{
			calTemp /= 10;
			if(calTemp <= 2047)
			{
				if(s > 7)
				{
					berTemp = 0xFFFF;//Overflow
				}
				else
				{
					berTemp = (uint16_t)calTemp;
					berTemp |= (24 + s) << 11;
				}
				break;
			}
		}
	}
	//Update Double Current BER Value 
	//*double_address = calTemp;
	
	return _16bit_swap(berTemp); 
}


void CDB_PM_Temp_Histogram_init(void)
{
	_CDB_PM_TEMP_HISTOGRAM* pAddress;	//the PM object address
		
	pAddress = (uint8_t*)&(CDB_M.Temp_Histogram);
	memset( pAddress, 0x00, sizeof(CDB_M.Temp_Histogram) );	//clean
	
#if CDB_CMD_290_SAVE_DATA
	#if Outer_EEPROM
	 	EEPROM_READ( CDB_TEMPERATURE_HISTOGRAM_DATA_addr, (uint8_t*)&CDB_M.Temp_Histogram, sizeof(CDB_M.Temp_Histogram));
	#else
	 	memcpy((uint8_t*)&CDB_M.Temp_Histogram, (uint8_t*)CDB_TEMPERATURE_HISTOGRAM_DATA_addr, sizeof(CDB_M.Temp_Histogram));
	#endif
#endif

	//force update once
	CDB_PM_Temp_Histogram_update();
}

void CDB_PM_Temp_Histogram_update(void)
{
	uint8_t bins_index;
	
	if(CDB_TCC_Flag.F_CDB_PM_Temp_HIST)
	{
		CDB_TCC_Flag.F_CDB_PM_Temp_HIST = 0;
	
		//total timer counter +1 (unit = second)
		CDB_M.Temp_Histogram.Total_Counter = _32bit_swap(_32bit_swap(CDB_M.Temp_Histogram.Total_Counter) + 1);
		//update the 10C bins
		//hints: offset 15C for calculate as array index
		//
		bins_index = (uint16_t)((((float)((int16_t)_16bit_swap(*(CDB_PM_Current_Address_index[sel_DD_Temp])))/256)+14.9999)/10);
		CDB_M.Temp_Histogram.bins[bins_index] = _32bit_swap( _32bit_swap(CDB_M.Temp_Histogram.bins[bins_index]) + 1);
	}
}



