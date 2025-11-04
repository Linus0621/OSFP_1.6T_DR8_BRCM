/***********************************************************************************
 *  Copyright (C) 2017 Applied Optoelectronics, Inc., All Rights Reserved.
 *
 *  This is unpublished proprietary source code of APPLIED OPTOELECTRONICS, INC.
 *  The copyright notice above does not evidence any actual or intended publication
 *  of such source code.
 *  
 *  THIS SOURCE CODE IS THE PROPERTY OF APPLIED OPTOELECTRONICS, INC.-TAIWAN BRANCH
 *  AND SHALL NOT BE REPRODUCED OR USED WITHOUT PERMISSION.
 *
 * FILE NAME:
 *   Alarms_Warns.c
 * DESCRIPTION:
 *   This file has the following functions
 *   A. Initialization of 100G SR4 (Beta) module.
 *   B. State Machine for 100G SR4 (Beta) module
 * HISTORY:
 *   2015.5.28        Coffic Liang         Created
 *   2015.5.28        Coffic Liang         Updated
 *   2017.7.27        Clive & Jason        Updated
 *
*************************************************************************************/

#include "All_Include.h"

uint8_t PowerLatch[4];
uint8_t combineLatch;


void UpdateIntLStatus(void)
{
#if !DURATION_TEST
	__disable_irq();
      
	//Set bit to Low
	LOWER_MEMORY.STATUS[1] &= ~BIT0;

	//Set IntL = LOW
	INTL_ASRT;
#endif
}

uint8_t CheckFlagAllowed(uint8_t allowState)
{
    //allowState bit[3]:DATA_PATH_ACTIVATED, bit[2]:DATA_PATH_DEINIT,
    //           bit[1]:DATA_PATH_INIT,      bit[0]:DATA_PATH_DEACTIVATED,
    uint8_t Allowed = 0, Channel;
    
    for(Channel=0; Channel<CHANNEL_NUM; Channel++)
		{
			switch((PAGE11_MEMORY.DATAPATH_STATE[Channel >> 1] >> ((Channel & 0x01) << 2)) & 0x0F)
			{
				case DATA_PATH_ACTIVATED:
					if(allowState & ALLOW_DATA_PATH_ACTIVATED)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_DEACTIVATED:
					if(allowState & ALLOW_DATA_PATH_DEACTIVATED)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_INIT:
					if(allowState & ALLOW_DATA_PATH_INIT)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_DEINIT:
					if(allowState & ALLOW_DATA_PATH_DEINIT)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_Tx_Turn_On:
					if(allowState & ALLOW_DATA_PATH_Tx_Turn_On)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_Tx_Turn_Off:
					if(allowState & ALLOW_DATA_PATH_Tx_Turn_Off)
						Allowed |= 0x01 << Channel;
					break;
				case DATA_PATH_Initialized:
					if(allowState & ALLOW_DATA_PATH_Initialized)
						Allowed |= 0x01 << Channel;
					break;
				default:
					break;
			}
    }
    
    return Allowed;
}

uint8_t CheckVDMFlagAllowed(uint8_t Channel, uint8_t allowState)
{
    //allowState bit[3]:DATA_PATH_ACTIVATED, bit[2]:DATA_PATH_DEINIT,
    //           bit[1]:DATA_PATH_INIT,      bit[0]:DATA_PATH_DEACTIVATED,
    uint8_t Allowed = 0, check_CH;
    
    for(check_CH=0; check_CH<2; check_CH++)
		{
			switch((PAGE11_MEMORY.DATAPATH_STATE[Channel >> 1] >> ((Channel & 0x01) << 2)) & 0x0F)
			{
				case DATA_PATH_ACTIVATED:
					if(allowState & ALLOW_DATA_PATH_ACTIVATED)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_DEACTIVATED:
					if(allowState & ALLOW_DATA_PATH_DEACTIVATED)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_INIT:
					if(allowState & ALLOW_DATA_PATH_INIT)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_DEINIT:
					if(allowState & ALLOW_DATA_PATH_DEINIT)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_Tx_Turn_On:
					if(allowState & ALLOW_DATA_PATH_Tx_Turn_On)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_Tx_Turn_Off:
					if(allowState & ALLOW_DATA_PATH_Tx_Turn_Off)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				case DATA_PATH_Initialized:
					if(allowState & ALLOW_DATA_PATH_Initialized)
						Allowed |= 0x0F << (check_CH << 2);
					break;
				default:
					break;
			}
			Channel++;
    }
    
    return Allowed;
}


void CDR_RX_LOL(uint8_t Latch)
{
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[30] & BIT2)){//Implement when Page01h Byte158 bit[2] is 1.
		PAGE11_MEMORY.L_RX_CDRLOL = 0;
		MSA_FLAG.RxLolStatus = 0;
		return;
    }
#endif
    
    //CMIS4.0 ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    Latch &= CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
   
    
    //GP_REG11 is used by CDRLOL
    MSA_FLAG.RxLolStatus = Latch;

    //combineLatch = Latch & (~PAGE10_MEMORY.M_RX_CDRLOL);
    
    __disable_irq();
    PAGE11_MEMORY.L_RX_CDRLOL |= Latch;
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(Latch)
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
#endif
    __enable_irq();

    
    CheckMask(PAGE11_MEMORY.L_RX_CDRLOL, RX_CDRLOL_INT, PAGE10_MEMORY.M_RX_CDRLOL);
}
void CDR_TX_LOL(uint8_t Latch)
{
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[29] & BIT2)){//Implement when Page01h Byte157 bit[2] is 1.
		PAGE11_MEMORY.L_TX_CDRLOL = 0;
		MSA_FLAG.TxLolStatus = 0;
		return;
    }
#endif
        
    //CMIS4.0 ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    Latch &= CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
   
    //GP_REG11 is used by CDRLOL
    MSA_FLAG.TxLolStatus = Latch;

    //combineLatch = Latch & (~PAGE10_MEMORY.M_TX_CDRLOL);
      
    __disable_irq();
    PAGE11_MEMORY.L_TX_CDRLOL |= Latch;
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(Latch)
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
#endif
	__enable_irq();
    
    
    CheckMask(PAGE11_MEMORY.L_TX_CDRLOL, TX_CDRLOL_INT, PAGE10_MEMORY.M_TX_CDRLOL);
}

void RX_LOS(uint8_t Latch)
{
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[30] & BIT1))//Implement when Page01h Byte158 bit[1] is 1. 
	{
		PAGE11_MEMORY.L_RX_LOS = 0;
		MSA_FLAG.RxLosStatus = 0;
		return;
    }
#endif
    
    if(CALIB_GB.LOSSelect)	//if LOSSelect = 1, FW judge RxLos by RSSI
       Latch = MSA_FLAG.RxLosStatus;
        
    //CMIS4.0 ALLOW: ALL Module States need check Rx Los A/W
    Latch &= CheckFlagAllowed(ALLOW_ALL);
   
    //GP_REG10 MSB is used by RX_LOS
    MSA_FLAG.RxLosStatus = Latch;
    
    //combineLatch = Latch & (~PAGE10_MEMORY.M_RX_LOS);
    
    __disable_irq();
    PAGE11_MEMORY.L_RX_LOS |= Latch;
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(Latch)
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
#endif  
	__enable_irq();

    
    CheckMask(PAGE11_MEMORY.L_RX_LOS, RX_LOS_INT, PAGE10_MEMORY.M_RX_LOS);
}

