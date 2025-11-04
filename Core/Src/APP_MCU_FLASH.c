/*
 * MCU_FLASH_APP.c
 *
 *  Created on: Mar 13, 2023
 *      Author: Eric_Lu
 */

#include "All_Include.h"




/*******FOR INTERNAL FLASH ONLY******/
uint32_t GetPage(uint32_t FlashAddress)
{
  uint32_t section = FlashAddress & 0x0FF00000;
  uint32_t page = 0xFF;
	if(section == _BANK1_section)
		  page = (FlashAddress - FLASH_BASE)  / FLASH_SECTOR_SIZE;

	else if (section == _BANK2_section)
		  page = (FlashAddress - _BANK2_section)  / FLASH_SECTOR_SIZE;


  return page;
}

uint32_t GetNumberOfPages(uint32_t Length)
{
	uint32_t NumOfPage = Length / FLASH_SECTOR_SIZE;
	uint32_t overflow = Length - (NumOfPage * FLASH_SECTOR_SIZE);
	if (overflow) NumOfPage++;

	return NumOfPage;
}



int8_t internal_flash_erase(uint32_t start_add, uint32_t end_add)
{
	uint32_t section = start_add & 0x0FF00000;
	uint32_t SECTORError = 0;
	HAL_StatusTypeDef status;

	FLASH_EraseInitTypeDef EraseInitStruct;
	uint32_t StartPage = GetPage(start_add);
	uint32_t NumberOfPages = GetNumberOfPages(end_add - start_add);

	EraseInitStruct.TypeErase	= FLASH_TYPEERASE_SECTORS;
	if(section == _BANK1_section)
		EraseInitStruct.Banks		= FLASH_BANK_1;
	else if (section == _BANK2_section)
		EraseInitStruct.Banks		= FLASH_BANK_2;
	EraseInitStruct.Sector        = StartPage;
	EraseInitStruct.NbSectors     = NumberOfPages;
	/* Unlock flash. */
	HAL_FLASH_Unlock();

	status = HAL_FLASHEx_Erase(&EraseInitStruct, &SECTORError);

	/* Lock flash. */
	HAL_FLASH_Lock();

	return status;
}

void mcu_flash_read(uint32_t start_add, uint8_t *data_buf_tmp, uint32_t data_length)
{
	memcpy(data_buf_tmp, (uint8_t*)start_add, data_length);
}


/*********************************************FLASH Write****************************************************/

uint8_t flash_program(const uint32_t dst_addr, const uint8_t *buffer, const uint32_t size)
{
//	uint64_t *ptr_read    = (uint64_t *)buffer;
	uint32_t start_add_tmp = dst_addr;
	uint16_t loops_tmp = (size/sizeof(uint64_t))/2;
	uint8_t remain_data = size % sizeof(uint64_t);
	HAL_StatusTypeDef status = HAL_OK;

	if(remain_data)
		loops_tmp++;

	HAL_FLASH_Unlock();

	for( uint32_t i = 0; i < loops_tmp; i++)
	{
		//FLASH_Write_Word(start_add_tmp, ptr_read);
		status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_QUADWORD, start_add_tmp, (uint32_t)buffer);
		start_add_tmp +=16;
		buffer +=16;
		///* If the program operation is completed, disable the PG Bit */
		//FLASH->CR &= (~FLASH_CR_PG);
		/* If the program operation is completed, disable the PG or FSTPG Bit */
		//CLEAR_BIT(FLASH->CR, FLASH_CR_PG);

		if(status != HAL_OK)
			break;

	}
	HAL_FLASH_Lock();

	return status;
}

void mcu_flash_write(uint32_t start_add, const uint8_t *data_buf_tmp, uint32_t data_length)
{
	uint8_t  buffer_tmp[FLASH_SECTOR_SIZE];
	uint32_t block_start_addr, block_end_addr;
	uint32_t wr_start_addr = start_add;

	do
	{
		block_start_addr = wr_start_addr & ~(FLASH_SECTOR_SIZE - 1);
		block_end_addr = block_start_addr + FLASH_SECTOR_SIZE -1;
		mcu_flash_read(block_start_addr, buffer_tmp, FLASH_SECTOR_SIZE);
		while((wr_start_addr <= block_end_addr) && (data_length > 0))
		{
			buffer_tmp[wr_start_addr - block_start_addr] = *data_buf_tmp;
			wr_start_addr++;
			data_buf_tmp++;
			data_length--;
		}
		// Erase sector
		//FLASH_PageErase(GetPage(block_start_addr), FLASH_BANK_1);
		internal_flash_erase(block_start_addr, block_end_addr);
		//4byte write
		flash_program(block_start_addr, buffer_tmp, (uint32_t)FLASH_SECTOR_SIZE);

		block_start_addr += FLASH_SECTOR_SIZE;
	}while(block_end_addr < (wr_start_addr + data_length - 1));

}

