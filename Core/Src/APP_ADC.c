/*
 * APP_ADC.c
 *
 *  Created on: Mar 28, 2023
 *      Author: Eric_Lu
 */

#include "All_Include.h"
#include "math.h"

uint32_t adc_result = 0;
uint32_t calculate_buf;
uint16_t RSSI[8] = {0};
uint16_t RSSI_buf;
uint16_t DSP_P0V75 = 0 , DSP_P0V9 = 0, DSP_P1V8 = 0;
uint16_t P3V3_DC = 0, P3V63_LDD = 0, LDD_P1V8 = 0, VCC_DIG = 0;
uint16_t Current = 0;
uint16_t temp = 0;
static float Real_Vcc = 0;//unit : mV
uint16_t MCU_Vcc = 0;
int16_t unCalTemperature;
uint8_t RSSI_counter;
static uint8_t RSSI_channel[2] = {0};
#if MOVING_AVERAGE
static uint16_t VccArray[MOVING_AVERAGE_VCC_SAMPLES] = {0};
static uint8_t VccIndex = 0;
static uint32_t SumVDD;

static int16_t ThermistorArray[MOVING_AVERAGE_TEMP_SAMPLES] = {0};
static uint8_t ThermistorIndex = 0;
static int32_t SumThermistor;

static uint8_t RSSI_Index[2];
#endif

float Vref = 3.3f;



////////////////////////////////////////////////////////////////////////////////
// DDM Calibration with Scale and Offset
// Apply scale and offset and return unsigned int calibrated DDM
////////////////////////////////////////////////////////////////////////////////
uint16_t DDMCalibration(uint16_t Value, uint8_t ValueM, uint8_t ValueL, int16_t Offset)
{
	int32_t CalibOut;

	CalibOut = ((int32_t) Value * ValueM)>>ValueL;
	Offset = (int16_t) _16bit_swap((uint16_t)Offset);
	CalibOut += Offset;

	if(CalibOut < 0)
		CalibOut = 0;

	return (uint16_t)CalibOut;
}
////////////////////////////////////////////////////////////////////////////////
// DDM Calibration with Scale and Offset
// Apply scale and offset and return signed int calibrated DDM
////////////////////////////////////////////////////////////////////////////////
int16_t DDMITempCalibration(int16_t Value)
{
	int32_t CalibOut;


	if(!(CALIB_GB.TempSelect & 0x02))	//1-slope calibration
	{
		CalibOut = ((int32_t) Value * CALIB_GB.TEMP_SCALE2M);

		CalibOut = CalibOut >> CALIB_GB.TEMP_SCALE2D;

		CalibOut += (int16_t) _16bit_swap((uint16_t)CALIB_GB.TEMP_OFFSET2);
	}
	else								//3-slope calibration
	{
		if(Value < (int16_t) _16bit_swap((uint16_t)CALIB_GB.NegativeThreshold))
		{
			CalibOut = ((int32_t) Value * CALIB_GB.TEMP_SCALE1M);

			CalibOut = CalibOut >> CALIB_GB.TEMP_SCALE1D;

			CalibOut += (int16_t) _16bit_swap((uint16_t)CALIB_GB.TEMP_OFFSET1);
		}
		else if(Value < (int16_t) _16bit_swap((uint16_t)CALIB_GB.UpperThreshold))
		{
			CalibOut = ((int32_t) Value * CALIB_GB.TEMP_SCALE2M);

			CalibOut = CalibOut >> CALIB_GB.TEMP_SCALE2D;

			CalibOut += (int16_t) _16bit_swap((uint16_t)CALIB_GB.TEMP_OFFSET2);
		}
		else
		{
			CalibOut = ((int32_t) Value * CALIB_GB.TEMP_SCALE3M);

			CalibOut = CalibOut >> CALIB_GB.TEMP_SCALE3D;

			CalibOut += (int16_t) _16bit_swap((uint16_t)CALIB_GB.TEMP_OFFSET3);
		}

	}

	return (int16_t)CalibOut;
}
uint16_t DDMICalibrationTXP(uint16_t value, uint8_t _channel)
{
	int32_t CalibOut;

#if TXP_THREE_SLOPE_WITH_DDMI_TEMP
	int16_t Now_Temp = (int16_t)_16bit_swap((uint16_t)LOWER_DDMI.TEMPERATURE);
#else
	int16_t Now_Temp = (int16_t)_16bit_swap((uint16_t)DEBUG_MEMORY.unCalTemperature);
#endif

	//變更TxP Calibration方式，新增Const變數。原先Calibration公式修改為: y = ax + b + (MPD_ADC * Const).
	int32_t ConstOut;
	uint8_t CONST_ScaleM;
	uint8_t CONST_ScaleL;

	int8_t 	ScaleM;
	uint8_t ScaleL;
	int32_t Offset;


	if(!(CALIB_TXP.TXPSelect & 0x01))
	{ 	//Single point calibration
		ScaleM = CALIB_CH.TXP_SCALEM[_channel];
		ScaleL = CALIB_CH.TXP_SCALED[_channel];
		Offset = _32bit_swap(CALIB_CH.TXP_OFFSET[_channel]);
	}
	else
	{   //(Three point calibration)
		if(Now_Temp < (int16_t)_16bit_swap(CALIB_TXP.NegativeThreshold))
		{
			ScaleM = CALIB_TXP.TXP_LOW_SCALEM[_channel];
			ScaleL = CALIB_TXP.TXP_LOW_SCALED[_channel];
			Offset = _32bit_swap(CALIB_TXP.TXP_LOW_OFFSET[_channel]);
		}
		else if(Now_Temp < (int16_t)_16bit_swap(CALIB_TXP.UpperThreshold))
		{
			ScaleM = CALIB_CH.TXP_SCALEM[_channel];
			ScaleL = CALIB_CH.TXP_SCALED[_channel];
			Offset = _32bit_swap(CALIB_CH.TXP_OFFSET[_channel]);
		}
		else
		{
			ScaleM = CALIB_TXP.TXP_HIGH_SCALEM[_channel];
			ScaleL = CALIB_TXP.TXP_HIGH_SCALED[_channel];
			Offset = _32bit_swap(CALIB_TXP.TXP_HIGH_OFFSET[_channel]);
		}

	}

	//變更TxP Calibration方式，新增Const變數。原先Calibration公式修改為: y = ax + b + (MPD_ADC * Const).
	CONST_ScaleM = CALIB_TXP.TXP_CONST_SCALEM[_channel];
	CONST_ScaleL = CALIB_TXP.TXP_CONST_SCALED[_channel];
	ConstOut = ((int32_t)value * CONST_ScaleM);
	ConstOut = ConstOut >> CONST_ScaleL;


	CalibOut = ((int32_t)Now_Temp * ScaleM);
	CalibOut = CalibOut >> ScaleL;
	CalibOut += (Offset + ConstOut);

	if(CalibOut <= 0)
	{
		CalibOut = DDMI_DEASSERT_VALUE;
	}

	return (uint16_t)CalibOut;
}