void TX_LOS(uint8_t Latch)
{
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[29] & BIT1)){//Implement when Page01h Byte157 bit[1] is 1. 
		PAGE11_MEMORY.L_TX_LOS = 0;
		MSA_FLAG.TxLosStatus = 0;
		return;
    }
#endif
    
        
    //CMIS4.0 ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    Latch &= CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
   
    //GP_REG7 MSB is used by TX_LOS
    MSA_FLAG.TxLosStatus = Latch;
    
    //combineLatch = Latch & (~PAGE10_MEMORY.M_TX_LOS);
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_LOS |= Latch;
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(Latch)
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
#endif
	__enable_irq();

    
    CheckMask(PAGE11_MEMORY.L_TX_LOS, TX_LOS_INT, PAGE10_MEMORY.M_TX_LOS);
}

/*---------------------------*/
/** Tx Fault implement      **/
/** Read from status flag   **/
/*---------------------------*/
void ReadTXFault(void)
{
    uint8_t Latch = 0, channel;

#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[29] & BIT0)){//Implement when Page01h Byte157 bit[0] is 1. 
		PAGE11_MEMORY.L_TX_FAULT = 0;
		MSA_FLAG.TxFaultStatus = 0;
		return;
    }
#endif
   
    uint16_t AlarmHigh = _16bit_swap(PAGE02_MEMORY.T_TX_BIAS_H_ALARM);
    //uint16_t AlarmLow = _16bit_swap(PAGE03_MEMORY.TX_BIAS_LOW_ALARM);
      
    for(channel=0;channel<CHANNEL_NUM;channel++)
      if(_16bit_swap(PAGE11_DDMI.TX_BIAS_CURR[channel]) > AlarmHigh)
        Latch |= (0x01 << channel);
        
    //GP_REG9 is used by TxFault
    MSA_FLAG.TxFaultStatus = Latch;
	
    //CMIS4.0 ALLOW: ALL States
    Latch &= CheckFlagAllowed(ALLOW_ALL);
	
    //combineLatch = Latch & (~PAGE10_MEMORY.M_TX_FAULT);
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_FAULT |= Latch;
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(Latch)
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
#endif
	__enable_irq();

    
    CheckMask(PAGE11_MEMORY.L_TX_FAULT, TX_FAULT_INT, PAGE10_MEMORY.M_TX_FAULT);
}

void TempAlarmWarnsCheck(void)
{
    uint8_t Latch = 0;
    
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)){//Implement when Page01h Byte159 bit[0] is 1. 
		LOWER_MEMORY.L_VCC_TEMP &= 0xF0;
		MSA_FLAG.VccTempStatus &= 0xF0;
		return;
    }
#endif

    int16_t Temperature = (int16_t)_16bit_swap((uint16_t)LOWER_DDMI.TEMPERATURE);
    
    if(Temperature > (int16_t)_16bit_swap(PAGE02_MEMORY.T_TEMP_H_ALARM))
        Latch |= BIT0;

    if(Temperature < (int16_t)_16bit_swap(PAGE02_MEMORY.T_TEMP_L_ALARM))
        Latch |= BIT1;

    if(Temperature > (int16_t)_16bit_swap(PAGE02_MEMORY.T_TEMP_H_WARN))
        Latch |= BIT2;

    if(Temperature < (int16_t)_16bit_swap(PAGE02_MEMORY.T_TEMP_L_WARN))
        Latch |= BIT3;

    
    //GP_REG6 is used by Temperature
    MSA_FLAG.VccTempStatus &= 0xF0;
    MSA_FLAG.VccTempStatus |= Latch;

	__disable_irq();
    LOWER_MEMORY.L_VCC_TEMP |= Latch;
	__enable_irq();

    
    CheckMask(LOWER_MEMORY.L_VCC_TEMP, VCC_TEMP_INT, LOWER_MEMORY.M_VCC_TEMP);
}

void VccAlarmWarnsCheck(void)
{
    uint8_t Latch = 0;    
    
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT1)){//Implement when Page01h Byte159 bit[1] is 1. 
		LOWER_MEMORY.L_VCC_TEMP &= 0x0F;
		MSA_FLAG.VccTempStatus &= 0x0F;
		return;
    }
#endif

    uint16_t VDD = _16bit_swap(LOWER_DDMI.VCC);
    
    if(VDD > _16bit_swap(PAGE02_MEMORY.T_VCC_H_ALARM))
        Latch |= BIT4;
    
    if(VDD < _16bit_swap(PAGE02_MEMORY.T_VCC_L_ALARM))
        Latch |= BIT5;
 
    if(VDD > _16bit_swap(PAGE02_MEMORY.T_VCC_H_WARN))
        Latch |= BIT6;
    
    if(VDD < _16bit_swap(PAGE02_MEMORY.T_VCC_L_WARN))
        Latch |= BIT7;
 
    
    //GP_REG6 is used by VCC
    MSA_FLAG.VccTempStatus &= 0x0F;
    MSA_FLAG.VccTempStatus |= Latch;
	
	__disable_irq();
    LOWER_MEMORY.L_VCC_TEMP |= Latch;
	__enable_irq();

    CheckMask(LOWER_MEMORY.L_VCC_TEMP, VCC_TEMP_INT, LOWER_MEMORY.M_VCC_TEMP);
}

void CheckMask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue)
{ 
    if(LatchValue & (~maskValue))
		{
			UpdateIntLStatus();
				
			//Set Error bit
			MSA_FLAG.allLatchSum[0] |= setBit;
				
			//Enable Global Interrupt
			__enable_irq();
    }
}

void CheckPRBSMask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue)
{
	uint8_t latch = LatchValue & (~maskValue);
	
	if(latch)
	{
		UpdateIntLStatus();
		
		//Set Error bit
		MSA_FLAG.allLatchSum[2] |= setBit;
		
		//Enable Global Interrupt
		__enable_irq();
	}
}

void CheckPowerLatch(uint8_t channel, uint16_t value, uint16_t threshold[])
{
	uint8_t checkBit = 0x01 << channel;
    value = _16bit_swap(value);
    
    if(value > _16bit_swap(threshold[0]))//HIGH_ALARM
		PowerLatch[0] |= checkBit;
    if(value < _16bit_swap(threshold[1]))//LOW_ALARM
		PowerLatch[1] |= checkBit;
    if(value > _16bit_swap(threshold[2]))//HIGH_WARN
		PowerLatch[2] |= checkBit;
    if(value < _16bit_swap(threshold[3]))//LOW_WARN
		PowerLatch[3] |= checkBit;
}
       
void CheckPowerMask(uint8_t NowLatch[], uint16_t setBit, uint8_t maskAddress[])
{ 
    uint8_t i;
  
    for(i=0;i<4;i++){
		if(NowLatch[i] & (~maskAddress[i]))
		{
			UpdateIntLStatus();

			//Set Error bit
			MSA_FLAG.allLatchSum[1] |= setBit;
        
			//Enable Global Interrupt
			__enable_irq();
		}
		setBit <<= 1;
    }
}

void LatchRxPower(uint8_t channel)
{
    uint8_t allowed, checkBits;
    
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT2)){//Implement when Page01h Byte160 bit[2] is 1.
		memset(&PAGE11_MEMORY.L_RX_POWER_H_ALARM, 0, 4);
		memset(MSA_FLAG.RxPowerStatus, 0, 4);
		return;
    }
