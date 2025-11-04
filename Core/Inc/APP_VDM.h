#ifndef VDM_H_
#define VDM_H_


#include <stdbool.h>
#include "MAP_MSA.h"

#define LATCH_REQ 0x80
extern const unsigned char group_1_defalut_value[128];
extern _VDM_CONFIG 		Page20_23h_And_bank[4];
extern _VDM_REAL_TIME 	Page24h_And_bank0;
extern _VDM_THRESHOLD 	Page28h_And_bank0;
extern _VDM_THRESHOLD 	Page29h_And_bank0;
extern _VDM_THRESHOLD 	Page2Ah_And_bank0;
extern _VDM_THRESHOLD 	Page2Bh_And_bank0;
extern _VDM_AW 			Page2Ch_And_bank0;
extern _VDM_MASK 		Page2Dh_And_bank0;

extern _VDM_CONTROL 	Page2Fh_And_bank0;



typedef enum
{
	PARAMETER_NOT_SUPPORTED = 0,
	LASER_AGE,		//1
	TEC_CURRENT,	//2
	LASER_FRE_ERR,	//3
	LASER_TEMP,		//4
	MEDIA_SNR,		//5
	HOST_SNR,		//6
	MEDIA_LTP,		//7
	HOST_LTP,		//8
	MEDIA_MIN_BER,	//9
	HOST_MIN_BER,	//10
	MEDIA_MAX_BER,	//11
	HOST_MAX_BER,	//12
	MEDIA_AVE_BER,	//13
	HOST_AVE_BER,	//14
	MEDIA_CUR_BER,	//15
	HOST_CUR_BER,	//16
	MEDIA_MIN_ERR_FRAMES,	//17
	HOST_MIN_ERR_FRAMES,	//18
	MEDIA_MAX_ERR_FRAMES,	//19
	HOST_MAX_ERR_FRAMES,	//20
	MEDIA_AVE_ERR_FRAMES,	//21
	HOST_AVE_ERR_FRAMES,	//22
	MEDIA_CUR_ERR_FRAMES,	//23
	HOST_CUR_ERR_FRAMES,	//24
	//RESERVED 25-99
	//CUSTOM PARAMETER 100-127
	//RESERVED FOR COHERENT 128-255
}parameters_type_coding;

typedef enum
{
// 	THRESHOLD_ID_LASER_AGE = 0,
// 	THRESHOLD_ID_TEC_CURRENT,
// 	THRESHOLD_ID_LASER_TEMP,
// 	THRESHOLD_ID_MEDIA_SNR,
// 	THRESHOLD_ID_MEDIA_BER,
// 	THRESHOLD_ID_HOST_BER
	THRESHOLD_ID_MEDIA_SNR = 1, //2020.01.06 , v11.26 revise from 0 -> 1
	THRESHOLD_ID_HOST_SNR,
	THRESHOLD_ID_MEDIA_LTP,
	THRESHOLD_ID_HOST_LTP,
	THRESHOLD_ID_MEDIA_FEC_BER,
	THRESHOLD_ID_HOST_FEC_BER,
	THRESHOLD_ID_MEDIA_FERC,
	THRESHOLD_ID_HOST_FERC,	
}thershold_id;

// struct _vdm_value
// {
// 	double media_cur_ber[4];
// 	double host_cur_ber[8];
// };

typedef enum
{
	MIN = 0,
	MAX = 1,
}compare_type;

struct _vdm_signal
{
	bool start_flag;
	bool latch_flag;
};

typedef struct
{
	uint16_t Min;
	uint16_t Avg;
	uint16_t Max;
	uint16_t Cur;
}_VDM_FEC_Struct;


typedef struct
{
	_VDM_FEC_Struct Line_FEC[8];
	_VDM_FEC_Struct Host_FEC[8];
	_VDM_FEC_Struct Line_FERC[8];
	_VDM_FEC_Struct Host_FERC[8];
}_VDM_FEC_Buffer;

extern _VDM_FEC_Buffer VDM_FEC_Buffer;


#if CMIS5_0
	#define VDM_Mask_default 0xFF
#else
	#define VDM_Mask_default 0x00
#endif



void VDM_AW(uint8_t update_count);
void VDM_FEC_AW(void);
void VDM_FERC_AW(void);
void VDM_Update(uint8_t update_count);
//void versatile_diagnostic_monitoring_ber(void);
void VDM_init(void);
void Check_VDM_Mask(uint8_t LatchValue, uint16_t setBit, uint8_t maskValue);
void VDM_FLAG_CLEAN(void);

#endif /* VDM_H_ */
