/*
 * APP_EEPROM.c
 *
 *  Created on: Mar 20, 2023
 *      Author: Eric_Lu
 */

#include "main.h"
#include "i2c.h"
#include "I2C_Master.h"
#include "APP_EEPROM.h"


#ifdef _ExtEEPROM_

const char *EEPROM_Chk_key = "AOIC";

void EEPROM_PAGE_WRITE(uint16_t eeprom_reg, uint8_t*data, uint16_t byte_length)
{
	uint8_t eeprom_block = (eeprom_reg & 0x0F00)>>7;
	uint8_t eeprom_adress = (eeprom_reg & 0x00FF);
	uint8_t slave_addr = 0xA0 | eeprom_block;
	uint16_t eeprom_length = byte_length;
	uint16_t first_write_length = 0;
	uint16_t data_offset = 0;
	uint8_t eeprom_addr,page_count,i;

	if(byte_length > 16)
	{

		page_count = byte_length >> 4;//calculate how many pages need to write

		//If not start from 0 means need to write over page
		if((eeprom_adress & 0x0F) != 0)
		{
			first_write_length = 16 - (eeprom_adress & 0x0F);
			HAL_I2C_Mem_Write(&hi2c3, slave_addr, eeprom_adress, I2C_MEMADD_SIZE_8BIT, data , first_write_length, I2C_TIMEOUT);
			HAL_Delay(5);
		}
		eeprom_length = eeprom_length - first_write_length;
		eeprom_addr = eeprom_adress + first_write_length;//The new address start from 0
		for(i = 0;i < page_count;i++)
		{
			data_offset = (i << 4) + first_write_length;
			if(eeprom_length > 16)
			{
				HAL_I2C_Mem_Write(&hi2c3, slave_addr, eeprom_addr, I2C_MEMADD_SIZE_8BIT, (data + data_offset) , 16, I2C_TIMEOUT);
				HAL_Delay(5);
				eeprom_length = eeprom_length - 16;
				eeprom_addr +=16;
			}
			else
			{
				HAL_I2C_Mem_Write(&hi2c3, slave_addr, eeprom_addr, I2C_MEMADD_SIZE_8BIT, (data + data_offset) , eeprom_length, I2C_TIMEOUT);
				HAL_Delay(5);
			}
		}
	}
	else
	{
		//If not start from 0 means need to write over page
		if(((eeprom_adress & 0x0F) + byte_length) > 16 )
		{
			first_write_length = 16 - (eeprom_adress & 0x0F);
			HAL_I2C_Mem_Write(&hi2c3, slave_addr, eeprom_adress, I2C_MEMADD_SIZE_8BIT, data , first_write_length, I2C_TIMEOUT);
			HAL_Delay(5);
		}
		eeprom_length = eeprom_length - first_write_length;
		eeprom_addr = eeprom_adress + first_write_length;//The new address start from 0
		data_offset = first_write_length;
		HAL_I2C_Mem_Write(&hi2c3, slave_addr, eeprom_addr, I2C_MEMADD_SIZE_8BIT, (data + data_offset) , eeprom_length, I2C_TIMEOUT);
		HAL_Delay(5);
	}
}


uint8_t EEPROM_READ(uint16_t eeprom_reg, uint8_t*data, uint16_t byte_length)
{
	uint8_t Error = 0;

	uint8_t eeprom_block = (eeprom_reg & 0x0F00)>>7;
	uint8_t eeprom_adress = (eeprom_reg & 0x00FF);
	uint8_t slave_addr = 0xA0 | eeprom_block;
	//uint8_t test_buf[128]={0};
	Error = HAL_I2C_Mem_Read(&hi2c3, slave_addr, eeprom_adress, I2C_MEMADD_SIZE_8BIT, data, byte_length, I2C_TIMEOUT);

	return Error;
}

#endif
