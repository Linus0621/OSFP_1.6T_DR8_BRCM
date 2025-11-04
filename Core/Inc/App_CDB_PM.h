/*
 * App_CDB_PM.h
 *
 * Created: 2020/11/5 上午 09:46:50
 *  Author: Rick_Chen
 */ 


#ifndef APP_CDB_PM_H_
#define APP_CDB_PM_H_
#include "All_Include.h"


typedef enum
{
	CDB_PM_LPL = 0x00,
	CDB_PM_EPL = 0x01,

}_CDB_PM_LPL_EPL_Return_way;

//This is for timer flag
typedef struct
{
	uint8_t F_VDM;
	uint8_t F_CDB_PM_all;
	uint8_t F_CDB_PM_5DDMI_AUX;	//for Temp,Vcc,TxP,TxB,RxP,AUX1,AUX2,AUX3
	uint8_t F_CDB_PM_PAM;		//for others data from DSP : LTP,BER,ERROR FRAM
	uint8_t F_CDB_PM_Temp_HIST;
	uint8_t F_CDB_0109_delay_1s;
	uint8_t F_DSP_CMIS_HOST_PRBS;
	uint8_t F_DSP_CMIS_LINE_PRBS;
	uint8_t F_DSP_BER;
}Global_Counter_Flag;

typedef enum
{
	CDB_PM_5DDMI_AUX = 0x00,
	CDB_PM_PAM = 0x01,

}_CDB_PM_Sel_Flag;


//this is for object item min/Avg/Max/Curr define value type 
typedef union
{
	//union
	//{
	uint16_t array_size[12];
	struct
	{
		uint16_t uMin;
		uint16_t uAvg;
		uint16_t uMax;
		uint16_t uCurr;
		uint64_t uSum;
		uint64_t uCount;
	};
	struct
	{
		int16_t sMin;
		int16_t sAvg;
		int16_t sMax;
		int16_t sCurr;
		int64_t sSum;
		int64_t sCount;
	};
	//};

}_CDB_PM_Value;

typedef struct
{
	uint32_t Total_Counter;	//[140-143] Total Seconds
	uint32_t bins[11];		//[144-187] each Seconds , [11] bins
}_CDB_PM_TEMP_HISTOGRAM;

//Thsi is for each monitor item
typedef struct
{
	uint8_t			Mode;				//for record if it is independent, 0=default=independent, 1=linked
	uint64_t		Total_Counter;
	_CDB_PM_Value	Cal_value;			//for temporary calculate use, for swap value
	_CDB_PM_Value	DD_Temp;			//for CMD_0210/0211
	_CDB_PM_Value	DD_Vcc;				//for CMD_0210/0211
	_CDB_PM_Value	DD_Aux1;			//for CMD_0210/0211 x
	_CDB_PM_Value	DD_Aux2;			//for CMD_0210/0211 x
	_CDB_PM_Value	DD_Aux3;			//for CMD_0210/0211 x
	_CDB_PM_Value	PAM_Host_SNR[8];	//for CMD_0212/0213 x
	_CDB_PM_Value	PAM_Host_LTP[8];	//for CMD_0212/0213	x
	_CDB_PM_Value	PAM_Host_BER[8];	//for CMD_0212/0213 x
	_CDB_PM_Value	PAM_Line_SNR[8];	//for CMD_0214/0215
	_CDB_PM_Value	PAM_Line_LTP[8];	//for CMD_0214/0215 x
	_CDB_PM_Value	DD_TxB[8];			//for CMD_0214/0215
	_CDB_PM_Value	DD_TxP[8];			//for CMD_0214/0215
	_CDB_PM_Value	DD_RxP[8];			//for CMD_0214/0215
	_CDB_PM_Value	PerLaneTemp[8];		//for CMD_0214/0215	//reserve x
	_CDB_PM_Value	PAM_ErroredFramRate[8];	//for CMD_0216/0217 x
	_CDB_PM_Value	PAM_Line_BER[8];	//for CMD_0216/0217 x
	_CDB_PM_Value	End;
	_CDB_PM_TEMP_HISTOGRAM	Temp_Histogram;	//for CMD_0290
}CDB_Monitor;

//This is for item select
typedef enum
{
	sel_DD_Temp		= 0,		//for CMD_0210/0211
	sel_DD_Vcc		= 1,		//for CMD_0210/0211
	sel_DD_Aux1		= 2,		//for CMD_0210/0211 x
	sel_DD_Aux2		= 3,		//for CMD_0210/0211 x
	sel_DD_Aux3		= 4,		//for CMD_0210/0211 x
	sel_PAM_Host_SNR= 5,		//for CMD_0212/0213 x
	sel_PAM_Host_LTP= 13,		//for CMD_0212/0213	x
	sel_PAM_Host_BER= 21,		//for CMD_0212/0213 x
	sel_PAM_Line_SNR= 29,		//for CMD_0214/0215
	sel_PAM_Line_LTP= 37,		//for CMD_0214/0215 x
	sel_DD_TxB		= 45,				//for CMD_0214/0215
	sel_DD_TxP		= 53,				//for CMD_0214/0215
	sel_DD_RxP		= 61,				//for CMD_0214/0215
	sel_PerLaneTemp	= 69,		//for CMD_0214/0215	//reserve x
	sel_PAM_ErroredFramRate	= 77,//for CMD_0216/0217 x
	sel_PAM_Line_BER= 85,		//for CMD_0216/0217 x
	sel_End			= 93		//end of Sel
}CDB_PM_Fun_Sel;




extern 	Global_Counter_Flag			CDB_TCC_Flag;
extern  CDB_Monitor					CDB_M;
extern  CDB_Monitor					CDB_M_RT;
extern  uint8_t						CDB_PM_Fun_Sel_array[128];


void CDB_PM_Mode_init(void);
void CDB_PM_each_item_init(CDB_PM_Fun_Sel CDB_PM_Sel);
void CDB_PM_all_item_init(void);
void CDB_PM_current_value_address_init(void);

void CDB_PM_itam_update(_CDB_PM_Sel_Flag Sel);
void CDB_PM_all_item_update(void);
void CDB_PM(CDB_PM_Fun_Sel CDB_PM_Sel);
int8_t CDB_PM_F16_Compare(uint16_t data_1, uint16_t data_2);
uint16_t CDB_PM_F16_avg(uint16_t* uSum_temporar, uint16_t uCurr_temporary, uint64_t uCount);
uint16_t BER_Format_Double(double BER_value);

void CDB_PM_Temp_Histogram_update(void);

void CDB_PM_Temp_Histogram_init(void);


#endif /* APP_CDB_PM_H_ */
