#include "All_Include.h"

uint16_t Device_has_Read_Times = 0;
uint8_t LowPowerMode = 1;
uint8_t UpdateTime = 1;

/******************Module State***********************/
static uint8_t ModuleDeactivatedT(void);
static void ClearChannel(void);
static void ChangeToLPmode(void);
static void monitor_LowPowerMode(void);
static void OperationState(void);
static uint8_t checkCmd(void);

/******************DataPath State*********************/
static uint8_t DataPath_T(uint8_t Signal_T,uint8_t first_lane, uint8_t lane_numbers);
static uint8_t DataPath_Unused(uint8_t Host_Lanes);
static void DataPath_StateMachine_Update(void);
static void QSFPDD_DPSM(uint8_t QSFP_DD_DP_State, uint8_t datapath);
static void Tx_Off(uint8_t datapath);
static void setDataState2(uint8_t modifyCh, uint8_t State, uint8_t set_flag);


/*************************ModuleState Machine Start*******************************/
uint8_t LowPwrS(void)
{//LowPwrS = ForceLowPwr OR (LowPwr AND LPMode); ForceLowPwr(&0x10), LowPwr(&0x40)
	return (LOWER_MEMORY.SOFTWARE_RESET & 0x10)>>4 | ( (LOWER_MEMORY.SOFTWARE_RESET & 0x40)>>6 & LowPowerMode );
}

//CMIS4.0_190514, Continuous Sample Hardware Pin and DataPath States
void setModuleState(void)
{
	uint8_t access = 1 ,preState, State;
	
	preState = LOWER_MEMORY.STATUS[1] & 0x0E;

	#if WO_INIT_FOR_MODULE_IN_DEBUG
		LowPowerMode = 0x00; //force high power
	#else
		monitor_LowPowerMode();

	#endif
	
	//LowPwrS = ForceLowPwr OR (LowPwr AND LPMode); ForceLowPwr(&0x10), LowPwr(&0x40)
	SM_Reg.LowPwrS = LowPwrS();
	//LowPwrExS = LowPwrS AND ModuleDeactivatedT (All datapath disable->ModuleLowPwr)
	SM_Reg.LowPwrExS = SM_Reg.LowPwrS & ModuleDeactivatedT();
	
	
	
	if((SM_Reg.LowPwrS == 1) && (preState == MODULE_PWRDN) )	//from PwrDn -> LowPwr exit to Reset
	{
		State = MODULE_LP;
	}
	else if(SM_Reg.LowPwrS == 0 && preState == MODULE_LP)		//LowPwr exit to PwrUP
	{
		State = MODULE_PWRUP;
	}
	else if( ((SM_Reg.LowPwrExS == 1)&&(preState == MODULE_READY)) || ((SM_Reg.LowPwrS == 1)&&(preState == MODULE_PWRUP)) )	//ModuleRead exit to PwrDn  or  PwrUP exit to PwrDn
	{
		State = MODULE_PWRDN;
	}
	else if( (SM_Reg.LowPwrExS == 0) && (preState == MODULE_PWRUP) )	//enter Module Ready
	{
		State = MODULE_READY;
	}
	else
	{
		//No Module State Changes
		access = 0;
	}
	
	
	if(SW_Flag.Set_Manual_mode)//避免DSP還在讀取就進入MANUAL mode下指令
	{
		SW_Flag.Set_Manual_mode = 0;
		DEBUG_MEMORY.Now_State &= 0xF0;        //Clear State but remain the flag
		DEBUG_MEMORY.Now_State |= MANUAL;      //Change to Manual Mode
	}

	//Do not update state to DEBUG_MEMORY & State Register in Manual Mode
	if((DEBUG_MEMORY.Now_State & MANUAL) == MANUAL)
		access = 0;
		
	if(DEBUG_MEMORY.Keep_ModuleState)//Do not change Module state withinCDB FW upgrade. 20210111 Eric.
		access = 0;

	if(access)	//if Module State has change
	{
		DEBUG_MEMORY.Now_State &= 0xF0; //clear state, but remain the flag
		DEBUG_MEMORY.Now_State |= State; //update state to Now_State	
		//Update to MSA Module State Register
		LOWER_MEMORY.STATUS[1] = (LOWER_MEMORY.STATUS[1] & 0xF1) | State;
			
		
		//CMIS4.0_190412, Set up ModuleStateChange if Bit[1] is False
		if((State == MODULE_READY) || (State == MODULE_LP))
		{
			//update LowerMemory's Flag
			LOWER_MEMORY.L_ModuleStateChange |= BIT0;
			//update IntL with Latch ^ Mask
			CheckMask(LOWER_MEMORY.L_ModuleStateChange & BIT0, MODULE_STATE_CHANGE_INT, LOWER_MEMORY.M_ModuleStateChange & BIT0);
		}

	}
}

void monitor_LowPowerMode_init(void)
{
	//If Lp_Buffer is too small , set default value
	SW_Flag.Init_Threshould = (CALIB_GB.InitMode_PIN_Threshould >= 0x00001FFF)?CALIB_GB.InitMode_PIN_Threshould:0x00001FFF;
	
	//CMIS4.0_190514, Get the Input Voltage Level from Initmode Pin
//	LowPowerMode = HAL_GPIO_ReadPin(LPWn_GPIO_Port, LPWn_Pin);	// [Linus] IO相關，後續再加
	//CMIS4.0_190514, Get the Input Voltage Level from Initmode Pin
	LowPowerMode = (LowPowerMode > 0x00)?0x00:0x01;
	SW_Flag.pre_Init_PIN = (LowPowerMode) ? SW_Flag.Init_Threshould : 0;	
}