void TxPowerBiasCalc(uint8_t _channel)
{
	uint32_t calcBuf;
	uint16_t TxPower = 0, TxBias = 0, txMon, biasValue;
	uint8_t dataPathState, checkBit, txDisBuf;


	txMon = _16bit_swap(DEBUG_MEMORY.TXMON_VALUE[_channel]);//Copy txMon from debug

	txDisBuf = DEBUG_MEMORY.TXD_STATUS;
	//Read from Const Value Bias


	calcBuf = txMon;


	biasValue = calcBuf;


	checkBit = 0x01 << _channel;
	dataPathState = (PAGE11_MEMORY.DATAPATH_STATE[_channel >> 1] >> ((_channel & 0x01) << 2)) & 0x0F;

	if(txDisBuf & checkBit)
	{
		PAGE11_DDMI.TX_BIAS_CURR[_channel] = 0;
		__disable_irq();
		PAGE11_MEMORY.TX_BIAS_CURR[_channel] = 0;
		__enable_irq();


		PAGE11_DDMI.TX_POWER[_channel] = _16bit_swap(DDMI_DEASSERT_VALUE);
		__disable_irq();

		PAGE11_MEMORY.TX_POWER[_channel] = PAGE11_DDMI.TX_POWER[_channel];
		__enable_irq();

		//CMIS4.0_190522, Latch Low Alarm/Warn if in DataPath Initialized~Activated
		if( (dataPathState >= DATA_PATH_ACTIVATED ) && (DEBUG_MEMORY.OneRoundDone == 0x0F))
		{
#if !CUSTOMIZABLE_A0
			if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT1)//Implement when Page01h Byte160 bit[1] is 1.
#endif
			{
				PAGE11_MEMORY.L_TX_POWER_L_ALARM |= checkBit;
				PAGE11_MEMORY.L_TX_POWER_L_WARN |= checkBit;

				#if CMIS5_0
					LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
				#else
					LOWER_MEMORY.BankLane[0] |= checkBit;	//v11.17
				#endif
			}
#if !CUSTOMIZABLE_A0
			if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT0)//Implement when Page01h Byte160 bit[0] is 1.
#endif
			{
				PAGE11_MEMORY.L_TX_BIAS_L_ALARM |= checkBit;
				PAGE11_MEMORY.L_TX_BIAS_L_WARN |= checkBit;

				#if CMIS5_0
					LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
				#else
					LOWER_MEMORY.BankLane[0] |= checkBit;	//v11.17
				#endif
			}
		}
	}
	else
	{
		//Calibrate Tx Power & Bias
#if !CUSTOMIZABLE_A0
		if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT1)//Implement when Page01h Byte160 bit[1] is 1.
