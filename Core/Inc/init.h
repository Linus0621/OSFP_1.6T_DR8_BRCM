/**
 * init.h
 * This file is intended to contain definitions and configuration details for
 * features and devices that are available on the board, e.g., frequency and
 * startup time for an external crystal, external memory devices, LED and USART pins.
 * 
 * Created: 2018/9/4 
 * Author: Wayne_Lin
 */

#ifndef INIT_H
#define INIT_H



#ifdef __cplusplus
extern "C" {
#endif


extern const uint8_t DspLTxChannelMap[8];
extern const uint8_t DspHRxChannelMap[8];
extern const uint8_t DspHTxChannelMap[8];
extern const uint8_t DspLRxChannelMap[8];
extern const uint8_t LDDTxChannelMap[8];


void configure_memory_map(void);
void configure_memory_map_cdb(void);
void configure_memory_map_from_eeprom(void);
uint8_t eeprom_enable_check(void);
uint8_t eeprom_Recheck(void);

void DSP_init_cfg(void);
extern volatile uint8_t DSP_working;

void Init_Drivers(void);

void App_function_ini_and_config(void);

void Init_Drivers_for_CDB_RUN(void);




static const uint8_t version_Lut[64];		//feature use
//2020.10.06 note, this time, FW Version will save in Flash 0x8264

uint16_t __swap_bytes_uint16(uint16_t X);
int16_t __swap_bytes_int16 (int16_t X);
uint32_t EndianConv_int(uint32_t a);

#ifdef __cplusplus
}
#endif

#endif // INIT_H
