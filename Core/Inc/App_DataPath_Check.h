/*
 * App_DataPath_Check.h
 *
 * Created: 2021/7/23 上午 11:15:45
 *  Author: Eric_Lu
 */ 


#ifndef APP_DATAPATH_CHECK_H_
#define APP_DATAPATH_CHECK_H_

#define CHECK_DATARATE_ALL_SAME 1	//Check APP data rate all same for one DSP.
#define DataPath_Weight_check		0x07

#define NO_STATUS             0x00
#define ACCEPTED              0x01
#define UNKNOWN               0x02
#define INVALID_CODE          0x03
#define INVALID_COMBO         0x04
#define INVALID_SI            0x05
#define IN_USE                0x06
#define INCOMPLETE_LANE_INFO  0x07
#define InProgress            0x0C


typedef enum
{	
	_25G_PAM 	= 0,
	_25G_NRZ 	= 1,
 	_10G_NRZ 	= 2,
	_50G_PAM	= 3,
	_100G_PAM	= 4,
	Unused	 = 0xFF,
}HOST_BAUD_RATE;


typedef struct
{
	uint8_t APP_Control_Set;
	uint8_t APPSel;					//AppSel code
	uint8_t DataPath_Start;			//DataPath通道位置
	uint8_t EC;						//Explicit Control
	uint8_t Lane_Width;				//DataPath寬度
	uint8_t Lane_Weights;			//DataPath比重 = 8 /  Lane_Width;
									/*Width 8 : 1/per Lane
									  Width 4 : 2/per Lane
									  Width 2 : 4/per Lane
									  Width 1 : 8/per Lane
									  最終加總為8的倍數才正確*/
									
	HOST_BAUD_RATE Data_Rate_Type;	//速率
	
	uint8_t ErrorCode;
	
	uint8_t Active_Group;
			
}Application_Control_Set;

extern Application_Control_Set  App_Set[8];
//e_plr_protocol_mode Application_protocol_check(uint8_t appCode);
uint8_t App_Error_Check(uint8_t channel); //Invalid code
uint8_t Invalid_Combo_Error_Check(uint8_t channel); //Invalid Combo
uint8_t SI_Error_Check(uint8_t channel, uint8_t checkByte, uint8_t checkLane);//Invalid SI
uint8_t GetAppSelCount(uint8_t appCode);

uint16_t Apply_DPInit_CheckSetValid(uint8_t apply_Init);
uint8_t Apply_Immediate_CheckSetValid(uint8_t apply_Immediate);





#endif /* APP_DATAPATH_CHECK_H_ */