void QSFP_DD_SR8_StateMachine(void)
{
	uint8_t update_count = 0;

	if(checkCmd())	//if anything request from I2C Command, set EXE_CMD
		DEBUG_MEMORY.Now_State |= EXE_CMD;

	if( I2C_S_FLAG.EXECUTE.CMD_IS.DSP
	||  I2C_S_FLAG.EXECUTE.CMD_IS.TIA
	||  I2C_S_FLAG.EXECUTE.CMD_IS.EML
	)
	{
		I2C_S_FLAG.EXECUTE.CMD_IS.TIA = 0;
		DEBUG_MEMORY.Now_State |= EXE_CMD;
	}
	
	switch(DEBUG_MEMORY.Now_State & 0x0F)	//for each Module State
	{
		case MODULE_READY_STATE:	//CMIS flag = 0x06   = 0x02 + 0x04 , refer CMIS 4.0 Table 8-3
		
			//Check and do the command
			if(DEBUG_MEMORY.Now_State & EXE_CMD)	//flag = 0x10
			{
				DEBUG_MEMORY.Now_State &= ~EXE_CMD;
				I2C_CommsState();					//do I2C command
			}
			//Command Execute for Page 13 & 14
			if(DEBUG_MEMORY.chkPolling)
			{
				//judge if the gate time is match, then update the BER value
				// [Linus] DSP相關，後續再加
//				if(PAGE13_MEMORY.HostChecker.Enable)
//					GetPRBSInformation(HRX_SIDE);
//
//				if(PAGE13_MEMORY.MediaChecker.Enable)
//					GetPRBSInformation(LRX_SIDE);
//
//				UpdatePRBSInformation();
			}
//			if(DSP_WORKING() && SW_Flag.VDM_Update_En)
//			{
//				//Update count : 1 FEC Bypass (SNR); 2 Line BER ; 4 Host BER
//				update_count |= 0x03;	//SNR
//
//				#if VDM_Funtion
//				//Update all real time parameter value
//					VDM_Update(update_count);
//					CDB_PM_itam_update(CDB_PM_PAM);
//				//Check A/W For Additional Monitor, and raise INTL
//				#endif //VDM_Funtion
//			}

			//ALL channel Check if Tx need to Turn off or Squelch (Due to Tx LOS)
//			TxSQCtrl(0xFF);

			//If Flag is raised, update driver ADC/LOS Info
			if(DEBUG_MEMORY.Now_State & FLAG_SETTING)	//flag  = 0x20
			{
				//this state is update via I2C, so don't read too often, about every 40ms, read update once
//				UpdateLDDADC();
//				Read_DSP_LOSL();
//
//				DSP_LTX_MAIN_LUT_UPDATE();
//				DSP_LTX_PRE_LUT_UPDATE();
//				DSP_LTX_POST_LUT_UPDATE();
//
//				ChannelAlarmsWarnCheck();

				Device_has_Read_Times = 0;
				DEBUG_MEMORY.Now_State &= ~FLAG_SETTING;
			}
			else
			{
				OperationState();//Update MCU ADC data, and add counter, if count Device_has_Read_Times > 10, then set FLAG_SETTIMG
			}
			//CMIS4.0_190530, DataPath State Machine
//			DataPath_StateMachine_Update();

			break;
		
		case MODULE_LOWPOWER_STATE:	//flag = 0x02
		
			//Check and do the command
			if(DEBUG_MEMORY.Now_State & EXE_CMD)
			{
				DEBUG_MEMORY.Now_State &= ~EXE_CMD;
				I2C_CommsState();
			}

			//If Flag is raised, update driver Info
			if(DEBUG_MEMORY.Now_State & FLAG_SETTING)
			{
//				ClearChannel();
//				RX_LOS(ALL_CHANNEL);

				DEBUG_MEMORY.Now_State &= ~FLAG_SETTING;
			}
			else
			{
				OperationState();//Update MCU ADC data
			}


			break;
		
		case MODULE_PWRUP_STATE:	//flag = 0x04
//			MX_I2C2_Init();
			//Power up the defined Pins
			power_sequence();
			//Power up Drivers
			Init_Drivers();
			break;
					
		case MODULE_PWRDN_STATE:	//flag = 0x08
			//Power off
			HAL_I2C_DeInit(&hi2c2);
			ChangeToLPmode();
			break;
					
		case MANUAL:  	//flag = 0x01
			//I2C Communication is disabled in this mode
			//Do thing and wait here to get back in the operation mode
			ADC_Read();

			//Check and do the command
			if(DEBUG_MEMORY.Now_State & EXE_CMD)
			{
				DEBUG_MEMORY.Now_State &= ~EXE_CMD;
				I2C_CommsState();
			}

			//For DSP PRBS BER Function
			// [Linus] DSP相關，後續再加
//			if ((CDB_TCC_Flag.F_DSP_BER) && (DSP_BER.info.enable_lanes))
//			{
//				DSP_GET_PRBS_BER_COUNT();
//
//				CDB_TCC_Flag.F_DSP_BER = 0;
//			}

			CDB_PM_itam_update(CDB_PM_5DDMI_AUX);
			CDB_PM_itam_update(CDB_PM_PAM);

			break;
		default:
			ADC_Read();
			break;
	}

}



/************Static Function****************/

static uint8_t ModuleDeactivatedT(void)
{
	uint8_t Deactivacted_count = 0x00 , i;
	for(i = 0; i<4; i++)
	{
		//Check the DataPath are Deactivacted or not(Twice per time)
		if(PAGE11_MEMORY.DATAPATH_STATE[i]==0x11)
			Deactivacted_count += 0x01;
	}
	//If ALL DataPath Deactivacted: Deactivacted_count == 0x04
	return (Deactivacted_count == 0x04);
}