#endif
		{
			TxPower = DDMICalibrationTXP(txMon, _channel);
			PAGE11_DDMI.TX_POWER[_channel] = _16bit_swap(TxPower);
			__disable_irq();
			PAGE11_MEMORY.TX_POWER[_channel] = PAGE11_DDMI.TX_POWER[_channel];
			__enable_irq();
		}

#if !CUSTOMIZABLE_A0
		if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT0)//Implement when Page01h Byte160 bit[0] is 1.
#endif
		{
			TxBias = DDMCalibration(biasValue, CALIB_CH.BMON_SCALEM[_channel], CALIB_CH.BMON_SCALED[_channel], CALIB_CH.BMON_OFFSET[_channel]);
			PAGE11_DDMI.TX_BIAS_CURR[_channel] = _16bit_swap(TxBias);
			__disable_irq();
			PAGE11_MEMORY.TX_BIAS_CURR[_channel] = PAGE11_DDMI.TX_BIAS_CURR[_channel];
			__enable_irq();
		}

	}
}

////////////////////////////////////////////////////////////////////////////////
// ADC & DDMI Function														  //
////////////////////////////////////////////////////////////////////////////////
static void ADC_Config(uint32_t target)
{
	ADC_ChannelConfTypeDef ADC_ChanConf;

	ADC_ChanConf.Channel = target;
	ADC_ChanConf.SingleDiff = ADC_SINGLE_ENDED;
	ADC_ChanConf.Rank = ADC_REGULAR_RANK_1;
	ADC_ChanConf.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;
	ADC_ChanConf.OffsetNumber = ADC_OFFSET_NONE;
	ADC_ChanConf.Offset = 0;

	HAL_ADC_ConfigChannel(&hadc1,&ADC_ChanConf);
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1,10);
}

static void ADC2_Config(uint32_t target)
{
	ADC_ChannelConfTypeDef ADC_ChanConf;

	ADC_ChanConf.Channel = target;
	ADC_ChanConf.SingleDiff = ADC_SINGLE_ENDED;
	ADC_ChanConf.Rank = ADC_REGULAR_RANK_1;
	ADC_ChanConf.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;
	ADC_ChanConf.OffsetNumber = ADC_OFFSET_NONE;
	ADC_ChanConf.Offset = 0;

	HAL_ADC_ConfigChannel(&hadc2,&ADC_ChanConf);
	HAL_ADC_Start(&hadc2);
	HAL_ADC_PollForConversion(&hadc2,10);
}

static float temp_calculate(uint16_t adc_value)
{
	const float Rp = 10000;
	const float T2 = (273.15f + 25);
	const float Bx = THEM_B;
	const float Ka = 273.15f;

	double DDMI_RTH = 10000 *(adc_value/ADC_RESOLUTION_MCU*Vref)/(Vref - adc_value/ADC_RESOLUTION_MCU*Vref);
	double DDMI_temp = DDMI_RTH / (double)Rp;
	DDMI_temp = log(DDMI_temp);
	DDMI_temp /= (double)Bx;
	DDMI_temp += 1/(double)T2;
	DDMI_temp = 1/DDMI_temp;
	DDMI_temp -= (double)Ka;

	return (float)DDMI_temp;
	//return (float)(1/(log(10*(adc_value/ADC_RESOLUTION_MCU*Real_Vcc)/(Vref -adc_value/ADC_RESOLUTION_MCU*Real_Vcc)/10)/THEM_B+1/(25+273.15f))-273.15f);
}

static void VrefInit(void)
{
	uint32_t ADC_Value_BUF = 0;
	uint16_t VREF_INT_CAL = *VREFINT_CAL_ADDR;

	uint16_t ADC_CAL_timeout = 100;


	LL_ADC_StartCalibration(ADC1, ADC_SINGLE_ENDED);//ADC Calibration initial.

	while(LL_ADC_IsCalibrationOnGoing(ADC1))
	{
		ADC_CAL_timeout--;
		if(ADC_CAL_timeout == 0)
			break;
	}

	ADC_Config(Vref_INT_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);

	Vref = (VREFINT_CAL_VREF * VREF_INT_CAL / ADC_Value_BUF) / 1000.0f;//單位 : 1V

}

