/*
 * MCU_FLASH_APP.h
 *
 *  Created on: Mar 13, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_APP_MCU_FLASH_H_
#define INC_APP_MCU_FLASH_H_

#include "main.h"

typedef struct
{
	uint64_t DATA_Type;				//Data restore type in current flash
	uint32_t history;				//times of writing, add 1 every time. limit 10M times.
	uint32_t Data_Size;				//Data total size(up to 2K) in this sector.
	uint32_t Previous_Data_addr;	//Previous Data location.
	uint32_t Current_Data_addr;		//Current Data location.
	uint32_t Next_Data_addr;		//Next Data location.

	uint8_t	 RSVD[96];
	uint32_t checksum;				//Checksum for this section.

}FLASH_RECORD_TABLE;

int8_t internal_flash_erase(uint32_t flash_start_add, uint32_t flash_end_add);
uint8_t flash_write_only_in_page(uint32_t start_add, uint8_t *data_buf_tmp, uint32_t data_length);
void flash_erase_8K(uint32_t start_add);
void mcu_flash_read(uint32_t start_add, uint8_t *data_buf_tmp, uint32_t data_length);
uint8_t flash_program(const uint32_t dst_addr, const uint8_t *buffer, const uint32_t size);
void mcu_flash_write(uint32_t start_add, const uint8_t *data_buf_tmp, uint32_t data_length);


uint32_t Data_RECORD_SEARCH(uint8_t data_area);
uint32_t DATA_RECORD_CHECK(uint8_t data_area);
void UpdateFlashWithBackup(uint8_t write_area);


extern uint32_t _A0A2_section;
extern uint32_t _USER_section;
extern uint32_t _CUSTOMIZE_section;
extern uint32_t _CDB_INFO_section;
#define _BOOT_INFO_section 0x800B000
#define _BANK1_section 0x8000000
#define _BANK2_section 0x8100000

//DATA_Type define
#define TYPE_A0A2	0x0000000032413041 //A0A2
#define TYPE_PAGE03 0x4547415052455355 //USERPAGE
#define TYPE_CUSTOM 0x00004D4F54535543 //CUSTOM
#define TYPE_CDB	0x47414C465F424443 //CDB_FLAG
#define TYPE_BOOT	0x4F464E49544F4F42 //BOOTINFO

#define	RECORD_TABLE_SIZE		128
#define	A0A2_PAGE_SIZE			128*3
#define USER_EEPROM_PAGE_SIZE 	128
#define CDB_FLAG_SIZE			128
#define BOOT_INFO_SIZE			128


#define MAX_FLASH_HISTORY		10000000

#ifndef _ExtEEPROM_
	extern FLASH_RECORD_TABLE A0A2_RECORD;
	extern FLASH_RECORD_TABLE USER_EEPROM_RECORD;
	extern FLASH_RECORD_TABLE CDB_INFO_RECORD;


	void EEPROM_READ(uint32_t eeprom_reg, uint8_t *data, uint16_t byte_length);
	void EEPROM_PAGE_WRITE(uint32_t eeprom_reg, const uint8_t *data, uint16_t byte_length);
#endif
#endif /* INC_APP_MCU_FLASH_H_ */