#endif
    
    memset(PowerLatch, 0, 4);
    CheckPowerLatch(channel, PAGE11_DDMI.RX_POWER[channel], &PAGE02_MEMORY.T_RX_POWER_H_ALARM);
    CheckPowerLatch(channel + 1, PAGE11_DDMI.RX_POWER[channel + 1], &PAGE02_MEMORY.T_RX_POWER_H_ALARM);
        
    //CMIS4.0 Rx Input High ALLOW: ALL States
    allowed = CheckFlagAllowed(ALLOW_ALL);
    PowerLatch[0] &= allowed;
    PowerLatch[2] &= allowed;
	
    //CMIS4.0 Rx Input Low ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    allowed = CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
    PowerLatch[1] &= allowed;
    PowerLatch[3] &= allowed;


	checkBits = ~(0x03 << channel);
	for(uint8_t i=0; i<4; i++)
		MSA_FLAG.RxPowerStatus[i] = (MSA_FLAG.RxPowerStatus[i] & checkBits) | PowerLatch[i];


    //combineLatch = (PowerLatch[0] & (~PAGE10_MEMORY.M_RX_POWER_H_ALARM));
    //combineLatch |= (PowerLatch[2] & (~PAGE10_MEMORY.M_RX_POWER_H_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_RX_POWER_H_ALARM |= PowerLatch[0];
    PAGE11_MEMORY.L_RX_POWER_H_WARN |= PowerLatch[2];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[0] | PowerLatch[2])
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[0] | PowerLatch[2];	//v11.17
#endif
	
    __enable_irq();
 
    //combineLatch = (PowerLatch[1] & (~PAGE10_MEMORY.M_RX_POWER_L_ALARM));
    //combineLatch |= (PowerLatch[3] & (~PAGE10_MEMORY.M_RX_POWER_L_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_RX_POWER_L_ALARM |= PowerLatch[1];
    PAGE11_MEMORY.L_RX_POWER_L_WARN |= PowerLatch[3];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[1] | PowerLatch[3])
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[1] | PowerLatch[3];	//v11.17
#endif

	
    __enable_irq();

    
    CheckPowerMask(&PAGE11_MEMORY.L_RX_POWER_H_ALARM, RXP_H_A_INT, &PAGE10_MEMORY.M_RX_POWER_H_ALARM);
}

void LatchTxBias(uint8_t channel)
{
    uint8_t allowed, checkBits;
    
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT0)){//Implement when Page01h Byte160 bit[0] is 1.
			memset(&PAGE11_MEMORY.L_TX_BIAS_H_ALARM, 0, 4);
			memset(MSA_FLAG.TxBiasStatus, 0, 4);
			return;
    }
#endif
    
    memset(PowerLatch, 0, 4);
    CheckPowerLatch(channel, PAGE11_DDMI.TX_BIAS_CURR[channel], &PAGE02_MEMORY.T_TX_BIAS_H_ALARM);
    CheckPowerLatch(channel + 1, PAGE11_DDMI.TX_BIAS_CURR[channel + 1], &PAGE02_MEMORY.T_TX_BIAS_H_ALARM);
            
    //CMIS4.0 Tx Bias High ALLOW: ALL States
    allowed = CheckFlagAllowed(ALLOW_ALL);
    PowerLatch[0] &= allowed;
    PowerLatch[2] &= allowed;
	
    //CMIS4.0 Tx Input Low ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    allowed = CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
    PowerLatch[1] &= allowed;
    PowerLatch[3] &= allowed;
    
    
	checkBits = ~(0x03 << channel);
	for(uint8_t i=0; i<4; i++)
		MSA_FLAG.TxBiasStatus[i] = (MSA_FLAG.TxBiasStatus[i] & checkBits) | PowerLatch[i];
        

    //combineLatch = (PowerLatch[0] & (~PAGE10_MEMORY.M_TX_BIAS_H_ALARM));
    //combineLatch |= (PowerLatch[2] & (~PAGE10_MEMORY.M_TX_BIAS_H_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_BIAS_H_ALARM |= PowerLatch[0];
    PAGE11_MEMORY.L_TX_BIAS_H_WARN |= PowerLatch[2];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[0] | PowerLatch[2])
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[0] | PowerLatch[2];	//v11.17
#endif
	    __enable_irq();
    
    
    //combineLatch = (PowerLatch[1] & (~PAGE10_MEMORY.M_TX_BIAS_L_ALARM));
    //combineLatch |= (PowerLatch[3] & (~PAGE10_MEMORY.M_TX_BIAS_L_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_BIAS_L_ALARM |= PowerLatch[1];
    PAGE11_MEMORY.L_TX_BIAS_L_WARN |= PowerLatch[3];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[1] | PowerLatch[3])
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[1] | PowerLatch[3];	//v11.17
#endif
	
    __enable_irq();

    
    CheckPowerMask(&PAGE11_MEMORY.L_TX_BIAS_H_ALARM, TXB_H_A_INT, &PAGE10_MEMORY.M_TX_BIAS_H_ALARM);
}

void LatchTxPower(uint8_t channel)
{
    uint8_t allowed, checkBits;
    
#if !CUSTOMIZABLE_A0
    if(!(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT1)){//Implement when Page01h Byte160 bit[1] is 1.
		memset(&PAGE11_MEMORY.L_TX_POWER_H_ALARM, 0, 4);
		memset(MSA_FLAG.TxPowerStatus, 0, 4);
		return;
    }
#endif
     
    memset(PowerLatch, 0, 4);
    CheckPowerLatch(channel, PAGE11_DDMI.TX_POWER[channel], &PAGE02_MEMORY.T_TX_POWER_H_ALARM);
    CheckPowerLatch(channel + 1, PAGE11_DDMI.TX_POWER[channel + 1], &PAGE02_MEMORY.T_TX_POWER_H_ALARM);
    
    //CMIS4.0 Tx Bias High ALLOW: ALL States
    allowed = CheckFlagAllowed(ALLOW_ALL);
    PowerLatch[0] &= allowed;
    PowerLatch[2] &= allowed;
	
    //CMIS4.0 Rx Input Low ALLOW: DataPathActivated, DataPath Initialized, DataPath TxTurnOn, DataPath TxTurnOff
    allowed = CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off);
    PowerLatch[1] &= allowed;
    PowerLatch[3] &= allowed;
    

	checkBits = ~(0x03 << channel);
	for(uint8_t i=0; i<4; i++)
		MSA_FLAG.TxPowerStatus[i] = (MSA_FLAG.TxPowerStatus[i] & checkBits) | PowerLatch[i];

    //combineLatch = (PowerLatch[0] & (~PAGE10_MEMORY.M_TX_POWER_H_ALARM));
    //combineLatch |= (PowerLatch[2] & (~PAGE10_MEMORY.M_TX_POWER_H_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_POWER_H_ALARM |= PowerLatch[0];  
    PAGE11_MEMORY.L_TX_POWER_H_WARN |= PowerLatch[2];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[0] | PowerLatch[2])
	LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[0] | PowerLatch[2];	//v11.17
#endif

    __enable_irq();
    
    
    //combineLatch = (PowerLatch[1] & (~PAGE10_MEMORY.M_TX_POWER_L_ALARM));
    //combineLatch |= (PowerLatch[3] & (~PAGE10_MEMORY.M_TX_POWER_L_WARN));
    
    __disable_irq();
    PAGE11_MEMORY.L_TX_POWER_L_ALARM |= PowerLatch[1];  
    PAGE11_MEMORY.L_TX_POWER_L_WARN |= PowerLatch[3];
    //LOWER_MEMORY.BankLane[0] |= combineLatch;