void VccInit(void)
{
//	VrefInit();

	uint32_t ADC_Value_BUF = 0;
	uint16_t ADC_CAL_timeout = 100;

	LL_ADC_StartCalibration(ADC2, ADC_SINGLE_ENDED);//ADC Calibration initial.
	while(LL_ADC_IsCalibrationOnGoing(ADC2))
	{
		ADC_CAL_timeout--;
		if(ADC_CAL_timeout == 0)
			break;
	}
	ADC2_Config(Vcc_INT_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc2);
	Real_Vcc = 4 * (ADC_Value_BUF / ADC_RESOLUTION_MCU * Vref) * 1000;	//單位 : 1mV		//MCU VCC = VBAT = 4 * INT_VBAT_MON

	MCU_Vcc = Real_Vcc * 10;//MSA 單位 : 0.1mV
	DEBUG_MEMORY.MCU_VCC = _16bit_swap((uint16_t)MCU_Vcc);
	MCU_Vcc = DDMCalibration((uint16_t)MCU_Vcc, CALIB_GB.MCU_VCC_SCALEM, CALIB_GB.MCU_VCC_SCALED, CALIB_GB.MCU_VCC_OFFSET);

#if MOVING_AVERAGE
	for(uint8_t i=0; i<MOVING_AVERAGE_VCC_SAMPLES; i++)
	{
		VccArray[i] = MCU_Vcc;
		SumVDD += MCU_Vcc;
	}
#endif

#if !CUSTOMIZABLE_A0
	if(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)//Implement when Page01h Byte159 bit[0] is 1.
#endif
	{
		LOWER_DDMI.VCC = _16bit_swap((uint16_t)MCU_Vcc);
		__disable_irq();
		LOWER_MEMORY.VCC = LOWER_DDMI.VCC;//Update VDD at lower memory map
		__enable_irq();
	}

	MCU_Vcc = 0;



}


//void TemperatureInit(void)
//{
//	uint32_t ADC_Value_BUF = 0;
//
//	ADC_Config(TEMPERATURE_M);
//
//
//	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
//
//
//	DEBUG_MEMORY.ExternalTemp_ADC = _16bit_swap(ADC_Value_BUF);
//	unCalTemperature = ADC_Value_BUF;
//
//	//Calculation Temperature Index
//	unCalTemperature =(int16_t)(temp_calculate(unCalTemperature) * 256.0f);
//
//	#if !TXP_THREE_SLOPE_WITH_DDMI_TEMP
//	DEBUG_MEMORY.unCalTemperature = (int16_t)_16bit_swap((uint16_t)unCalTemperature);
//	#endif
//
//	#if MOVING_AVERAGE
//	for(uint8_t i=0; i<MOVING_AVERAGE_TEMP_SAMPLES; i++)
//	{
//		ThermistorArray[i] = ADC_Value_BUF;
//		SumThermistor += ADC_Value_BUF;
//	}
//	#endif
//	//Calculation Temperature Index
//	DEBUG_MEMORY.TINTEX = CalcTindex(unCalTemperature);
//
//	#if !CUSTOMIZABLE_A0
//	if(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)//Implement when Page01h Byte159 bit[0] is 1.
//	#endif
//	{
//		LOWER_DDMI.TEMPERATURE = (int16_t)_16bit_swap((uint16_t)unCalTemperature);
//		__disable_irq();
//		LOWER_MEMORY.TEMPERATURE = LOWER_DDMI.TEMPERATURE;
//		__enable_irq();
//	}
//}



void LatchPowerBias(uint8_t Channel)
{
	LatchRxPower(Channel);
	LatchTxBias(Channel);
	LatchTxPower(Channel);
}

void ChannelAlarmsWarnCheck(void)
{
	if(DEBUG_MEMORY.OneRoundDone == 0xFF)
	{
		ReadTXFault();//Tx Fault from TxBias HA flag

		//ALL channel Check if Tx need to Turn off or Squelch (Due to Tx LOS)
		TxSQCtrl(0xFF);

		for(uint8_t channel = 0; channel < CHANNEL_NUM; channel+=2)
		{
			LatchPowerBias(channel);
		}
	}
}

