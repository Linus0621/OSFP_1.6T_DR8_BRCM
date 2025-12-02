#ifndef _APP_TIA_CONTROL_H_
#define _APP_TIA_CONTROL_H_

#include "All_Include.h"

#define TIA1_Slave 0x14
#define TIA2_Slave 0x16

#define TIA_40764_ID	0x6C

/******************************Register address Start******************************/
//page 0x00
#define TIA_PAGE_00				0x00

#define TIA_CHIPID	 			0x00
#define TIA_REVID				0x01
#define TIA_RESET				0x02
#define TIA_PIN_MODE			0x03
#define TIA_SOFT_PIN			0x04
#define	TIA_DEVICE_ID_CODE		0x50
#define	TIA_DEVICE_ID_MODE		0x51
#define	TIA_DEVICE_ID_VALUE		0x52
#define TIA_PAGE_SEL			0xFF
//----------------------------------------------------------------------------------
//page 0x01
#define TIA_PAGE_01				0x01

#define TIA_OTP2	 			0x02
#define TIA_OTP3	 			0x03
#define TIA_OTP4	 			0x04
#define TIA_OTP5	 			0x05
#define TIA_OTP6	 			0x06
//----------------------------------------------------------------------------------
//page 0x11
#define TIA_PAGE_11				0x11

#define TIA_DDMI10	 			0x1A
#define TIA_TEMP_SENS			0x23
#define TIA_DDMI_OUT_0H	 		0x40
#define TIA_DDMI_OUT_1H	 		0x41

#define TIA_DDMI_OUT_8H 		0x48
#define TIA_DDMI_OUT_9H	 		0x49

#define TIA_DDMI_OUT_10H 		0x60
#define TIA_DDMI_OUT_11H	 	0x61
#define TIA_DDMI_OUT_12H 		0x62
#define TIA_DDMI_OUT_13H	 	0x63
#define TIA_DDMI_OUT_14H 		0x64
#define TIA_DDMI_OUT_15H	 	0x65
#define TIA_DDMI_OUT_16H 		0x66
#define TIA_DDMI_OUT_17H	 	0x67
#define TIA_DDMI_OUT_18H 		0x68
#define TIA_DDMI_OUT_19H	 	0x69
//----------------------------------------------------------------------------------
//page 0x1F, 0x20 - 0x23
#define TIA_PAGE_ALL_1F				0x1F
#define TIA_PAGE_20					0x20
#define TIA_PAGE_21					0x21
#define TIA_PAGE_22					0x22
#define TIA_PAGE_23					0x23

#define	TIA_OUTPUT_EQUALIZER		0x00
#define	TIA_REFERENCE_SWING			0x02
#define	TIA_HIGH_FREQ_EQ			0x05
#define	TIA_TUNE_REF_SEL_REF_LOW	0x0A
#define	TIA_LOS_THRESH_HYST			0x19
#define	TIA_LOS_THRESH				0x1A

#define	TIA_AGC_VALUE_LOWER_BYTE	0x90
#define	TIA_AGC_VALUE_UPPER_BYTE	0x91
#define	TIA_AGC_FILTER_0			0x92
#define	TIA_AGC_AVERAGED_UP_DN		0xA6

#define	TIA_DCD_VALUE_LOWER_BYTE	0xB0
#define	TIA_DCD_VALUE_UPPER_BYTE 	0xB1
#define	TIA_DCD_FILTER_0			0xB2
#define	TIA_DCD_AVERAGED_UP_DN		0xC6

#define	TIA_BIAS_VALUE_LOWER_BYTE	0xD0
#define	TIA_BIAS_VALUE_UPPER_BYTE 	0xD1
#define	TIA_BIAS_FILTER_0			0xD2
#define	TIA_BIAS_AVERAGED_UP_DN		0xE6

#define	TIA_FILTER_LOCK_FREEZE		0xF8


extern uint8_t TIA_CH_MAP[8];

typedef enum
{
	success 		= 0,
	page_err 		= 1,
	read_fail		= 2,
}READ_STATUS;

void TIA_INIT(void);
void TIA_RSSI_switch_channel(uint8_t die, uint8_t ADC_CH_switch);

void TIA_read_All(uint8_t die);
void TIA_Read_Data(void);
extern void TIA_AGC_UPDATE(uint8_t channel);
extern void TIA_DCD_UPDATE(uint8_t channel);
extern void TIA_BIAS_UPDATE(uint8_t channel);
extern void TIA_LUT_Update(void);
extern void TIA_AGC_Calculate(void);

#endif /* _APP_TIA_CONTROL_H_ */