void flash_erase_8K(uint32_t start_add)
{
	start_add = start_add & ~(FLASH_SECTOR_SIZE - 1);
	uint32_t end_add = start_add + (FLASH_SECTOR_SIZE);

	/* Wait flash ready. */
	internal_flash_erase(start_add, end_add);

}

void flash_erase_2K(uint32_t start_add)
{
	uint8_t  buffer_tmp[FLASH_SECTOR_SIZE];
	start_add = start_add & ~(FLASH_SECTOR_SIZE - 1);
	uint32_t end_add = start_add + (FLASH_SECTOR_SIZE);
	mcu_flash_read(start_add + 0x800, buffer_tmp, FLASH_SECTOR_SIZE - 0X800);
	/* Wait flash ready. */
	internal_flash_erase(start_add, end_add);
	flash_write_only_in_page(start_add + 0x800, buffer_tmp, FLASH_SECTOR_SIZE - 0X800);
}

uint8_t flash_write_only_in_page(uint32_t start_add, uint8_t *data_buf_tmp, uint32_t data_length)
{
	uint32_t block_start_addr, block_end_addr;
	uint32_t wr_start_addr = start_add;
	uint32_t write_length;
	uint8_t buffer_tmp;

	HAL_StatusTypeDef status = HAL_OK;

	block_start_addr = wr_start_addr & ~(FLASH_SECTOR_SIZE - 1);
	block_end_addr = block_start_addr + FLASH_SECTOR_SIZE -1;

	if((wr_start_addr + data_length - 1) > block_end_addr)
		write_length = block_end_addr - wr_start_addr + 1;
	else
		write_length = data_length;

	//4byte write
	status = flash_program(wr_start_addr, data_buf_tmp, write_length);
	mcu_flash_read(wr_start_addr, &buffer_tmp, 1);
	if(buffer_tmp != *data_buf_tmp)
		status = HAL_ERROR;

	return status;
}


#ifndef _ExtEEPROM_

/****************************************************************
 *
 ************************************************************* 0x80xx000
 * 															 *
 * 					Memory record data 1 (128 Byte)			 *
 * 															 *
 ************************************************************* 0x80xx080
 *															 *
 *					Memory Map data	1 (128 * N Byte)		 *
 *					N = 1.3.7.15 (2^n - 1)					 *
 ************************************************************* 0x80xx080 + 0x80*N
 * 															 *
 * 					Memory record data 2					 *
 * 															 *
 *************************************************************
 *															 *
 *					Memory Map data	2						 *
 *															 *
 *************************************************************
 *
 */

FLASH_RECORD_TABLE A0A2_RECORD;
FLASH_RECORD_TABLE USER_EEPROM_RECORD;
FLASH_RECORD_TABLE CDB_INFO_RECORD;
FLASH_RECORD_TABLE BOOT_INFO_RECORD;