static void Vref_UPDATE(void)
{
	uint32_t ADC_Value_BUF = 0;
	uint16_t VREF_INT_CAL = *VREFINT_CAL_ADDR;


	ADC_Config(Vref_INT_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);

	Vref = (VREFINT_CAL_VREF * VREF_INT_CAL / ADC_Value_BUF) / 1000.0f;//單位 : 1V
}

//////////////////////////////////////////////////////////////////////////////
//  							DDMI UPDATE									//
//////////////////////////////////////////////////////////////////////////////

static void DDMI_Vcc_UPDATE(void)
{
	uint32_t ADC_Value_BUF = 0;

	ADC_Config(ADC_CHANNEL_VREFINT);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);

	Real_Vcc = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV

	MCU_Vcc = (uint16_t)Real_Vcc * 10;//MSA 單位 : 0.1mV


	DEBUG_MEMORY.MCU_VCC = _16bit_swap((uint16_t)MCU_Vcc);

	#if MOVING_AVERAGE
		SumVDD -= VccArray[VccIndex];
		VccArray[VccIndex] = MCU_Vcc;
		SumVDD += MCU_Vcc;
		if(VccIndex)
			VccIndex--;
		else
			VccIndex = MOVING_AVERAGE_VCC_SAMPLES - 1;

		MCU_Vcc = SumVDD >> MOVING_AVERAGE_VCC_SHIFT;
	#endif


	MCU_Vcc = DDMCalibration((uint16_t)MCU_Vcc, CALIB_GB.MCU_VCC_SCALEM, CALIB_GB.MCU_VCC_SCALED, CALIB_GB.MCU_VCC_OFFSET);

#if !CUSTOMIZABLE_A0
	if(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)//Implement when Page01h Byte159 bit[0] is 1.
#endif
	{
		LOWER_DDMI.VCC = _16bit_swap((uint16_t)MCU_Vcc);
		__disable_irq();
		LOWER_MEMORY.VCC = LOWER_DDMI.VCC;//Update VDD at lower memory map
		__enable_irq();

		VccAlarmWarnsCheck();
	}
}




//static void DDMI_TEMPERATURE_UPDATE(void)
//{
//	if(CALIB_GB.TempSelect & BIT0)	//BIT0 = 1 -> Internal MCU Temperature , immediately exit this casse
//	{
//		return;
//	}
//
//	ADC_Config(TEMPERATURE_M);
//
//	temp = HAL_ADC_GetValue(&hadc1);
//
//	DEBUG_MEMORY.ExternalTemp_ADC = _16bit_swap(temp);
//
//	unCalTemperature = temp;
//
//	#if MOVING_AVERAGE
//		SumThermistor -= ThermistorArray[ThermistorIndex];
//		ThermistorArray[ThermistorIndex] = unCalTemperature;
//		SumThermistor += unCalTemperature;
//		if(ThermistorIndex)
//			ThermistorIndex--;
//		else
//			ThermistorIndex = MOVING_AVERAGE_TEMP_SAMPLES - 1;
//
//		unCalTemperature = SumThermistor >> MOVING_AVERAGE_TEMP_SHIFT;
//	#endif
//
//
//	//Calculation Temperature Index
//	unCalTemperature =(int16_t)(temp_calculate(unCalTemperature) * 256.0f);
//	DEBUG_MEMORY.TINTEX = CalcTindex(unCalTemperature);
//
//	#if !TXP_THREE_SLOPE_WITH_DDMI_TEMP
//		DEBUG_MEMORY.unCalTemperature = (int16_t)_16bit_swap((uint16_t)unCalTemperature);	//report w/o average
//	#endif
//
//	//Apply Calibration
//	temp = DDMITempCalibration(unCalTemperature);
//
//	#if !CUSTOMIZABLE_A0
//	if(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)//Implement when Page01h Byte159 bit[0] is 1.
//	#endif
//	{
//		LOWER_DDMI.TEMPERATURE = (int16_t)_16bit_swap((uint16_t)temp);
//		__disable_irq();
//		LOWER_MEMORY.TEMPERATURE = LOWER_DDMI.TEMPERATURE;
//		__enable_irq();
//
//		TempAlarmWarnsCheck();
//	}
//}