static void ClearChannel(void)
{
	//Clear DDMI
	for(uint8_t DDMI_channel = 0; DDMI_channel < CHANNEL_NUM; DDMI_channel++)
	{
		PAGE11_DDMI.TX_POWER[DDMI_channel] = _16bit_swap(DDMI_DEASSERT_VALUE);
		__disable_irq();
		PAGE11_MEMORY.TX_POWER[DDMI_channel] = PAGE11_DDMI.TX_POWER[DDMI_channel];
		__enable_irq();
		
		PAGE11_DDMI.RX_POWER[DDMI_channel] = _16bit_swap(DDMI_DEASSERT_VALUE);
		__disable_irq();
		PAGE11_MEMORY.RX_POWER[DDMI_channel] = PAGE11_DDMI.RX_POWER[DDMI_channel];
		__enable_irq();
			
	}	
	memset((uint8_t*)PAGE11_MEMORY.TX_BIAS_CURR, 0x00, 16);	//Clear all channel monitor
	memset((uint8_t*)PAGE11_DDMI.TX_BIAS_CURR, 0x00, 16);	//Clear all channel monitor
	
	
	//Clear PRBS
	// [Linus] DSP相關，後續再加
//	ClearPRBSCount(0xFF, HRX_SIDE);
//	ClearPRBSCount(0xFF, LRX_SIDE);

  //CMIS4.0_190515, RxLos Clear
	MSA_FLAG.RxLosStatus = 0;
	MSA_FLAG.TxLosStatus = 0;
	MSA_FLAG.RxLolStatus = 0;
	MSA_FLAG.TxLolStatus = 0;
	//MSA_FLAG.HostChkLOLStatus = 0;
	//MSA_FLAG.MediaChkLOLStatus = 0;
	for(uint8_t i=0; i<4; i++)
	{
		MSA_FLAG.TxPowerStatus[i] = 0;
		MSA_FLAG.TxBiasStatus[i] = 0;
		MSA_FLAG.RxPowerStatus[i] = 0;
	}
	
	MSA_FLAG.HTxStatus = 0;
	MSA_FLAG.LTxStatus = 0;

//	DSP_LANE_STATUS.line.cmis_lol = 0xFF;	//Clear HTx output status	// [Linus] DSP相關，後續再加

	LatchRxStatusChanged();//CMIS4.1 Rx output status
	
#if CMIS5_0	
	TxOutputStatus(0xFF);
#endif
}

static void ChangeToLPmode(void)
{
	/************************************Set power control pin start***********************************************/
	// [Linus] IO相關，根據實際控制修改，後續再加
//	//P1V8_DSP
//	P1v8_DIS;
//
//	delay_ms(1);
//
//	//P0V9_DSP
//	P0v9_DIS;
//
//	delay_ms(1);
//
//	//P0V75_DSP
//	P0v75_DIS;
//
//	delay_ms(1);
//
//	//ISL91212_EN
//	HAL_GPIO_WritePin(ISL91212_EN_GPIO_Port, ISL91212_EN_Pin, GPIO_PIN_RESET);
//
//	delay_ms(1);
//
//	//RGL_VDDIN_3P3(DSP_Enable)
//	HAL_GPIO_WritePin(DSP_Enable_GPIO_Port, DSP_Enable_Pin, GPIO_PIN_RESET);
//
//	delay_ms(1);
//
//	//P3V3_TIA
//	HAL_GPIO_WritePin(P3V3_DC_EN_GPIO_Port, P3V3_DC_EN_Pin, GPIO_PIN_RESET);
//
//	delay_ms(1);
//
//	//P3V63_LDD
//	HAL_GPIO_WritePin(P3V63_LDD_EN_GPIO_Port, P3V63_LDD_EN_Pin, GPIO_PIN_RESET);
//
//	delay_ms(1);
//
//	//P1V8_LDD
//	HAL_GPIO_WritePin(P1V8_LDD_EN_GPIO_Port, P1V8_LDD_EN_Pin, GPIO_PIN_RESET);
//
//	delay_ms(1);
//
//	//Crystal_EN
//	HAL_GPIO_WritePin(Crystal_EN_GPIO_Port, Crystal_EN_Pin, GPIO_PIN_RESET);
	/************************************Set power control pin end***********************************************/

	PowerPinRefresh();

	ClearChannel();
	VDM_FLAG_CLEAN();
	//Clear SQ Info
	SM_Reg.Mute_Lanes = 0x00;
    
//    IDENTIFY_PAGE[0x75] = DSP_STATUS_POWER_OFF;	// [Linus] DSP相關，後續再加
	//Update State to Debug Memory if not Manual Mode
	if((DEBUG_MEMORY.Now_State & MANUAL) != MANUAL)
	{
		DEBUG_MEMORY.Now_State &= 0xF0; //clear state, but remain the flag
		DEBUG_MEMORY.Now_State |= MODULE_LP;
	}

	resampleADC();
	
}