uint32_t Data_RECORD_SEARCH(uint8_t data_area) //Return the latest location.
{
	FLASH_RECORD_TABLE *record;
	uint16_t data_size = 256;
	uint32_t *record_addr;
	uint32_t latest_record_addr;
	uint32_t history;
	uint16_t latest_history = 0;
	uint16_t offset = 0;

	uint8_t search_fail = 1;

	uint16_t search_range = 0x4000;

	switch(data_area)
	{
		case PAGE00_TO_PAGE02:
			record = &A0A2_RECORD;
			record_addr = (uint32_t *)&_A0A2_section;
			data_size = A0A2_PAGE_SIZE + RECORD_TABLE_SIZE;
			break;

		case PAGE03:
			record = &USER_EEPROM_RECORD;
			record_addr = (uint32_t *)&_USER_section;
			data_size = USER_EEPROM_PAGE_SIZE + RECORD_TABLE_SIZE;
			break;

		case CDB_FLAG_FLASH:
			record = &CDB_INFO_RECORD;
			record_addr = (uint32_t *)&_CDB_INFO_section;
			data_size = CDB_FLAG_SIZE + RECORD_TABLE_SIZE;
			break;

		case BOOT_INFO_FLASH:
			record = &BOOT_INFO_RECORD;
			record_addr = (uint32_t *)_BOOT_INFO_section;
			data_size = BOOT_INFO_SIZE + RECORD_TABLE_SIZE;
			search_range = 4096;
			break;
		default:
			return 0;
	}

	latest_record_addr = (uint32_t)record_addr;

	for(uint16_t i = 0; i < search_range ; i += data_size)
	{
		offset = i >> 2;
		history = *(record_addr + offset + 2);
		if((history != 0xFFFFFFFF) && (history != 0) && (history > latest_history))
		{
			latest_history = history;
			latest_record_addr = (uint32_t)(record_addr + offset);
			search_fail = 0;
		}
	}

	if(search_fail)
	{
		record->Data_Size			= data_size - RECORD_TABLE_SIZE;
		record->Current_Data_addr 	= (uint32_t)record_addr;
		record->Next_Data_addr		= (uint32_t)record_addr;
		record->Previous_Data_addr	= (uint32_t)record_addr;
	}
	else
	{
		memcpy((uint8_t*)record, (uint8_t*)latest_record_addr, 128);
	}


	return	latest_record_addr;
}

uint32_t DATA_RECORD_CHECK(uint8_t data_area)//Return the latest correct location.
{
	FLASH_RECORD_TABLE record;
	uint32_t *latest_record_addr;
	uint32_t data_addr, data_size, checksum;
	uint8_t *memory_temp;
	uint32_t dest_location, pre_location;
	uint16_t search_range = 0x4000;

	if(data_area == BOOT_INFO_FLASH)	search_range = 4096;

	latest_record_addr = (uint32_t*)Data_RECORD_SEARCH(data_area);
	memcpy((uint8_t*)&record, (uint8_t*)latest_record_addr, 128);
	data_addr = record.Current_Data_addr + RECORD_TABLE_SIZE;

	if(record.Current_Data_addr == 0xFFFFFFFF)
	{
		dest_location = (uint32_t)latest_record_addr + RECORD_TABLE_SIZE;
		return dest_location;
	}

	data_size = record.Data_Size;

	memory_temp = (uint8_t*)malloc(data_size);

	for(uint16_t count = 0; count < search_range; count+=data_size)
	{

		memcpy((uint8_t*)memory_temp, (uint8_t*)data_addr, data_size);

		checksum = CheckSumArithmatic_32t(&memory_temp[0], &memory_temp[data_size - 1]);

		if(checksum != record.checksum)
		{
			pre_location = record.Previous_Data_addr;
			data_addr = pre_location + RECORD_TABLE_SIZE;
			memcpy((uint8_t*)&record, (uint8_t*)pre_location, 128);
			memcpy((uint8_t*)memory_temp, (uint8_t*)data_addr, data_size);
		}
		else
		{
			break;
		}
	}

	dest_location = record.Current_Data_addr + RECORD_TABLE_SIZE;
	free(memory_temp);
	return dest_location;

}

