/*
 * I2C_Master.c
 *
 *  Created on: Apr 10, 2023
 *      Author: Eric_Lu
 */
#include "All_Include.h"

uint8_t LDD_TIA_I2C_M_W(uint8_t slave_addr, uint8_t reg_addr, uint8_t data)
{
	uint8_t Fail = 0;

	if(DEBUG_MEMORY.I2C_disable & 0x02)
		return 0;

	delay_ms(1);

	for(uint8_t times = 0; times < I2C_Redo_times; times++)
	{
		Fail = 	HAL_I2C_Mem_Write(&hi2c3, slave_addr, reg_addr, I2C_MEMADD_SIZE_8BIT, &data , 1, I2C_TIMEOUT);
		delay_us(20);
		if(Fail)
		{
			DEBUG_MEMORY.LDD_I2C_FAIL ++;
			HAL_I2C_DeInit(&hi2c3);
			MX_I2C3_Init();
			delay_us(20);
		}
		else
			break;
	}

	return Fail;
}


uint8_t LDD_TIA_I2C_M_R(uint8_t slave_addr, uint8_t reg_addr, uint8_t *buffer, uint8_t num_bytes)
{
	uint8_t Fail = 0;
	uint8_t Read_Buff = 0;

	if(DEBUG_MEMORY.I2C_disable & 0x02)
		return 0;

	delay_ms(1);

	for(uint8_t times = 0; times < I2C_Redo_times; times++)
	{
		Fail = 	HAL_I2C_Mem_Read(&hi2c3, slave_addr, reg_addr, I2C_MEMADD_SIZE_8BIT, &Read_Buff, num_bytes, I2C_TIMEOUT);
		delay_us(20);
		if(Fail)
		{
			DEBUG_MEMORY.LDD_I2C_FAIL ++;
			HAL_I2C_DeInit(&hi2c3);
			MX_I2C3_Init();
			delay_us(20);
		}
		else
		{
			*buffer = Read_Buff;
			break;
		}
	}

	return Fail;

}

void MACOM_I2C_M_RW(uint8_t slave_addr, uint8_t reg_addr, uint8_t data, uint8_t checkbit)
{
	uint8_t temp = 0;

	LDD_TIA_I2C_M_R(slave_addr, reg_addr, &temp, 1);

	temp &= ~checkbit;
	temp |= (data & checkbit);

	LDD_TIA_I2C_M_W(slave_addr, reg_addr, temp);
}



//DSP I2C Function
uint8_t DSP_I2C_M_W_SEQUENCE(uint8_t slave_addr, uint8_t reg_addr, uint8_t* data, uint8_t size)
{
	uint8_t Fail = 0;

	if(DEBUG_MEMORY.I2C_disable & 0x01)
		return 0;

	for(uint8_t times = 0; times < I2C_Redo_times; times++)
	{

		Fail = 	HAL_I2C_Mem_Write(&hi2c3, slave_addr, reg_addr, I2C_MEMADD_SIZE_8BIT, (uint8_t*)data , size , I2C_TIMEOUT);
		delay_us(20);
		if(Fail)
		{
			DEBUG_MEMORY.DSP_I2C_FAIL ++;
			HAL_I2C_DeInit(&hi2c3);
			MX_I2C3_Init();
			delay_ms(1);
		}
		else
			break;
	}

	return Fail;
}

uint8_t DSP_I2C_M_R_SEQUENCE(uint8_t slave_addr, uint8_t reg_addr, uint8_t* data, uint8_t size)
{
	uint8_t Fail = 0;

	if(DEBUG_MEMORY.I2C_disable & 0x01)
		return 0;

	for(uint8_t times = 0; times < I2C_Redo_times; times++)
	{

		Fail = 	HAL_I2C_Mem_Read(&hi2c3, slave_addr, reg_addr, I2C_MEMADD_SIZE_8BIT, (uint8_t*)data , size , I2C_TIMEOUT);
		delay_us(20);
		if(Fail)
		{
			DEBUG_MEMORY.DSP_I2C_FAIL ++;
			HAL_I2C_DeInit(&hi2c3);
			MX_I2C3_Init();
			delay_ms(1);
		}
		else
			break;
	}

	return Fail;
}