static void monitor_LowPowerMode(void)
{
	static uint8_t sample_counter = 0;
	
	//this function is to protect the quick LPMode switch 
	//to avoid the fake LPMode pin change
	//need continuous monitor the same value, then change to the mapping mode
	

	
	//If Hardware PIN is Available
	//refer CMIS4.0 Table6-9 : LowPwrS = Force_LowPwr[bit4] OR (LowPwr[bit6] AND LPMode[pin])
	if((sample_counter & 0x03) == 0)//check LPMode pin every 4 times.
	{
		//check LPMode[pin]
		CALIB_GB.InitMode_PIN = CALIB_GB.InitMode_PIN << 1;
		// [Linus] IO相關，根據實際控制修改，後續再加
//		CALIB_GB.InitMode_PIN |= (HAL_GPIO_ReadPin(LPWn_GPIO_Port, LPWn_Pin) )?0x00:0x01;	//increase bit counter
			
		//If Lp_Buffer is too small , set default value
		SW_Flag.Init_Threshould = (CALIB_GB.InitMode_PIN_Threshould >= 0x00001FFF)?CALIB_GB.InitMode_PIN_Threshould:0x00001FFF;
			
		SW_Flag.Init_Buffer = CALIB_GB.InitMode_PIN & SW_Flag.Init_Threshould;
			
		//Power mode may change if buffer equal to Threshold(1/lowpwer) or all 0s(highpower)
		if( (SW_Flag.Init_Buffer == SW_Flag.Init_Threshould) ||  (SW_Flag.Init_Buffer == 0) )
		{
			#if WO_INIT_FOR_MODULE_IN_DEBUG
			//0 = force high power
			LowPowerMode = 0x00;
			#else
			//Update LPMode Pin
			//1=lowpower , 0=highpower
			
			LowPowerMode = (SW_Flag.Init_Buffer != SW_Flag.pre_Init_PIN) ? (SW_Flag.Init_Buffer & 0x01) : LowPowerMode;
			SW_Flag.pre_Init_PIN = SW_Flag.Init_Buffer;
			
			#endif
		}
	}	
	sample_counter ++;
}


static void OperationState(void)
{
	uint16_t Mask;

	if(MSA_FLAG.maskStatus[0])
	{
		__disable_irq();
		Mask = MSA_FLAG.maskStatus[0];
		MSA_FLAG.maskStatus[0] = 0;
		__enable_irq();

		AWCheck(Mask);
	}
	
	if(MSA_FLAG.maskStatus[1] || MSA_FLAG.maskStatus[2])
	{
		__disable_irq();
		Mask = MSA_FLAG.maskStatus[1];
		MSA_FLAG.maskStatus[1] = 0;
		__enable_irq();
		
		AWPowerCheck(Mask);
		
				
		__disable_irq();
		Mask = MSA_FLAG.maskStatus[2];
		MSA_FLAG.maskStatus[2] = 0;
		__enable_irq();
		
		AWPRBSCheck(Mask);
		
		
		LatchAllSummary();
	}
	
	//for VDM page 0x2C
	if(MSA_FLAG.maskStatus[3])
	{
		__disable_irq();
		Mask = MSA_FLAG.maskStatus[3];
		MSA_FLAG.maskStatus[3] = 0;
		__enable_irq();
		
		#if VDM_Funtion
		AW_VDM_Check(Mask);
		#endif //VDM_Funtion
	}
		
//	if(!checkCmd())
	{
		ADC_Read();
		CDB_PM_itam_update(CDB_PM_5DDMI_AUX);
	}
}


static uint8_t checkCmd(void)
{
	uint8_t setCh;
#if CMIS5_0
	setCh = SW_Flag.SET0_SET_APPLY_INIT_1 | SW_Flag.SET0_SET_APPLY_IMME_1;
#else
	if(SW_Flag.SET0_APPLY_FLAG)
		setCh = SW_Flag.SET0_SET_APPLY_INIT_2 | SW_Flag.SET0_SET_APPLY_IMME_2;
	else
		setCh = SW_Flag.SET0_SET_APPLY_INIT_1 | SW_Flag.SET0_SET_APPLY_IMME_1;
#endif

	//CMIS4.0_190516, Remove "SW_Flag.MODIFY_TX_DIS, SW_Flag.MODIFY_TX_FORCE_SQ, SW_Flag.SW_F0, SW_Flag.MODIFY_DATAPATH
	if(	
		   SW_Flag.MODIFY_RX_DIS
		|| SW_Flag.MODIFY_RX_SQ
		|| SW_Flag.MODIFY_TX_SQ
		|| SW_Flag.MODIFY_RX_POLARITY_FLIP
		|| SW_Flag.MODIFY_TX_POLARITY_FLIP
		|| SW_Flag.MODIFY_TX_EQ_ADAPTION_FREEZE	//v00.05 add
		
		//For Page 13/14
		|| SW_Flag.MODIFY_HOST_SIDE_GEN
		|| SW_Flag.MODIFY_MEDIA_SIDE_GEN
		|| SW_Flag.MODIFY_HOST_SIDE_CHK
		|| SW_Flag.MODIFY_MEDIA_SIDE_CHK
		|| SW_Flag.MODIFY_SNR_READ
//		|| SW_Flag.DSP_Mode_Verify
		|| SW_Flag.reconfig_LoopBack
		
		|| setCh
		|| SW_Flag.MODIFY_MEDIA_SIDE_CHK_delay	//for delay setting line checker again
		|| SW_Flag.MODIFY_HOST_SIDE_CHK_delay	//v00.23 rick add //for delay setting host checker again


		|| SW_Flag.PMIC_Voltage_Change_Flag				//if PMIC need change voltage... by GUI
		|| SW_Flag.Reconfig_DSP

		|| SW_Flag.ReInitLDD
		|| SW_Flag.AD5593R_1_Act
		|| SW_Flag.AD5593R_2_Act
		|| SW_Flag.LDD_Act
	)
	{
		return 1;
	}
	else
	{
		return 0;
	}
	
}
/*************************ModuleState Machine End*******************************/

/************************DataPathState Machine Start******************************/