//For Memory Map read write
void UpdateFlashWithBackup(uint8_t write_area)
{
	FLASH_RECORD_TABLE *record;
	uint32_t data_length = 0, total_length = 0;
	uint8_t *memory_write;
	const uint8_t *Src;
	uint32_t section;
	uint64_t Type;
	uint32_t history = 0;
	uint32_t next_location;
	uint32_t current_location;

	HAL_StatusTypeDef status = HAL_OK;

	switch(write_area)
	{
		case PAGE00_TO_PAGE02:
			Type = TYPE_A0A2;
			record = &A0A2_RECORD;
			Src = PAGE00_MEMORY;
			data_length = A0A2_PAGE_SIZE;
			section = (uint32_t)&_A0A2_section;
			break;

		case PAGE03:
			Type = TYPE_PAGE03;
			record = &USER_EEPROM_RECORD;
			Src = PAGE03_MEMORY;
			data_length = USER_EEPROM_PAGE_SIZE;
			section = (uint32_t)&_USER_section;
			break;

		default:
			return ;
	}

	total_length = data_length + RECORD_TABLE_SIZE;
	memory_write = (uint8_t *)malloc(total_length);
	history = record->history;
	next_location = record->Next_Data_addr;
	current_location = record->Current_Data_addr;

	record->DATA_Type 			= Type;
	record->Data_Size 			= data_length;
	record->Previous_Data_addr 	= record->Current_Data_addr;
	record->Current_Data_addr	= record->Next_Data_addr;
	record->Next_Data_addr		= record->Next_Data_addr + total_length;
	record->Next_Data_addr		= (record->Next_Data_addr > (section + 2*FLASH_SECTOR_SIZE - 1)) ? section : record->Next_Data_addr;
	record->history				= (history >= MAX_FLASH_HISTORY) ? 1 : history + 1;



	memcpy(&memory_write[128], Src, data_length);

	record->checksum = CheckSumArithmatic_32t(&memory_write[128], &memory_write[total_length - 1]);
	memcpy(&memory_write[0], (uint8_t*)record, 128);

	if((next_location & (FLASH_SECTOR_SIZE - 1)) == 0)
	{
		flash_erase_8K((uint32_t)next_location);
	}

	status = flash_write_only_in_page((uint32_t)next_location, memory_write,  total_length);

	if(status != HAL_OK) //if current flash write fail, write to next sector.
	{
		next_location = (current_location < (section + FLASH_SECTOR_SIZE)) ? (section + FLASH_SECTOR_SIZE) : section;
		record->Current_Data_addr = next_location;
		record->Next_Data_addr	  = next_location + total_length;
		memcpy(&memory_write[0], (uint8_t*)record, 128);

		flash_erase_8K((uint32_t)next_location);
		flash_write_only_in_page((uint32_t)next_location, memory_write,  total_length);
	}

	free(memory_write);
}






/********************************Only for CDB Read/Write Flag Start******************************/
void EEPROM_READ(uint32_t eeprom_reg, uint8_t *data, uint16_t byte_length)
{
	uint32_t location = eeprom_reg & 0x0FFFF000;
	FLASH_RECORD_TABLE *record;
	uint32_t *read_reg;

	if(location == _BOOT_INFO_section)
	{
		record = &BOOT_INFO_RECORD;
	}
	else if(location == (uint32_t)(&_CDB_INFO_section))
	{
		record = &CDB_INFO_RECORD;
	}
	else
		return;


	read_reg = (uint32_t*)(record->Current_Data_addr + RECORD_TABLE_SIZE + (eeprom_reg & 0xFF));

	memcpy((uint8_t *)data, (uint8_t *)read_reg, byte_length);
}

void EEPROM_PAGE_WRITE(uint32_t eeprom_reg, const uint8_t *data, uint16_t byte_length)
{
	uint32_t section = eeprom_reg & 0x0FFFF000;
	FLASH_RECORD_TABLE *record;
	uint32_t current_location;
	uint32_t next_location;
	uint32_t data_length = 0, total_length = 0;
	uint32_t update_reg = eeprom_reg & 0xFF;
	uint8_t Temp[256];
	uint64_t Type;
	uint32_t history;
	HAL_StatusTypeDef status = HAL_OK;

	if(section == _BOOT_INFO_section)
	{
		record = &BOOT_INFO_RECORD;
		Type   = TYPE_BOOT;
		data_length = BOOT_INFO_SIZE;
	}
	else if(section == (uint32_t)(&_CDB_INFO_section))
	{
		record = &CDB_INFO_RECORD;
		Type   = TYPE_CDB;
		data_length = CDB_FLAG_SIZE;
	}
	else
		return;

	current_location = record->Current_Data_addr;
	next_location	 = record->Next_Data_addr;
	history			 = record->history;

	total_length = data_length + RECORD_TABLE_SIZE;

	//Update record table
	record->DATA_Type 			= Type;
	record->Data_Size 			= data_length;
	record->Previous_Data_addr 	= record->Current_Data_addr;
	record->Current_Data_addr	= record->Next_Data_addr;
	record->Next_Data_addr		= record->Next_Data_addr + total_length;
	record->Next_Data_addr		= (record->Next_Data_addr > (section + 2*FLASH_SECTOR_SIZE - 1)) ? section : record->Next_Data_addr;
	record->history				= (history >= MAX_FLASH_HISTORY) ? 1 : history + 1;


	memcpy((uint8_t *)&Temp[128], (uint8_t *)(current_location + RECORD_TABLE_SIZE), 128);
	memcpy((uint8_t *)&Temp[128+update_reg], (uint8_t *)data, byte_length);

	record->checksum = CheckSumArithmatic_32t(&Temp[128], &Temp[255]);
	memcpy((uint8_t *)&Temp[0], (uint8_t *)record, 128);

	if(((next_location) & (FLASH_SECTOR_SIZE - 1)) == 0)
	{
		flash_erase_8K(next_location);
	}

	status = flash_write_only_in_page(next_location, Temp, total_length);

	if(status != HAL_OK) //if current flash write fail, write to next sector.
	{
		next_location = (current_location < (section + 0x800)) ? (section + 0x800) : section;
		record->Current_Data_addr = next_location;
		record->Next_Data_addr	  = next_location + total_length;
		memcpy(&Temp[0], (uint8_t*)record, 128);

		flash_erase_8K(next_location);
		flash_write_only_in_page(next_location, Temp,  total_length);
	}

}
/********************************Only for CDB Read/Write Flag End******************************/