static void DDMI_INTERNAL_TEMPERATURE_UPDATE(void)
{
//	if(!(CALIB_GB.TempSelect & BIT0))	//BIT0 = 1 -> Internal MCU Temperature , immediately exit this casse
//	{
//		return;
//	}

	uint32_t ADC_Value_BUF = 0;
	int16_t Temperature = 0;


	ADC_Config(ADC_CHANNEL_TEMPSENSOR);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);

	//During initialization, read temperature data from MCU.
	//unit : C
	Temperature = __LL_ADC_CALC_TEMPERATURE(Real_Vcc, ADC_Value_BUF, LL_ADC_RESOLUTION_12B);

	//MSA unit : 1/256 C
	unCalTemperature = Temperature << 8;


	#if !TXP_THREE_SLOPE_WITH_DDMI_TEMP
		DEBUG_MEMORY.unCalTemperature = (int16_t)_16bit_swap((uint16_t)unCalTemperature);
	#endif

#if MOVING_AVERAGE
	SumThermistor -= ThermistorArray[ThermistorIndex];
	ThermistorArray[ThermistorIndex] = unCalTemperature;
	SumThermistor += unCalTemperature;
	if(ThermistorIndex)
		ThermistorIndex--;
	else
		ThermistorIndex = MOVING_AVERAGE_TEMP_SAMPLES - 1;

	unCalTemperature = SumThermistor >> MOVING_AVERAGE_TEMP_SHIFT;
#endif

	//Calculation Temperature Index
	DEBUG_MEMORY.TINTEX = CalcTindex(unCalTemperature);

	//Apply Calibration
	temp = DDMITempCalibration(unCalTemperature);

	#if !CUSTOMIZABLE_A0
	if(PAGE01_MEMORY.PAGE1_MEMORY[31] & BIT0)//Implement when Page01h Byte159 bit[0] is 1.
	#endif
	{
		LOWER_DDMI.TEMPERATURE = (int16_t)_16bit_swap((uint16_t)temp);
		__disable_irq();
		LOWER_MEMORY.TEMPERATURE = LOWER_DDMI.TEMPERATURE;
		__enable_irq();

		TempAlarmWarnsCheck();
	}
}

