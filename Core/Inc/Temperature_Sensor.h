/*
 * Temperature_Sensor.h
 *
 *  Created on: Mar 28, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_TEMPERATURE_SENSOR_H_
#define INC_TEMPERATURE_SENSOR_H_

//uint16_t IndexCalc(uint16_t dacValue);
//int16_t CalcTemp(uint16_t Index, uint16_t AdcValue);
//int16_t ReadTemperature(uint16_t AdcValue);
uint8_t CalcTindex(int16_t IntTemperature);

#endif /* INC_TEMPERATURE_SENSOR_H_ */