#if CMIS5_0
	if(PowerLatch[1] | PowerLatch[3])
		LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
#else
	LOWER_MEMORY.BankLane[0] |= PowerLatch[1] | PowerLatch[3];	//v11.17
#endif

    __enable_irq();

    
    CheckPowerMask(&PAGE11_MEMORY.L_TX_POWER_H_ALARM, TXP_H_A_INT, &PAGE10_MEMORY.M_TX_POWER_H_ALARM);
}


//CMIS4.1 Rx output status
void LatchRxStatusChanged(void)
{
#if CMIS4_1
	uint8_t valid_channel = ((~PAGE10_MEMORY.RX_DISABLE) & MSA_FLAG.HTxStatus);//1:valid 0:invalid
	uint8_t allowed;	
	
	if(LOWER_MEMORY.VERSION_ID < 0x41)//If A0 CMIS version lower than CMIS 4.1, do not update this flag. 
	{
		PAGE11_MEMORY.OutputStatusRx = 0;
		PAGE11_MEMORY.OutputStatusChangedFlagRx = 0;
		return ;
	}
	
	allowed = CheckFlagAllowed(ALLOW_DATA_PATH_ACTIVATED | ALLOW_DATA_PATH_Initialized | ALLOW_DATA_PATH_Tx_Turn_On | ALLOW_DATA_PATH_Tx_Turn_Off | ALLOW_DATA_PATH_DEACTIVATED);
	
	uint8_t Latch = MSA_FLAG.OutputStatusRx ^ valid_channel;
	Latch &= allowed;
	MSA_FLAG.RxOutputStatusChanged = Latch;
	MSA_FLAG.OutputStatusRx = valid_channel;	

	
	__disable_irq();
	PAGE11_MEMORY.OutputStatusRx = valid_channel; //1:�}�� 0:����
	PAGE11_MEMORY.OutputStatusChangedFlagRx |= Latch;
	#if CMIS5_0
		if(Latch)
			LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
	#else
		LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
	#endif
	__enable_irq();
	
	CheckMask(PAGE11_MEMORY.OutputStatusChangedFlagRx, RX_OUTPUT_STATUS_CHANGED_INT, PAGE10_MEMORY.M_RX_OUTPUT_STATUS_CHANGED);
#endif
}

#if CMIS5_0
void TxOutputStatus(uint8_t txdisable)
{
	uint8_t Tx_temp = 0;

	Tx_temp = ~txdisable;// txdisable   : 1 = disable, reference : TxLOS(FW Lock) or Tx Disable or Tx Squelch/Force SQ.
						 // TxOutputStatus : 1 = valid output 

	//Tx_temp &= MSA_FLAG.LTxStatus;
	PAGE11_MEMORY.OutputStatusTx = Tx_temp;
}
#endif

void LatchAllSummary(void)
{
    uint8_t temp_p11 = 0, temp_p2C = 0, temp_p14 = 0, temp_summary = 0;
	
	//Page14h flag
	temp_p14 |= PAGE14_MEMORY.L_HostChkGatingComplete;
	temp_p14 |= PAGE14_MEMORY.L_MediaChkGatingComplete;
	temp_p14 |= PAGE14_MEMORY.L_HostGen_LOL;
	temp_p14 |= PAGE14_MEMORY.L_MediaGen_LOL;
	temp_p14 |= PAGE14_MEMORY.L_HostChk_LOL;
	temp_p14 |= PAGE14_MEMORY.L_MediaChk_LOL;
	
	//v11.16 aad VDM parameter 1 , 8 lane SNR
	temp_p2C |= Page2Ch_And_bank0.VDM_Flag[0];
	temp_p2C |= Page2Ch_And_bank0.VDM_Flag[1];
	temp_p2C |= Page2Ch_And_bank0.VDM_Flag[2];
	temp_p2C |= Page2Ch_And_bank0.VDM_Flag[3];
	
	//2019.09.20 due to BankLane only 
	//v11.17remove mask
// 	const static uint8_t mask_empty[4] = {0};
	uint8_t mask_empty[4] = {0};
    temp_p11 = PAGE11_MEMORY.L_LANE_STATE_CHANGE;
    temp_p11 |= PAGE11_MEMORY.L_TX_FAULT;
    temp_p11 |= PAGE11_MEMORY.L_TX_LOS;
    temp_p11 |= PAGE11_MEMORY.L_TX_CDRLOL;
    temp_p11 |= LatchPowerSummary(&PAGE11_MEMORY.L_TX_BIAS_H_ALARM, mask_empty);
    temp_p11 |= LatchPowerSummary(&PAGE11_MEMORY.L_TX_POWER_H_ALARM, mask_empty);
    temp_p11 |= PAGE11_MEMORY.L_RX_LOS;
    temp_p11 |= PAGE11_MEMORY.L_RX_CDRLOL;
    temp_p11 |= LatchPowerSummary(&PAGE11_MEMORY.L_RX_POWER_H_ALARM, mask_empty);
#if CMIS4_1	
	temp_p11 |= PAGE11_MEMORY.OutputStatusChangedFlagRx;//CMIS4.1 Rx output status
#endif	

#if CMIS5_0
	if(temp_p11)
		temp_summary |= FlagsSummaryPage11h;
	if(temp_p14)
		temp_summary |= FlagsSummaryPage14h;
	if(temp_p2C)
		temp_summary |= FlagsSummaryPage2Ch;
	
#else
	temp_summary = temp_p11;
	
#endif

    LOWER_MEMORY.BankLane[0] = temp_summary;
}
uint8_t LatchPowerSummary(uint8_t Latch[], uint8_t maskAddress[])
{
    uint8_t i;
    unsigned temp = 0;
    
	for(i=0;i<4;i++)
		temp |= (Latch[i] & (~maskAddress[i]));
    
    return temp;
}

void ClearLowerFlags(uint8_t address, uint8_t *buf)
{
		if(address > READ_FLAG_END)//If out of flag area, leave the loop.
			return;
		
		
		switch(address){
			case 8:  //module state change
				LOWER_MEMORY.L_ModuleStateChange = (MSA_FLAG.stateChangeStatus >> 8 ) & ~0XC0;//clean CDB L-Flag  v11.16
				
				if(!((LOWER_MEMORY.L_ModuleStateChange & (~LOWER_MEMORY.M_ModuleStateChange)) & BIT0))
					MSA_FLAG.allLatchSum[0] &= ~MODULE_STATE_CHANGE_INT;

				if(!((LOWER_MEMORY.L_ModuleStateChange & (~LOWER_MEMORY.M_ModuleStateChange))& 0xC0))
					MSA_FLAG.allLatchSum[0] &= ~CDB_INT;
				break;
			
			case 9:  //VCC & Temperature
				LOWER_MEMORY.L_VCC_TEMP = MSA_FLAG.VccTempStatus;
			
				if(!(LOWER_MEMORY.L_VCC_TEMP & (~LOWER_MEMORY.M_VCC_TEMP)))
					MSA_FLAG.allLatchSum[0] &= ~VCC_TEMP_INT;

				break;
			
			default:
				break;
		}
		*(buf + address) = *((uint8_t *)&LOWER_MEMORY + address);

#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
		
		//Set IntL = High-z
		INTL_DASRT;
	}
