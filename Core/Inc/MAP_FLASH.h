/*
 * MAP_FLASH.h
 *
 *  Created on: Mar 21, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_MAP_FLASH_H_
#define INC_MAP_FLASH_H_

#define PROGRAM_MEM_START	0x800C000
#define PROGRAM_MEM_END		0x807FFFF

extern uint32_t _memory_map_start; 	//define in .ld file
extern uint32_t _memory_map_end;	//define in .ld file

extern const uint8_t BIAS[8][128];
extern const uint8_t MOD[8][128];
extern const uint8_t CALIBRATIN_GLOBAL_DEFAULTS[128];
extern const uint8_t CALIBRATIN_CHANNEL_DEFAULTS[128];
extern const uint8_t CALIBRATIN_TXP_DEFAULTS[128];
extern const uint8_t SRAM_PAGE_DEFAULTS[128];
extern const uint8_t IDENTIFY_DEFAULTS[128];
extern const int16_t RX_PRE_DEFAULTS[8][8];
extern const int16_t RX_AMP_DEFAULTS[8][8];
extern const int16_t RX_POST_DEFAULTS[8][8];
extern const uint8_t TX_EQ_DEFAULTS[8][8];
//extern const uint8_t CUSTOMIZABLE_PAGE[4][128];
extern const uint8_t FLASH_INNER_INFO_DEFAULT[128];	//v00.13 add

extern const uint8_t PASSWORD_PAGE_FACTORY_SETTING[128];

extern const uint8_t LDD_DEFAULT[2][128];
extern const uint8_t TIA_DEFAULT[2][128];
extern const uint8_t TXEQ_LUT_DEFAULT[8][128];

//#if NEW_GAIN_LUT
	extern const uint8_t VGA1_LUT_DEFAULT[8][128];
	extern const uint8_t VGA2_LUT_DEFAULT[8][128];
//#else
	extern const uint8_t VGA_LUT_DEFAULT[2][128];
//#endif

#if NEW_TIA_AGC_LUT
	extern const uint8_t TIA_AGC_LUT_DEFAULT[8][128];
	extern const uint8_t TIA_DCD_LUT_DEFAULT[8][128];
	extern const uint8_t TIA_BIAS_LUT_DEFAULT[8][128];
#endif

	extern const uint8_t DSP_LTX_MAIN_LUT_DEFAULTS[8][128];
	extern const int8_t DSP_LTX_PRE_LUT_DEFAULTS[8][128];
	extern const int8_t DSP_LTX_POST_LUT_DEFAULTS[8][128];

	extern const uint8_t TEMP_DEFAULT[128];

#endif /* INC_MAP_FLASH_H_ */