void DataPath_Config(void)
{
		uint8_t DataPath_Lane_Count = 0, DataPath = 0, Host_Lanes = 0, Firstlane = 0;
		uint8_t appcode;
		uint8_t i, j = 0;
		
		//Re-Init the DataPath Buffer
		for(i = 0; i < SM_Reg.Dp_counts; i++)	//if Dp_counter exist value, clase DP register
		{
			SM_Reg.Dp_Group[i] = 0x00;
			SM_Reg.Dp_Group_data[i] = 0x00;
		}
		SM_Reg.Dp_counts = 0;
		
		//Config the DataPath
		for(i = 0; i < CHANNEL_NUM; i++)
		{
			//Get ApSel from Active control Set
			Host_Lanes = GetAppSelCount(PAGE11_MEMORY.ACTIVE_CONTROL[i]);
			appcode = PAGE11_MEMORY.ACTIVE_CONTROL[i] >> 4;
			
			//Store the lanes with datapath in one byte
			DataPath |= (0x01 << i) ;
			
			//Count the lanes of this Data Path
			DataPath_Lane_Count++;
			
		
			//If all lanes of datapath are collected, updated to statemachine registers
			if( (DataPath_Lane_Count % Host_Lanes == 0) && (appcode > 0) )
			{
				//Update DataPath Number
				SM_Reg.Dp_counts++;							//if DP = 8 Lane- save 1,   if DP=4 lane- save 2
				//Update the datapath
				SM_Reg.Dp_Group[j] = DataPath;				//save 1111 1111 or  1111 0000 or 0000 1111
				//Update DataPath lane numbers
				SM_Reg.Dp_Group_data[j] = ( (Firstlane << 4) |  Host_Lanes); //save 0x08 or 0x04 0x44
				//Clear DataPath buffer & counter
				DataPath = 0;
				DataPath_Lane_Count = 0;
				//Update Dp address
				j++;
				//Update first lane location 
				Firstlane += Host_Lanes;
			}
			else if(appcode == 0)
			{
				SM_Reg.Dp_counts++;
				SM_Reg.Dp_Group[j] = DataPath;
				SM_Reg.Dp_Group_data[j] = (Firstlane << 4) & 0xF0; //Unused lane = 0xN0
				//Re-Count the Datapath lanes
				DataPath = 0;
				//Clear lane count
				DataPath_Lane_Count = 0;
				//Update first lane location 
				
				//Update Dp address
				j++;
				Firstlane++;
			}
		}
}

/**********Static Function************/

static void DataPath_StateMachine_Update(void)
{
	uint8_t i,ModuleReadyT, First_Lane, Host_Lanes, *stateAddress, checkLane, PreState, access;
	uint8_t Address_count,State, j;


	//use for loop to update each datapath state
	for(i=0 ; i<SM_Reg.Dp_counts; i++)
	{	
		#if WO_INIT_FOR_MODULE_IN_DEBUG
			LowPowerMode = 0x00; //force high power
		#else
			monitor_LowPowerMode();
		#endif
		
		//Get DataPath Information
		First_Lane = ((SM_Reg.Dp_Group_data[i] & 0xF0)>>4 ) ; //lane count start from 0
		Host_Lanes = (SM_Reg.Dp_Group_data[i] & 0x0F);
		
		//Set Pointer to SRAM Page 11h 0x80(128), DataPath State Indicators(128~131)
		Address_count = First_Lane/2 ;							//if DP = 8 Lane-count = 0, if DP = 4 lane-count = 0 and 2
		stateAddress = &PAGE11_MEMORY.DATAPATH_STATE[Address_count];
		
		//Get the previous datapath state (use first lane)
		checkLane = ( (First_Lane ) & 0x01) << 2;			//Verify the State should be MSB/LSB
		PreState = ((*stateAddress >> checkLane) & 0x0F);	//PreState value refer CMIS 4.0 Table 8-58 : Data Path State Indicator Encodings
		
		//Update State Machine Signal, ModuleReadyT = 0x01,if it is ModuleReady
		ModuleReadyT = ((LOWER_MEMORY.STATUS[1] & 0x06) == 0x06)?0x01:0x00;
		SM_Reg.LowPwrS = LowPwrS();
		
		//DataPathDeinitS = NOT ModuleReadyT OR LowPwrS OR DataPathDeinitT
		SM_Reg.DataPathDeinitS = ((~ModuleReadyT)&0x01)| SM_Reg.LowPwrS | DataPath_T(PAGE10_MEMORY.TRX_DATAPATH_ENABLE, First_Lane, Host_Lanes);
		SM_Reg.DataPathDeinitS |= DataPath_Unused(Host_Lanes);//For Appsel 0 Deactivated datapath.
		//DataPathReDeinitS = DataPathDeinitS OR DataPathReinitT
#if CMIS5_0
		SM_Reg.DataPathReDeinitS = SM_Reg.DataPathDeinitS | DataPath_T(PAGE11_MEMORY.DPInitPendingLane, First_Lane, Host_Lanes);
#else
		SM_Reg.DataPathReDeinitS = SM_Reg.DataPathDeinitS | DataPath_T(SM_Reg.Apply_Init_CMIS4P0, First_Lane, Host_Lanes) ;
#endif
		//DataPathDeactivateS = DataPathReDeinitS OR DataPathTxDisableT OR DataPathTxForceSquelchT
		SM_Reg.DataPathDeactivateS = SM_Reg.DataPathReDeinitS | DataPath_T(PAGE10_MEMORY.TX_DISABLE, First_Lane, Host_Lanes) | DataPath_T(PAGE10_MEMORY.TX_FORCE_SQUELCH, First_Lane, Host_Lanes);
		
		//Initial the State Flag(1:Need to Update the State Register, 0:No State Change)
		access = 1;
		
		if( (SM_Reg.DataPathDeinitS == 1 && PreState == DATA_PATH_INIT) || (SM_Reg.DataPathReDeinitS == 1 && PreState == DATA_PATH_Initialized) )
		{
			State = DATA_PATH_DEINIT;
#if CMIS5_0
		}
		else if(SM_Reg.Apply_Init && (PreState == DATA_PATH_DEACTIVATED))
		{//For ApplyInit Reconfig datapath
			State = DATA_PATH_DEACTIVATED;
#else
		}
		else if(SM_Reg.Apply_Init && (PreState == DATA_PATH_DEACTIVATED))
		{//For ApplyInit Reconfig datapath
			State = DATA_PATH_DEACTIVATED;
#endif
		}
		else if((SM_Reg.DataPathDeinitS == 0) && (PreState == DATA_PATH_DEACTIVATED))
		{
			State = DATA_PATH_INIT;
		}
		else if(SM_Reg.DataPathDeactivateS == 0 && PreState == DATA_PATH_Initialized )
		{
			State = DATA_PATH_Tx_Turn_On;
		}
		else if(SM_Reg.DataPathDeactivateS == 1 && ((PreState == DATA_PATH_Tx_Turn_On)||(PreState == DATA_PATH_ACTIVATED) ) )
		{
			State = DATA_PATH_Tx_Turn_Off;
		}

		else
		{
			//Enter with DeActivated, Initialized, Activated State
			access = 0;
			
			//Control Tx (Tx disable on/off, Force SQ on/off, OMA on/off
			if( (PreState == DATA_PATH_Initialized) || (PreState == DATA_PATH_ACTIVATED))
			{			
				Tx_Off(SM_Reg.Dp_Group[i]);
			}
			
		}
		
		
		if(access)	//if access = 1, indicate DP state change
		{
			//Update DataPath State Machine to SRAM, Only check the first lane of DataPath
			
			//Set DataPath State Register from First Lane to Last Lane
			for(j = First_Lane; j < (First_Lane + Host_Lanes); j++)
			{
				checkLane = (j & 0x01) << 2;//Channel = 0 ~ 7, checkBit = (0 ~ 1) * 4
				*stateAddress = (State << checkLane) | (*stateAddress & ~(0x0F << checkLane));
				//Move to Next DataPath State Byte
				if(j & 0x01)
					stateAddress++;
			}
			
			//Do DataPath Task
			QSFPDD_DPSM(State,SM_Reg.Dp_Group[i]);
		}
		
	}//end of for loop
}


