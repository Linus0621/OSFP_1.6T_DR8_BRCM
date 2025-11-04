/*
 * APP_EEPROM.h
 *
 *  Created on: Mar 20, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_APP_EEPROM_H_
#define INC_APP_EEPROM_H_

//#define _ExtEEPROM_ 1

#define Bootloader_Chk_EEPROM 0x3F0 //"AOIC"

#ifdef _ExtEEPROM_

	extern const char *EEPROM_Chk_key;


	void EEPROM_PAGE_WRITE(uint16_t eeprom_reg, uint8_t*data, uint16_t byte_length);
	uint8_t EEPROM_READ(uint16_t eeprom_reg, uint8_t*data, uint16_t byte_length);
#endif

#endif /* INC_APP_EEPROM_H_ */
