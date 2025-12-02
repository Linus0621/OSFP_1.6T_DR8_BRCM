/*
 * APP_ADC.h
 *
 *  Created on: Mar 28, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_APP_ADC_H_
#define INC_APP_ADC_H_

#include "stm32h5xx_hal_adc.h"


#define MOVING_AVERAGE_VCC_SAMPLES 8
#define MOVING_AVERAGE_VCC_SHIFT 3

#define MOVING_AVERAGE_TEMP_SAMPLES 8
#define MOVING_AVERAGE_TEMP_SHIFT 3

#define MOVING_AVERAGE_RSSI_SAMPLES 1
#define MOVING_AVERAGE_RSSI_SHIFT 0

//Thermister temperature parameter
#define ADC_RESOLUTION_MCU 4095.0f
#define THEM_B 3435.0f
//#define THEM_B 3930.0f
//#define Vref   2500

#define Ideal_Vcc 3300


#define Vref_INT_M		ADC_CHANNEL_VREFINT
#define Vcc_INT_M		ADC_CHANNEL_VBAT


//#define TEMPERATURE_M	ADC_CHANNEL_11	//3
//#define Vcc_DIG_M		ADC_CHANNEL_4	//14
#define ADC_RSSI0		ADC_CHANNEL_13	//4
#define ADC_RSSI1		ADC_CHANNEL_12	//13

#define Curr_M			ADC_CHANNEL_0	//5
#define P3V3_DC_M		ADC_CHANNEL_1	//6
#define P0V75_VDD_M		ADC_CHANNEL_14	//P0V73_VDD_M :7
#define P0V9_VAA_M		ADC_CHANNEL_15	//P1V2_VAA_M:8
#define P1V8_M			ADC_CHANNEL_18	//DSP//#define P1V5_M			ADC_CHANNEL_9
#define P3V63_LDD_M		ADC_CHANNEL_19	//#define P1V8_M			ADC_CHANNEL_18	//10
#define CurrMon_DSP		ADC_CHANNEL_7	//15
#define P1V8_LDD_M		ADC_CHANNEL_3	//new add

uint16_t DDMCalibration(uint16_t Value, uint8_t ValueM, uint8_t ValueL, int16_t Offset);
int16_t DDMITempCalibration(int16_t Value);
uint16_t DDMICalibrationTXP(uint16_t value, uint8_t channel);
void TxPowerBiasCalc(uint8_t channel);

void ChannelAlarmsWarnCheck(void);
void LatchPowerBias(uint8_t Channel);
void Internal_Monitor_DSP_P0V75(void);
void Internal_Monitor_DSP_P0V9(void);
void Internal_Monitor_DSP_P1V8(void);

void TemperatureInit(void);
void VccInit(void);
void resampleADC(void);

void ADC_Read(void);

#endif /* INC_APP_ADC_H_ */