//State Machine Changing Task are done here,Input(DataPath) are lanes(1) going to be controlled
static void QSFPDD_DPSM(uint8_t QSFP_DD_DP_State, uint8_t datapath)
{
	//Flag for bypassing with Apply DataPath Init
	uint8_t by_pass_Init = 0, reset_dsp = 0;
	
	//Do Task and Apply the State Immediately
	switch(QSFP_DD_DP_State)
	{
		case DATA_PATH_DEACTIVATED://Reconfig DataPath only in Data Path Deactivated
				SM_Reg.Apply_Init &= ~datapath;
				
				if(SM_Reg.Apply_Init == 0)
				{
					DataPath_Config();
				}
				break;

		case DATA_PATH_INIT:
//				DSP_Initial();
				//Check if need to apply active control set
				if(SM_Reg.Datapath_Init & datapath)
				{
					//Write DataPath Init Settings to table
					setActiveCTLE(SM_Reg.Datapath_Init & datapath);					//set SI setting to DSP
					//Set the DSP Table and verify should module resets DSP or not
					reset_dsp = setActiveControl(SM_Reg.Datapath_Init & datapath);

					if(reset_dsp)
						SM_Reg.DSP_datapath_reconfig |= datapath;

					if(SM_Reg.DSP_datapath_reconfig == 0xFF)
					{
						SM_Reg.DSP_datapath_reconfig = 0;
						//Only restart the device when Apsel differ
						writeActiveSetToDevice(SM_Reg.Datapath_Init & datapath, reset_dsp);
					}
									
					//clear the temp buffer
					SM_Reg.Datapath_Init &=  (~datapath);
			
					//Set up Flag for Apply DataPath Init
					by_pass_Init = 0x01;
				}
				
				//Clear the Apply_Init Buffer
 				SM_Reg.Apply_Init &= (~datapath);
				
				//clear the buffer if leave deactivated
				SM_Reg.ChState &= (~datapath); 
				//Bypass To Tx_Turn_on
#if CMIS5_0				
				PAGE11_MEMORY.DPInitPendingLane &= (~datapath);
#else
				SM_Reg.Apply_Init_CMIS4P0 &= (~datapath);
#endif

				if( SM_Reg.DataPathDeactivateS == 0)
				{
					//Set State to Initialized without raising the flag
					setDataState2(datapath, DATA_PATH_Initialized, 0);
					
					//Update the current lane state
					SM_Reg.Tx_temp |= datapath;
					//Clear Sq buffer
					SM_Reg.Tx_Sq &= (~datapath);
					
					//v00.05 add for prevent earlier tx turn on even if there is TxLos=1
					Read_DSP_LOSL();	//update TxLos
					#if TXSQ_ON
						SM_Reg.Mute_Lanes = TxSQJudge();//update Tx Dis channel
					#endif
					
					//Tx control:Input the Disable Channel
					//Verify Pave or OMA
					//PAVE
					if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
					{
						TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
					}
					else
					{
						//OMA
						TxControl( (~SM_Reg.Tx_temp) );
//						TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
						TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
					}


	
					//Module shall be Tx turn on able during DataPath Initialized State
					SM_Reg.Once_Tx_on |= datapath;
					//Reset the ADC/RSSI counter
					resampleADC();
					
					setDataState2(datapath, DATA_PATH_ACTIVATED, 1);
				}
				else if( (by_pass_Init == 1) && ((PAGE10_MEMORY.TX_DISABLE & datapath)==0) && ((PAGE10_MEMORY.TX_FORCE_SQUELCH & datapath)==0)  )		
				{
					//Set State to Initialized without raising the flag
					setDataState2(datapath, DATA_PATH_Initialized, 0);
					
					//Bypass To Tx_Turn_on when ApplyInit
					//Update the current lane state
					SM_Reg.Tx_temp |= datapath;
					//Clear Sq buffer
					SM_Reg.Tx_Sq &= (~datapath);

					//Verify Pave or OMA
					//PAVE
					if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
					{
						TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
					}
					else
					{
						//OMA
						TxControl( (~SM_Reg.Tx_temp) );
//						TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
						TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
					}


					//Module shall be Tx turn on able during DataPath Initialized State
					SM_Reg.Once_Tx_on |= datapath;
					//Reset the ADC/RSSI counter
					resampleADC();
					
					setDataState2(datapath, DATA_PATH_ACTIVATED, 1);
				}
				else //Stay in Initialized
				{

					//Reset the ADC/RSSI counter
					resampleADC();
					setDataState2(datapath, DATA_PATH_Initialized, 1);
					
					//Bypass To Tx_Turn_on when ApplyInit
					//Update the current lane state
					SM_Reg.Tx_temp |= (datapath & (~PAGE10_MEMORY.TX_DISABLE));
					//Clear Sq buffer
					SM_Reg.Tx_Sq &= ((~datapath) | PAGE10_MEMORY.TX_FORCE_SQUELCH);

					//Verify Pave or OMA
					//PAVE
					if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
					{
						TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
					}
					else
					{
						//OMA
						TxControl( (~SM_Reg.Tx_temp) );
//						TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
						TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
					}
			
					//Module shall be Tx turn on able during DataPath Initialized State
					SM_Reg.Once_Tx_on |= datapath;
					
				}
				

				break;
		
		case DATA_PATH_DEINIT:
				
				//Turn off Tx if there still Exist Tx on lanes
				Tx_Off(datapath);
				
				//Module Should not able to Control Tx during DataPath Initialized State
				SM_Reg.Once_Tx_on &= (~datapath);

				//Reset the ADC/RSSI counter
				resampleADC();
				
				setDataState2(datapath, DATA_PATH_DEACTIVATED, 1);
				SM_Reg.ChState |= datapath;
				
				break;
		
		case DATA_PATH_Tx_Turn_On:
				//Update the current lane state
				SM_Reg.Tx_temp |= datapath;
				
				//Tx control:Input the Disable Channel
				//Verify Pave or OMA
				//PAVE
				if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
				{
					TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
					TX_ForceSQ( 0x00 );
				}
				else
				{
					//OMA
					TxControl( (~SM_Reg.Tx_temp) );
//					TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
					TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
				}


				
				//Module shall be able to Control Tx during DataPath Initialized State
				SM_Reg.Once_Tx_on |= datapath;
				
				//Reset the ADC/RSSI counter
				resampleADC();
				
				setDataState2(datapath, DATA_PATH_ACTIVATED, 1);
				break;
		
		case DATA_PATH_Tx_Turn_Off:
				//turn off by ReInit/Disable/ForceSquelch/TxLOS
				
				//turn off by ReInit/Disable/ForceSquelch
				Tx_Off(datapath);

				if(SM_Reg.DataPathReDeinitS == 1) //Bypass To DeActivacted
				{					
					//Module Should not able to Control Tx during DataPath Initialized State
					SM_Reg.Once_Tx_on &= (~datapath);
					//Reset the ADC/RSSI counter
					resampleADC();
					//Set DataPath State and raise the flag
					setDataState2(datapath, DATA_PATH_DEACTIVATED, 1);
					SM_Reg.ChState |= datapath;
				}
				else //Stay in Initialized
				{	
					//Reset the ADC/RSSI counter
					resampleADC();				
					setDataState2(datapath, DATA_PATH_Initialized, 1);
				}
				
		
				break;
		
		
		default:
				break;
	}
}