#endif
	
}
void ClearPage11Flags(uint8_t address, uint8_t *buf)
{
		if(address > READ_PAGE11_FLAG_END)
			return;
		
		
		switch(address){
#if CMIS4_1	
			case OutputStatusChange_addr://CMIS4.1 Rx output status
				PAGE11_MEMORY.OutputStatusChangedFlagRx = MSA_FLAG.RxOutputStatusChanged;
				
				if(!(PAGE11_MEMORY.OutputStatusChangedFlagRx & (~PAGE10_MEMORY.M_RX_OUTPUT_STATUS_CHANGED)))
					MSA_FLAG.allLatchSum[0] &= ~RX_OUTPUT_STATUS_CHANGED_INT;
					
				break;
#endif
			
			case 134://Lane State change
				PAGE11_MEMORY.L_LANE_STATE_CHANGE = MSA_FLAG.stateChangeStatus;
			
				if(!(PAGE11_MEMORY.L_LANE_STATE_CHANGE & (~PAGE10_MEMORY.M_LANE_STATE_CHANGE)))
					MSA_FLAG.allLatchSum[0] &= ~LANE_STATE_CHANGE_INT;

				break;
			
			case 135://TX Fault
				PAGE11_MEMORY.L_TX_FAULT = MSA_FLAG.TxFaultStatus;
			
				if(!(PAGE11_MEMORY.L_TX_FAULT & (~PAGE10_MEMORY.M_TX_FAULT)))
					MSA_FLAG.allLatchSum[0] &= ~TX_FAULT_INT;

				break;
			
			case 136://TX_LOS
				PAGE11_MEMORY.L_TX_LOS = MSA_FLAG.TxLosStatus;
			
				if(!(PAGE11_MEMORY.L_TX_LOS & (~PAGE10_MEMORY.M_TX_LOS)))
					MSA_FLAG.allLatchSum[0] &= ~TX_LOS_INT;

				break;
			
			case 137://CDR TX LOL
				PAGE11_MEMORY.L_TX_CDRLOL = MSA_FLAG.TxLolStatus;
			
				if(!(PAGE11_MEMORY.L_TX_CDRLOL & (~PAGE10_MEMORY.M_TX_CDRLOL)))
					MSA_FLAG.allLatchSum[0] &= ~TX_CDRLOL_INT;

				break;
			
			case 139://TXP Power High Alarm 1-8
				PAGE11_MEMORY.L_TX_POWER_H_ALARM = MSA_FLAG.TxPowerStatus[0];
			
				if(!(PAGE11_MEMORY.L_TX_POWER_H_ALARM & (~PAGE10_MEMORY.M_TX_POWER_H_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~TXP_H_A_INT;

				break;
			
			case 140://TXP Power Low Alarm 1-8
				PAGE11_MEMORY.L_TX_POWER_L_ALARM = MSA_FLAG.TxPowerStatus[1];
			
				if(!(PAGE11_MEMORY.L_TX_POWER_L_ALARM & (~PAGE10_MEMORY.M_TX_POWER_L_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~TXP_L_A_INT;

				break;
			
			case 141://TXP Power High Warn 1-8
				PAGE11_MEMORY.L_TX_POWER_H_WARN = MSA_FLAG.TxPowerStatus[2];
			
				if(!(PAGE11_MEMORY.L_TX_POWER_H_WARN & (~PAGE10_MEMORY.M_TX_POWER_H_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~TXP_H_W_INT;

				break;
			
			case 142://TXP Power Low Warn 1-8
				PAGE11_MEMORY.L_TX_POWER_L_WARN = MSA_FLAG.TxPowerStatus[3];
			
				if(!(PAGE11_MEMORY.L_TX_POWER_L_WARN & (~PAGE10_MEMORY.M_TX_POWER_L_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~TXP_L_W_INT;

				break;
			
			case 143://TXB Tx Bias High Alarm 1-8
				PAGE11_MEMORY.L_TX_BIAS_H_ALARM = MSA_FLAG.TxBiasStatus[0];
			
				if(!(PAGE11_MEMORY.L_TX_BIAS_H_ALARM & (~PAGE10_MEMORY.M_TX_BIAS_H_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~TXB_H_A_INT;

				break;
			
			case 144://TXB Tx Bias Low Alarm 1-8
				PAGE11_MEMORY.L_TX_BIAS_L_ALARM = MSA_FLAG.TxBiasStatus[1];
			
				if(!(PAGE11_MEMORY.L_TX_BIAS_L_ALARM & (~PAGE10_MEMORY.M_TX_BIAS_L_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~TXB_L_A_INT;

				break;
			
			case 145://TXB Tx Bias High Warn 1-8
				PAGE11_MEMORY.L_TX_BIAS_H_WARN = MSA_FLAG.TxBiasStatus[2];
			
				if(!(PAGE11_MEMORY.L_TX_BIAS_H_WARN & (~PAGE10_MEMORY.M_TX_BIAS_H_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~TXB_H_W_INT;

				break;
			
			case 146://TXB Tx Bias Low Warn 1-8
				PAGE11_MEMORY.L_TX_BIAS_L_WARN = MSA_FLAG.TxBiasStatus[3];
			
				if(!(PAGE11_MEMORY.L_TX_BIAS_L_WARN & (~PAGE10_MEMORY.M_TX_BIAS_L_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~TXB_L_W_INT;

				break;
			
			case 147://RX_LOS
			PAGE11_MEMORY.L_RX_LOS = MSA_FLAG.RxLosStatus;
			
				if(!(PAGE11_MEMORY.L_RX_LOS & (~PAGE10_MEMORY.M_RX_LOS)))
					MSA_FLAG.allLatchSum[0] &= ~RX_LOS_INT;

				break;
			
			case 148://CDR RX LOL
				PAGE11_MEMORY.L_RX_CDRLOL = MSA_FLAG.RxLolStatus;
			
				if(!(PAGE11_MEMORY.L_RX_CDRLOL & (~PAGE10_MEMORY.M_RX_CDRLOL)))
					MSA_FLAG.allLatchSum[0] &= ~RX_CDRLOL_INT;

				break;
			
			case 149://RX Power High Alarm 1-8
				PAGE11_MEMORY.L_RX_POWER_H_ALARM = MSA_FLAG.RxPowerStatus[0];
			
				if(!(PAGE11_MEMORY.L_RX_POWER_H_ALARM & (~PAGE10_MEMORY.M_RX_POWER_H_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~RXP_H_A_INT;

				break;
			
			case 150://RX Power Low Alarm 1-8
				PAGE11_MEMORY.L_RX_POWER_L_ALARM = MSA_FLAG.RxPowerStatus[1];
			
				if(!(PAGE11_MEMORY.L_RX_POWER_L_ALARM & (~PAGE10_MEMORY.M_RX_POWER_L_ALARM)))
					MSA_FLAG.allLatchSum[1] &= ~RXP_L_A_INT;

				break;
			
			case 151://RX Power High Warn 1-8
				PAGE11_MEMORY.L_RX_POWER_H_WARN = MSA_FLAG.RxPowerStatus[2];
			
				if(!(PAGE11_MEMORY.L_RX_POWER_H_WARN & (~PAGE10_MEMORY.M_RX_POWER_H_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~RXP_H_W_INT;

				break;
			
			case 152://RX Power Low Warn 1-8
				PAGE11_MEMORY.L_RX_POWER_L_WARN = MSA_FLAG.RxPowerStatus[3];
			
				if(!(PAGE11_MEMORY.L_RX_POWER_L_WARN & (~PAGE10_MEMORY.M_RX_POWER_L_WARN)))
					MSA_FLAG.allLatchSum[1] &= ~RXP_L_W_INT;

				break;
			
			default:
				break;
		}
		*(buf + (address - 0x80)) = *((uint8_t *)&PAGE11_MEMORY + (address - 0x80));

	
#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
		
		//Set IntL = High-z
		INTL_DASRT;
	}
#endif

	LatchAllSummary();
}

void ClearPage14Flags(uint8_t address, uint8_t *buf)
{
		if(address > READ_PAGE14_FLAG_END)
			return;
			
						
		switch(address)
		{
			case 132://Loss of reference clock
					PAGE14_MEMORY.L_LossReferenceClock = MSA_FLAG.LossReferenceClockStatus;
		
					if(!(PAGE14_MEMORY.L_LossReferenceClock & (~PAGE13_MEMORY.M_LossReferenceClock)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_LOS_CLOCK_INT;

					break;
			
			case 134://Host side checker gating complete
					PAGE14_MEMORY.L_HostChkGatingComplete = MSA_FLAG.HostChkGatingStatus;
		
					if(!(PAGE14_MEMORY.L_HostChkGatingComplete & (~PAGE13_MEMORY.M_HostChkGatingComplete)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_CHK_GATE_INT;

					break;
			
			case 135://Media side checker gating complete
					PAGE14_MEMORY.L_MediaChkGatingComplete = MSA_FLAG.MediaChkGatingStatus;
		
					if(!(PAGE14_MEMORY.L_MediaChkGatingComplete & (~PAGE13_MEMORY.M_MediaChkGatingComplete)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_CHK_GATE_INT;

					break;
				
			case 136://Host side generator LOL
					PAGE14_MEMORY.L_HostGen_LOL = MSA_FLAG.HostGenLOLStatus;
				
					if(!(PAGE14_MEMORY.L_HostGen_LOL & (~PAGE13_MEMORY.M_HostGen_LOL)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_GEN_LOL_INT;

					break;
				
			case 137://Media side generator LOL
					PAGE14_MEMORY.L_MediaGen_LOL = MSA_FLAG.MediaGenLOLStatus;
				
					if(!(PAGE14_MEMORY.L_MediaGen_LOL & (~PAGE13_MEMORY.M_MediaGen_LOL)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_GEN_LOL_INT;

				break;
				
			case 138://Host side checker LOL
					PAGE14_MEMORY.L_HostChk_LOL = MSA_FLAG.HostChkLOLStatus;
				
					if(!(PAGE14_MEMORY.L_HostChk_LOL & (~PAGE13_MEMORY.M_HostChk_LOL)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_CHK_LOL_INT;

					break;
				
			case 139://Media side checker LOL
					PAGE14_MEMORY.L_MediaChk_LOL = MSA_FLAG.MediaChkLOLStatus;
				
					if(!(PAGE14_MEMORY.L_MediaChk_LOL & (~PAGE13_MEMORY.M_MediaChk_LOL)))
						MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_CHK_LOL_INT;

					break;
		
			default:
					break;
		}
		*(buf + (address - 0x80)) = *((uint8_t *)&PAGE14_MEMORY + (address - 0x80));

#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
		
		//Set IntL = High-z
		INTL_DASRT;
	}
#endif

	LatchAllSummary();
}


void AWCheck(uint16_t Mask)
{
	if(Mask)
	{
		if(Mask & MODULE_STATE_CHANGE_INT){	//Module State Cahnge
			if(!((LOWER_MEMORY.L_ModuleStateChange & (~LOWER_MEMORY.M_ModuleStateChange)) & BIT0))
				MSA_FLAG.allLatchSum[0] &= ~MODULE_STATE_CHANGE_INT;
			else
				MSA_FLAG.allLatchSum[0] |= MODULE_STATE_CHANGE_INT;
		}
       
		if(Mask & VCC_TEMP_INT){  //VCC & Temperature
			if(!(LOWER_MEMORY.L_VCC_TEMP & (~LOWER_MEMORY.M_VCC_TEMP)))
				MSA_FLAG.allLatchSum[0] &= ~VCC_TEMP_INT;
			else
				MSA_FLAG.allLatchSum[0] |= VCC_TEMP_INT;
		}
       
		if(Mask & LANE_STATE_CHANGE_INT){  //Lane State Change
			if(!(PAGE11_MEMORY.L_LANE_STATE_CHANGE & (~PAGE10_MEMORY.M_LANE_STATE_CHANGE)))
				MSA_FLAG.allLatchSum[0] &= ~LANE_STATE_CHANGE_INT;
			else
				MSA_FLAG.allLatchSum[0] |= LANE_STATE_CHANGE_INT;
		}
       
		if(Mask & TX_FAULT_INT){  //TX_FAULT
			if(!(PAGE11_MEMORY.L_TX_FAULT & (~PAGE10_MEMORY.M_TX_FAULT)))
				MSA_FLAG.allLatchSum[0] &= ~TX_FAULT_INT;
			else
				MSA_FLAG.allLatchSum[0] |= TX_FAULT_INT;
		}
       
		if(Mask & TX_LOS_INT){  //TX_LOS
			if(!(PAGE11_MEMORY.L_TX_LOS & (~PAGE10_MEMORY.M_TX_LOS)))
				MSA_FLAG.allLatchSum[0] &= ~TX_LOS_INT;
			else
				MSA_FLAG.allLatchSum[0] |= TX_LOS_INT;
		}
       
		if(Mask & TX_CDRLOL_INT){  //TX_CDRLOL
			if(!(PAGE11_MEMORY.L_TX_CDRLOL & (~PAGE10_MEMORY.M_TX_CDRLOL)))
				MSA_FLAG.allLatchSum[0] &= ~TX_CDRLOL_INT;
			else
				MSA_FLAG.allLatchSum[0] |= TX_CDRLOL_INT;
		}

		if(Mask & RX_LOS_INT){  //RX_LOS
			if(!(PAGE11_MEMORY.L_RX_LOS & (~PAGE10_MEMORY.M_RX_LOS)))
				MSA_FLAG.allLatchSum[0] &= ~RX_LOS_INT;
			else
				MSA_FLAG.allLatchSum[0] |= RX_LOS_INT;
		}

		if(Mask & RX_CDRLOL_INT){  //RX_CDRLOL
			if(!(PAGE11_MEMORY.L_RX_CDRLOL & (~PAGE10_MEMORY.M_RX_CDRLOL)))
				MSA_FLAG.allLatchSum[0] &= ~RX_CDRLOL_INT;
			else
				MSA_FLAG.allLatchSum[0] |= RX_CDRLOL_INT;
		}
		if(Mask & CDB_INT){	//CDB_Complete
			if(!((LOWER_MEMORY.L_ModuleStateChange & (~LOWER_MEMORY.M_ModuleStateChange)) & 0xC0))
				MSA_FLAG.allLatchSum[0] &= ~CDB_INT;
			else
				MSA_FLAG.allLatchSum[0] |= CDB_INT;
		}
#if CMIS4_1		
		if(Mask & RX_OUTPUT_STATUS_CHANGED_INT){//CMIS4.1 Rx output status 
			if(!(PAGE11_MEMORY.OutputStatusChangedFlagRx & (~PAGE10_MEMORY.M_RX_OUTPUT_STATUS_CHANGED)))
				MSA_FLAG.allLatchSum[0] &= ~RX_OUTPUT_STATUS_CHANGED_INT;
			else
				MSA_FLAG.allLatchSum[0] |= RX_OUTPUT_STATUS_CHANGED_INT;
		}
#endif		
	}
    
#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
      
		//Set IntL = High-z
		INTL_DASRT;
	}else{         
		UpdateIntLStatus();
      
		//Enable Global Interrupt
		__enable_irq();    
	}
#endif
}
void AWPowerCheck(uint16_t Mask)
{
	if(Mask)
	{
		if(Mask & TXP_H_A_INT){  //TX_POWER_HIGH_ALARM
			if(!(PAGE11_MEMORY.L_TX_POWER_H_ALARM & (~PAGE10_MEMORY.M_TX_POWER_H_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~TXP_H_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXP_H_A_INT;
		}
       
		if(Mask & TXP_L_A_INT){  //TX_POWER_LOW_ALARM
			if(!(PAGE11_MEMORY.L_TX_POWER_L_ALARM & (~PAGE10_MEMORY.M_TX_POWER_L_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~TXP_L_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXP_L_A_INT;
		}

		if(Mask & TXP_H_W_INT){  //TX_POWER_HIGH_WARN
			if(!(PAGE11_MEMORY.L_TX_POWER_H_WARN & (~PAGE10_MEMORY.M_TX_POWER_H_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~TXP_H_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXP_H_W_INT;
		}
       
		if(Mask & TXP_L_W_INT){  //TX_POWER_LOW_WARN
			if(!(PAGE11_MEMORY.L_TX_POWER_L_WARN & (~PAGE10_MEMORY.M_TX_POWER_L_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~TXP_L_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXP_L_W_INT;
		}

		if(Mask & TXB_H_A_INT){  //TX_BIAS_HIGH_ALARM
			if(!(PAGE11_MEMORY.L_TX_BIAS_H_ALARM & (~PAGE10_MEMORY.M_TX_BIAS_H_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~TXB_H_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXB_H_A_INT;
		}

		if(Mask & TXB_L_A_INT){  //TX_BIAS_LOW_ALARM
			if(!(PAGE11_MEMORY.L_TX_BIAS_L_ALARM & (~PAGE10_MEMORY.M_TX_BIAS_L_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~TXB_L_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXB_L_A_INT;
		}

		if(Mask & TXB_H_W_INT){  //TX_BIAS_HIGH_WARN
			if(!(PAGE11_MEMORY.L_TX_BIAS_H_WARN & (~PAGE10_MEMORY.M_TX_BIAS_H_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~TXB_H_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXB_H_W_INT;
		}
       
		if(Mask & TXB_L_W_INT){  //TX_BIAS_LOW_WARN
			if(!(PAGE11_MEMORY.L_TX_BIAS_L_WARN & (~PAGE10_MEMORY.M_TX_BIAS_L_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~TXB_L_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= TXB_L_W_INT;
		}

		if(Mask & RXP_H_A_INT){  //RX_POWER_HIGH_ALARM
			if(!(PAGE11_MEMORY.L_RX_POWER_H_ALARM & (~PAGE10_MEMORY.M_RX_POWER_H_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~RXP_H_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= RXP_H_A_INT;
		}
       
		if(Mask & RXP_L_A_INT){  //RX_POWER_LOW_ALARM
			if(!(PAGE11_MEMORY.L_RX_POWER_L_ALARM & (~PAGE10_MEMORY.M_RX_POWER_L_ALARM)))
				MSA_FLAG.allLatchSum[1] &= ~RXP_L_A_INT;
			else
				MSA_FLAG.allLatchSum[1] |= RXP_L_A_INT;
		}

		if(Mask & RXP_H_W_INT){  //RX_POWER_HIGH_WARN
			if(!(PAGE11_MEMORY.L_RX_POWER_H_WARN & (~PAGE10_MEMORY.M_RX_POWER_H_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~RXP_H_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= RXP_H_W_INT;
		}

		if(Mask & RXP_L_W_INT){  //RX_POWER_LOW_WARN 
			if(!(PAGE11_MEMORY.L_RX_POWER_L_WARN & (~PAGE10_MEMORY.M_RX_POWER_L_WARN)))
				MSA_FLAG.allLatchSum[1] &= ~RXP_L_W_INT;
			else
				MSA_FLAG.allLatchSum[1] |= RXP_L_W_INT;
		}
	}

#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
      
		//Set IntL = High-z
		INTL_DASRT;
	}else{         
		UpdateIntLStatus();
      
		//Enable Global Interrupt
		__enable_irq();
	}
#endif
}
void AWPRBSCheck(uint16_t Mask)
{
	if(Mask)
	{
		if(Mask & PRBS_LOS_CLOCK_INT){  //Loss of reference clock
			if(!(PAGE14_MEMORY.L_LossReferenceClock & (~PAGE13_MEMORY.M_LossReferenceClock)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_LOS_CLOCK_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_LOS_CLOCK_INT;
		}
		if(Mask & PRBS_HOST_CHK_GATE_INT){  //Host side checker gating complete
			if(!(PAGE14_MEMORY.L_HostChkGatingComplete & (~PAGE13_MEMORY.M_HostChkGatingComplete)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_CHK_GATE_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_HOST_CHK_GATE_INT;
		}
		if(Mask & PRBS_MEDIA_CHK_GATE_INT){  //Media side checker gating complete
			if(!(PAGE14_MEMORY.L_MediaChkGatingComplete & (~PAGE13_MEMORY.M_MediaChkGatingComplete)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_CHK_GATE_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_MEDIA_CHK_GATE_INT;
		}
		if(Mask & PRBS_HOST_GEN_LOL_INT){  //Host side generator LOL
			if(!(PAGE14_MEMORY.L_HostGen_LOL & (~PAGE13_MEMORY.M_HostGen_LOL)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_GEN_LOL_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_HOST_GEN_LOL_INT;
		}
		if(Mask & PRBS_MEDIA_GEN_LOL_INT){  //Media side generator LOL
			if(!(PAGE14_MEMORY.L_MediaGen_LOL & (~PAGE13_MEMORY.M_MediaGen_LOL)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_GEN_LOL_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_MEDIA_GEN_LOL_INT;
		}
		if(Mask & PRBS_HOST_CHK_LOL_INT){  //Host side checker LOL
			if(!(PAGE14_MEMORY.L_HostChk_LOL & (~PAGE13_MEMORY.M_HostChk_LOL)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_HOST_CHK_LOL_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_HOST_CHK_LOL_INT;
		}
		if(Mask & PRBS_MEDIA_CHK_LOL_INT){  //Media side checker LOL
			if(!(PAGE14_MEMORY.L_MediaChk_LOL & (~PAGE13_MEMORY.M_MediaChk_LOL)))
				MSA_FLAG.allLatchSum[2] &= ~PRBS_MEDIA_CHK_LOL_INT;
			else
				MSA_FLAG.allLatchSum[2] |= PRBS_MEDIA_CHK_LOL_INT;
		}
	}

#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
			
		//Set IntL = High-z
		INTL_DASRT;
	}else{
		UpdateIntLStatus();
			
		//Enable Global Interrupt
		__enable_irq();
	}
#endif
}


//v11.16 add
//for VDM page 0x2C
void ClearPage2CFlags(uint8_t address, uint8_t *buf)
{
	uint8_t index = 0;
		if(address > READ_PAGE2C_FLAG_END)
			return;
		
		index = (address - 0x80);
			
		switch(address)
		{
			case 128:
			case 129:
			case 130:
			case 131:
					//Latch Parameter 1~8
					Page2Ch_And_bank0.VDM_Flag[index] = MSA_FLAG.Parm_AW[index];
					//8 lane
					if( (!(Page2Ch_And_bank0.VDM_Flag[0] & (~Page2Dh_And_bank0.VDM_Mask[0]))) && 
						(!(Page2Ch_And_bank0.VDM_Flag[1] & (~Page2Dh_And_bank0.VDM_Mask[1]))) &&
						(!(Page2Ch_And_bank0.VDM_Flag[2] & (~Page2Dh_And_bank0.VDM_Mask[2]))) &&
						(!(Page2Ch_And_bank0.VDM_Flag[3] & (~Page2Dh_And_bank0.VDM_Mask[3]))) )
						{
							MSA_FLAG.allLatchSum[3] &= ~PARAMETER_1;
						}
					break;
			case 132:
			case 133:
			case 134:
			case 135:
					//Latch Parameter 1~8
					Page2Ch_And_bank0.VDM_Flag[index] = MSA_FLAG.Parm_AW[index];
					//8 lane
					if( (!(Page2Ch_And_bank0.VDM_Flag[4] & (~Page2Dh_And_bank0.VDM_Mask[4]))) &&
						(!(Page2Ch_And_bank0.VDM_Flag[5] & (~Page2Dh_And_bank0.VDM_Mask[5]))) &&
						(!(Page2Ch_And_bank0.VDM_Flag[6] & (~Page2Dh_And_bank0.VDM_Mask[6]))) &&
						(!(Page2Ch_And_bank0.VDM_Flag[7] & (~Page2Dh_And_bank0.VDM_Mask[7]))) )
					{
						MSA_FLAG.allLatchSum[3] &= ~PARAMETER_2;
					}
					break;
#if DSP_FEC_Monitor
			case 136:
			case 137:
			case 138:
			case 139:
					//Latch Parameter 1~8
					Page2Ch_And_bank0.VDM_Flag[index] = MSA_FLAG.Parm_AW[index];
					//8 lane
					if( (!(Page2Ch_And_bank0.VDM_Flag[8] & (~Page2Dh_And_bank0.VDM_Mask[8]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[9] & (~Page2Dh_And_bank0.VDM_Mask[9]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[10] & (~Page2Dh_And_bank0.VDM_Mask[10]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[11] & (~Page2Dh_And_bank0.VDM_Mask[11])))     )
					{
						MSA_FLAG.allLatchSum[3] &= ~PARAMETER_3;
					}
					break;
			case 140:
			case 141:
			case 142:
			case 143:
					//Latch Parameter 1~8
					Page2Ch_And_bank0.VDM_Flag[index] = MSA_FLAG.Parm_AW[index];
					//8 lane
					if( (!(Page2Ch_And_bank0.VDM_Flag[12] & (~Page2Dh_And_bank0.VDM_Mask[12]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[13] & (~Page2Dh_And_bank0.VDM_Mask[13]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[14] & (~Page2Dh_And_bank0.VDM_Mask[14]))) && \
					(!(Page2Ch_And_bank0.VDM_Flag[15] & (~Page2Dh_And_bank0.VDM_Mask[15])))     )
					{
						MSA_FLAG.allLatchSum[3] &= ~PARAMETER_4;
					}
					break;
#endif
			//parameter 2~8 no use

			default:
				break;
		}
		*(buf + index) = *((uint8_t *)&Page2Ch_And_bank0 + index);
	
#if !DURATION_TEST
	if((!MSA_FLAG.allLatchSum[0]) && (!MSA_FLAG.allLatchSum[1]) && (!MSA_FLAG.allLatchSum[2])&& (!MSA_FLAG.allLatchSum[3])){
		//Set bit to High
		LOWER_MEMORY.STATUS[1] |= BIT0;
		
		//Set IntL = High-z
		INTL_DASRT;
	}
#endif
	LatchAllSummary();
}




//v11.16 add
//for VDM AW
void AW_VDM_Check(uint16_t Mask)
{
	if(Mask)
	{
		//Parameter 1
		if(Mask & PARAMETER_1)//SNR
		{
			//if any (flag | ~mask ) alarm, then "clean" the allLatchSum[3] bit PARAMETER_1
			if( (!(Page2Ch_And_bank0.VDM_Flag[0] & (~Page2Dh_And_bank0.VDM_Mask[0]))) &&
					(!(Page2Ch_And_bank0.VDM_Flag[1] & (~Page2Dh_And_bank0.VDM_Mask[1])))    )
				MSA_FLAG.allLatchSum[3] &= ~PARAMETER_1;
			else
				MSA_FLAG.allLatchSum[3] |= PARAMETER_1;
		}
		if(Mask & PARAMETER_2)//LTP
		{
			//if any (flag | ~mask ) alarm, then "clean" the allLatchSum[3] bit PARAMETER_1
			if( (!(Page2Ch_And_bank0.VDM_Flag[2] & (~Page2Dh_And_bank0.VDM_Mask[2]))) &&
					(!(Page2Ch_And_bank0.VDM_Flag[3] & (~Page2Dh_And_bank0.VDM_Mask[3])))     )
				MSA_FLAG.allLatchSum[3] &= ~PARAMETER_2;
			else
				MSA_FLAG.allLatchSum[3] |= PARAMETER_2;
		}
#if DSP_FEC_Monitor
		if(Mask & PARAMETER_3)//FEC
		{
			//if any (flag | ~mask ) alarm, then "clean" the allLatchSum[3] bit PARAMETER_1
			if( (!(Page2Ch_And_bank0.VDM_Flag[8] & (~Page2Dh_And_bank0.VDM_Mask[8]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[9] & (~Page2Dh_And_bank0.VDM_Mask[9]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[10] & (~Page2Dh_And_bank0.VDM_Mask[10]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[11] & (~Page2Dh_And_bank0.VDM_Mask[11])))     )
				MSA_FLAG.allLatchSum[3] &= ~PARAMETER_3;
			else
				MSA_FLAG.allLatchSum[3] |= PARAMETER_3;
		}
		if(Mask & PARAMETER_4)//FERC
		{
			//if any (flag | ~mask ) alarm, then "clean" the allLatchSum[3] bit PARAMETER_1
			if( (!(Page2Ch_And_bank0.VDM_Flag[12] & (~Page2Dh_And_bank0.VDM_Mask[12]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[13] & (~Page2Dh_And_bank0.VDM_Mask[13]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[14] & (~Page2Dh_And_bank0.VDM_Mask[14]))) && \
			(!(Page2Ch_And_bank0.VDM_Flag[15] & (~Page2Dh_And_bank0.VDM_Mask[15])))     )
				MSA_FLAG.allLatchSum[3] &= ~PARAMETER_4;
			else
				MSA_FLAG.allLatchSum[3] |= PARAMETER_4;
		}
#endif	
		//parameter 5~8 no use
	}
	
//v00.16 add back, it is VTL Fail item
#if !DURATION_TEST
	if( (!MSA_FLAG.allLatchSum[0]) && \
			(!MSA_FLAG.allLatchSum[1]) && \
			(!MSA_FLAG.allLatchSum[2]) && \
			(!MSA_FLAG.allLatchSum[3])      )
		{
			//Set bit to High
			LOWER_MEMORY.STATUS[1] |= BIT0;
	
			//Set IntL = High-z
			INTL_DASRT;
		}
//  		else
//  		{
//  			UpdateIntLStatus();
//  	
//  			//Enable Global Interrupt
//  			__enable_irq();
//  		}
#endif
}


//End Alarms_Warns.c