static void DDMI_RSSI_UPDATE(uint8_t die)
{
	uint32_t ADC_Value_BUF = 0;
	uint16_t RSSI_buf;
	uint8_t checkBit, dataPathState;

	uint8_t TIA_CH = RSSI_channel[die] + (die << 2);

//	if((LOWER_MEMORY.STATUS[1] & 0x0E) != MODULE_READY)//TIA CMD execute in MODULE_READY state
//	{
//		return;
//	}



	if(die == 0)
		ADC_Config(ADC_RSSI0);
	else if(die == 1)
		ADC_Config(ADC_RSSI1);
	else
		return;

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);

	RSSI_buf = (uint16_t)((float)ADC_Value_BUF*(Real_Vcc/Ideal_Vcc));

	#if MOVING_AVERAGE
		SW_Flag.RSSI_Array[TIA_CH][RSSI_Index[die]] = (uint16_t)(RSSI_buf);

		SW_Flag.Sum_RSSI[TIA_CH] = 0;	//clean
		for(RSSI_counter=0;RSSI_counter<MOVING_AVERAGE_RSSI_SAMPLES;RSSI_counter++)
			SW_Flag.Sum_RSSI[TIA_CH] += SW_Flag.RSSI_Array[TIA_CH][RSSI_counter];

		if(RSSI_channel[die] == 3)
		{
			if(RSSI_Index[die])
				RSSI_Index[die] --;
			else
				RSSI_Index[die] = MOVING_AVERAGE_RSSI_SAMPLES - 1;
		}

		RSSI[TIA_CH] = SW_Flag.Sum_RSSI[TIA_CH] >> MOVING_AVERAGE_RSSI_SHIFT;


	#else
		RSSI[RSSI_channel] = (uint16_t)(RSSI_buf);
	#endif

	DEBUG_MEMORY.RSSI_VALUE[TIA_CH] = _16bit_swap(RSSI[TIA_CH]);

	checkBit = 0x01 << TIA_CH;
	dataPathState = (PAGE11_MEMORY.DATAPATH_STATE[TIA_CH >> 1] >> ((TIA_CH & 0x01) << 2)) & 0x0F;
	if(CALIB_GB.LOSSelect)//Compare ADC Value
	{
		//LOS Assert
		if(RSSI[TIA_CH] < _16bit_swap(CALIB_GB.LOSAssert[TIA_CH]))
			MSA_FLAG.RxLosStatus |= checkBit;

		//LOS Deassert
		if(MSA_FLAG.RxLosStatus & checkBit) //RXLOS2
			if(RSSI[TIA_CH] >= _16bit_swap(CALIB_GB.LOSDeAssert[TIA_CH]))
				MSA_FLAG.RxLosStatus &= ~checkBit;
	}

	//CMIS4.0_190522, Remove PAGE10_MEMORY.TRX_DATAPATH_ENABLE
	if((MSA_FLAG.RxLosStatus & checkBit) )
	{ //RXLOS2
// 		PAGE11_DDMI.RX_POWER[channel] = 0;
		PAGE11_DDMI.RX_POWER[TIA_CH] = _16bit_swap(DDMI_DEASSERT_VALUE);//強制塞成deassert時的數值，定義再OptionFunction.h裡面

		__disable_irq();
			PAGE11_MEMORY.RX_POWER[TIA_CH] = PAGE11_DDMI.RX_POWER[TIA_CH];
		__enable_irq();


		#if !CUSTOMIZABLE_A0
		if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT2)//Implement when Page01h Byte160 bit[2] is 1.
		#endif
		{
			//CMIS4.0_190522, Latch Rx Low Alarm/Warn if in DataPath Initialized~Activated
			if( dataPathState >= DATA_PATH_ACTIVATED )
			{
				MSA_FLAG.RxPowerStatus[1] |= checkBit;
				MSA_FLAG.RxPowerStatus[3] |= checkBit;
				PAGE11_MEMORY.L_RX_POWER_L_ALARM |= checkBit;
				PAGE11_MEMORY.L_RX_POWER_L_WARN |= checkBit;
				//LOWER_MEMORY.BankLane[0] |= (checkBit & (~PAGE10_MEMORY.M_RX_POWER_L_ALARM)) | (checkBit & (~PAGE10_MEMORY.M_RX_POWER_L_WARN));
				#if CMIS5_0
					LOWER_MEMORY.BankLane[0] |= FlagsSummaryPage11h;
				#else
					LOWER_MEMORY.BankLane[0] |= checkBit;	//v11.17
				#endif

			}
		}
	}
	else
	{
		#if !CUSTOMIZABLE_A0
		if(PAGE01_MEMORY.PAGE1_MEMORY[32] & BIT2)//Implement when Page01h Byte160 bit[2] is 1.
		#endif
		{
			RSSI_buf = DDMCalibration(RSSI[TIA_CH], CALIB_CH.RX_SCALEM[TIA_CH], CALIB_CH.RX_SCALED[TIA_CH], CALIB_CH.RX_OFFSET[TIA_CH]);
			if(RSSI_buf <= 0)
			{
				RSSI_buf = DDMI_DEASSERT_VALUE;
			}
			PAGE11_DDMI.RX_POWER[TIA_CH] = _16bit_swap(RSSI_buf);

			__disable_irq();
			PAGE11_MEMORY.RX_POWER[TIA_CH] = PAGE11_DDMI.RX_POWER[TIA_CH];
			__enable_irq();
		}
	}


	if(RSSI_channel[die] >= 3)
		RSSI_channel[die] = 0;
	else
		RSSI_channel[die]++;

	TIA_RSSI_switch_channel(die, TIA_CH_MAP[RSSI_channel[die] + (die << 2)]);//RSSI channel switch to next channel
}

static void Internal_Monitor_Current(void)
{
	uint32_t ADC_Value_BUF = 0;
	float Imon = 0;
	ADC_Config(Curr_M);

	uint16_t R = _16bit_swap(CALIB_GB.R_current_ICC1);

	if(R == 0)
		R = 1;

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	Current = ADC_Value_BUF;
	DEBUG_MEMORY.Current_monitor_ADC = _16bit_swap(Current);

	Imon = (float)Current * Real_Vcc * 1000 / 4095;//(uV)
	//Imon /= 15800;//R = 15.8k (uA)
	Imon /= R;// unit : uA //Eric modify.
	Imon *= 82000;//from datasheet S = 82000

	Current = Imon / 1000;//(mA)

	DEBUG_MEMORY.Current_monitor = _16bit_swap(Current);
}

static void Internal_Monitor_Current_DSP(void)
{
	uint32_t ADC_Value_BUF = 0;
	float Imon = 0;
	ADC_Config(CurrMon_DSP);

	uint16_t R = _16bit_swap(CALIB_GB.R_current_ICC2);

	if(R == 0)
		R = 1;

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	Current = ADC_Value_BUF;
	//DEBUG_MEMORY.Current_monitor_ADC = _16bit_swap(Current);

	Imon = (float)Current * Real_Vcc * 1000 / 4095;//(uV)
	//Imon /= 15800;//R = 15.8k (uA)
	Imon /= R;// unit : uA //Eric modify.
	Imon *= 82000;//from datasheet S = 82000

	Current = Imon / 1000;//(mA)

	DEBUG_MEMORY.Current_monitor_DSP = _16bit_swap(Current);
}