//CMIS4.0_190415, Return True if there is any bit in this byte is 1(Deinit,TxDiable,TxForceSQ)
static uint8_t DataPath_T(uint8_t Signal_T,uint8_t first_lane, uint8_t lane_numbers)
{
	uint8_t DeinitT= 0x00 ,i;
	for(i = first_lane; i < (first_lane + lane_numbers); i++)
	{
		DeinitT |= ((Signal_T >> i) & 0x01) ; //Lane 1~8
	}
	//Return True if there exist any bit is 1
	return (DeinitT == 0x01);
}

static uint8_t DataPath_Unused(uint8_t Host_Lanes)
{
	if(Host_Lanes > 0)
		return 0;
	else
		return 1;
}

//CMIS4.0_190424, Tx Squelch/Turn off Apply, used in DataPath_Tx_Turn_Off
static void Tx_Off(uint8_t datapath)
{
	if(SM_Reg.DataPathReDeinitS)
	{
		 //Re-Initialize / Deactivated
		 SM_Reg.Tx_temp &= (~datapath);
		 
		 //To Keep other DataPath state
		//PAVE
		if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
		{
			TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
			TX_ForceSQ( 0x00 );
		}
		else
		{
			//OMA
			TxControl( (~SM_Reg.Tx_temp) );
//			TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
			TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
		}


	}
	else if( (SW_Flag.MODIFY_TX_DIS || SW_Flag.MODIFY_TX_FORCE_SQ || (SM_Reg.Pave_OMA) ) && (SM_Reg.Once_Tx_on & datapath) ) 
	{
		//If ForceSquelch/Disable/OMA/PAVE is triggered and Module is once in DataPathActivacted

		//Tx Disable
		if(PAGE10_MEMORY.TX_DISABLE & datapath)
		{
			//Tx Disable , Disable Specify Lane
			//clear Tx DisAble Flag for this datapath
			SW_Flag.MODIFY_TX_DIS &= (~(datapath) );
			//Update current Tx States(0:Tx turn on)
			SM_Reg.Tx_temp &= (~(datapath) );//clear buffer but keep other datapath
			SM_Reg.Tx_temp |= ( (~(PAGE10_MEMORY.TX_DISABLE & datapath) ) & (datapath)  ); //Do not "OR" to other lanes
			
		}
		else if(SW_Flag.MODIFY_TX_DIS)
		{
			//clear tx disable if Tx Disable is DeAssert
			//clear Tx DisAble Flag for this datapath
			SW_Flag.MODIFY_TX_DIS &= (~(datapath) );
			//Update current Tx States(1:Tx turn on)
			SM_Reg.Tx_temp |= ( (~(PAGE10_MEMORY.TX_DISABLE & datapath) ) & (datapath) );		
		}
		
		
#if TXFORCESQ_ON		
		//Tx ForceSquelch
		if(PAGE10_MEMORY.TX_FORCE_SQUELCH & datapath)
		{
			//clear Tx DisAble Flag for this datapath
			SW_Flag.MODIFY_TX_FORCE_SQ &= (~(datapath) );
			//Tx Force Squelch, Squelch Specify Lane
			SM_Reg.Tx_Sq &= (~datapath); //clear buffer but keep other datapath
			SM_Reg.Tx_Sq |= (datapath & PAGE10_MEMORY.TX_FORCE_SQUELCH);			
		}
		else if(SW_Flag.MODIFY_TX_FORCE_SQ)
		{
			//clear Tx DisAble Flag for this datapath
			SW_Flag.MODIFY_TX_FORCE_SQ &= (~(datapath) );
			SM_Reg.Tx_Sq &= (~datapath); //clear squelch buffer for this DataPath
			
		}
#endif

		//clear PAVE/OMA Flag for this datapath
		if(SM_Reg.Pave_OMA)
		{
			SM_Reg.Pave_OMA &= (~datapath);
		}
		
		//Tx Control
		//PAVE
		if(LOWER_MEMORY.SOFTWARE_RESET & BIT5)
		{
			TxControl( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) | (~SM_Reg.Tx_temp));
			TX_ForceSQ( 0x00 );
		}
		else
		{
			//OMA
			TxControl( (~SM_Reg.Tx_temp) );
//			TX_ForceSQ( (SM_Reg.Mute_Lanes) | (SM_Reg.Tx_Sq) );	//ask DSP do squelch
			TX_ForceSQ( (SM_Reg.Tx_Sq) );	//ask DSP do squelch
		}


		
	}	
}