const uint32_t A0A2_RECORD_DEFAULT[32] __attribute__((section(".A0A2_RECORD"))) =
{
	0x32413041,
	0x00000000, //uint64_t DATA_Type

	0x00000001,	//uint32_t history
	0x00000180, //uint32_t Data_Size
	0x081EE000,	//uint32_t Previous_Data_addr
	0x081EE000,	//uint32_t Current_Data_addr
	0x081EE200,	//uint32_t Next_Data_addr

	[0x07 ... 0x1B] = 0x00000000,

	0x000021B7	//uint32_t checksum
};

const uint32_t USER_EEPROM_RECORD_DEFAULT[32] __attribute__((section(".USER_EEPROM_RECORD"))) =
{
	0x52455355,
	0x45474150, //uint64_t DATA_Type

	0x00000001,	//uint32_t history
	0x00000080,	//uint32_t Data_Size
	0x081F2000,	//uint32_t Previous_Data_addr
	0x081F2000,	//uint32_t Current_Data_addr
	0x081F2100,	//uint32_t Next_Data_addr

	[0x07 ... 0x1B] = 0x00000000,

	0x00000000	//uint32_t checksum
};

const uint32_t CDB_INFO_RECORD_DEFAULT[128] __attribute__((section(".CDB_INFO_RECORD"))) =
{
	0x5F424443,
	0x47414C46, //uint64_t DATA_Type

	0x00000001,	//uint32_t history
	0x00000080,	//uint32_t Data_Size
	0x081FA000,	//uint32_t Previous_Data_addr
	0x081FA000,	//uint32_t Current_Data_addr
	0x081FA100,	//uint32_t Next_Data_addr

	[0x07 ... 0x1B] = 0x00,

	0x00000000	//uint32_t checksum
};

int8_t MCU_Flash_Check_ECCR_and_Erase(void)
{
	uint8_t erase_i=0;
	uint32_t invalidity_addr=0;
	HAL_StatusTypeDef Flash_status;
	uint32_t erase_addr=0, end_addr = 0;
	uint32_t wait_time=0;
	uint8_t *memory_backup;

	memory_backup = (uint8_t *)malloc(FLASH_SECTOR_SIZE);
	memset(memory_backup, 0x00, FLASH_SECTOR_SIZE);

	if(__HAL_FLASH_GET_FLAG(FLASH_FLAG_ECCR_ERRORS) != 0U)
	{
		invalidity_addr = (FLASH->ECCCORR & 0x7ffff) + FLASH_BASE;
		erase_addr = invalidity_addr & (uint32_t)(~(FLASH_SECTOR_SIZE - 1));
		end_addr = erase_addr + (FLASH_SECTOR_SIZE - 1);

		memcpy(memory_backup, (uint8_t *)erase_addr, invalidity_addr - erase_addr);
		// Erase sector
		for(erase_i=0;erase_i<5;erase_i++)
		{
			Flash_status = internal_flash_erase(erase_addr,end_addr);
			if(Flash_status == 0x00)
			{
				__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_ALL_ERRORS);
				wait_time=2000;
				while(wait_time--);
				//Recover Data as much as possible.
				Flash_status = flash_write_only_in_page(erase_addr, memory_backup, invalidity_addr - erase_addr);

				if(Flash_status == HAL_OK)
					break;
			}
		}
	}
	else
	{
		Flash_status = HAL_OK;
	}

	if(erase_i>=5)
	{
		Flash_status = HAL_ERROR;
	}

	free(memory_backup);

	return Flash_status;
}






#endif