void Internal_Monitor_DSP_P0V75(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P0V75_VDD_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	DSP_P0V75 = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	DEBUG_MEMORY.DSP_P0V75 = _16bit_swap(DSP_P0V75);

}

void Internal_Monitor_DSP_P0V9(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P0V9_VAA_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	DSP_P0V9 = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	DEBUG_MEMORY.DSP_P0V9 = _16bit_swap(DSP_P0V9);
}

void Internal_Monitor_DSP_P1V8(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P1V8_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	DSP_P1V8 = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	DEBUG_MEMORY.DSP_P1V8 = _16bit_swap(DSP_P1V8);
}

static void Internal_Monitor_P3V3_DC(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P3V3_DC_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	P3V3_DC = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	P3V3_DC *= 2;
	DEBUG_MEMORY.P3V3_DC_monitor = _16bit_swap(P3V3_DC);
}

static void Internal_Monitor_P3V63_LDD(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P3V63_LDD_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	P3V63_LDD = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	P3V63_LDD *=2;
	DEBUG_MEMORY.P3V63_LDD_monitor = _16bit_swap(P3V63_LDD);
}

static void Internal_Monitor_LDD_P1V8(void)
{
	uint32_t ADC_Value_BUF = 0;
	ADC_Config(P1V8_LDD_M);

	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
	LDD_P1V8 = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
	DEBUG_MEMORY.P1V8_LDD_monitor = _16bit_swap(LDD_P1V8);
}

//static void Internal_Monitor_VCC_DIG(void)
//{
//	uint32_t ADC_Value_BUF = 0;
//	ADC_Config(Vcc_DIG_M);
//
//	ADC_Value_BUF = HAL_ADC_GetValue(&hadc1);
//
//	VCC_DIG = (uint16_t)((float)ADC_Value_BUF*((Vref*1000)/ADC_RESOLUTION_MCU));//單位 : 1mV
//	VCC_DIG *= 2;
//
//	DEBUG_MEMORY.VCC_DIG_monitor = _16bit_swap(VCC_DIG);
//}

void resampleADC(void)
{
	//Clear Counter for reading the drivers
	Device_has_Read_Times = 0;

	//Clear Flag for reading the drivers
	//when this flag raise,MCU will Update RSSI...
	DEBUG_MEMORY.Now_State &= ~FLAG_SETTING;

	//Clear Counter for LDD Reading
	DEBUG_MEMORY.OneRoundDone = 0;
	//MSA_FLAG.HostChkLOLStatus = 0;
	//MSA_FLAG.MediaChkLOLStatus = 0;
}


void ADC_Read(void)
{
	static uint8_t channel = 0;
//	static uint8_t Device_has_Read_Times = 0;

	switch(channel)
	{

		case 0://ADC Vcc = VBAT
			DDMI_Vcc_UPDATE();
			channel++;
			break;

		case 1://ADC_TEMP// External Thermistor Temp
//			DDMI_TEMPERATURE_UPDATE();
			channel++;
			break;

		case 2://MCU Internal Temp
			DDMI_INTERNAL_TEMPERATURE_UPDATE();
			channel++;
			break;

		case 3://TIA1 RSSI
			DDMI_RSSI_UPDATE(0);
			channel++;
			break;

		case 4://TIA2 RSSI
			DDMI_RSSI_UPDATE(1);
			channel++;
			break;

		case 5:
//			Internal_Monitor_Current();
			channel++;
			break;
		case 6:
//			Internal_Monitor_P3V3_DC();
			channel++;
			break;
		case 7:
//			Internal_Monitor_DSP_P0V75();
			channel++;
			break;
		case 8:
//			Internal_Monitor_DSP_P0V9();
			channel++;
			break;
		case 9:
//			Internal_Monitor_DSP_P1V8();
			channel++;
			break;
		case 10:
//			Internal_Monitor_P3V63_LDD();
			channel++;
			break;
		case 11:
//			Internal_Monitor_Current_DSP();
			channel++;
			break;
		case 12:
//			Internal_Monitor_LDD_P1V8();
			channel++;
			break;
		case 13:
//			Internal_Monitor_VCC_DIG();
			channel++;
			break;
		case 14:
//			Vref_UPDATE();
			//DSP_GET_Temperature();
			channel++;
			break;


		default:
			channel = 0;
			Device_has_Read_Times++;

			if(Device_has_Read_Times >= 10)
			{
				Device_has_Read_Times = 0;
				DEBUG_MEMORY.Now_State |= FLAG_SETTING;
			}

			break;
	}

}