//CMIS4.0_190417, For Directly set the DataPath State(used in Transient State only)
static void setDataState2(uint8_t modifyCh, uint8_t State, uint8_t set_flag)
{
	uint8_t Channel, *stateAddress, checkLane, State_Change_flag, Latch = 0x00;
	
	//Set Pointer to SRAM Page 11h 0x80(128), DataPath State Indicators(128~131)
	stateAddress = &PAGE11_MEMORY.DATAPATH_STATE[0];
	
	//Verify the Application & Lanes(How many DataPath State Machine)
	for(Channel=0;Channel<CHANNEL_NUM;Channel++)
	{
		
		checkLane = (Channel & 0x01) << 2;//Channel = 0 ~ 7, checkBit = (0 ~ 1) * 4
		//DataPath Lanes Verify
		if( ((modifyCh>>Channel)&0x01)==0x01)
		{
			//save to DataPath State Register
			*stateAddress = (State << checkLane) | (*stateAddress & ~(0x0F << checkLane));
			//Update Latch for State Change Flag setting
			Latch |= (0x01 << Channel);
		}
		
		
		if(Channel & 0x01)
			stateAddress++;
	}
	
	//Reset the Interrupt_Flag, for verifying the flag should raise or not
	State_Change_flag = 0;
	
	if( (State == DATA_PATH_DEACTIVATED) && (set_flag == 1) )
	{
		//Exit Conditions for DataPathDeactivated is not satisfied, sets the State Change flag
		State_Change_flag = 1;
	}
	else if( (State == DATA_PATH_Initialized) && (set_flag == 1) )
	{
		//Exit Conditions for DATA_PATH_Initialized are not satisfied, sets the State Change flag
		State_Change_flag = 1;
	}
	else if( (State == DATA_PATH_ACTIVATED) && (set_flag == 1) )
	{
		//Exit Conditions for DATA_PATH_ACTIVATED is not satisfied, sets the State Change flag
		State_Change_flag = 1;
	}
	
	
	//raise up State Change flag
	if( State_Change_flag )
	{
		__disable_irq();
		PAGE11_MEMORY.L_LANE_STATE_CHANGE |= Latch;
		//LOWER_MEMORY.BankLane[0] |= Latch & (~PAGE10_MEMORY.M_LANE_STATE_CHANGE);
		#if CMIS5_0
			if(Latch)
				LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
		#else
			LOWER_MEMORY.BankLane[0] |= Latch;	//v11.17
		#endif
		__enable_irq();

		CheckMask(PAGE11_MEMORY.L_LANE_STATE_CHANGE, LANE_STATE_CHANGE_INT, PAGE10_MEMORY.M_LANE_STATE_CHANGE);
	}

}

/************************DataPathState Machine End*************************************/


