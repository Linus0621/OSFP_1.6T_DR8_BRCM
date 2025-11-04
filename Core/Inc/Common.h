/*
 * common.h
 *
 * Created: 2018/10/9 上午 11:46:27
 *  Author: Clive_Ni
 */ 


#ifndef COMMON_H_
#define COMMON_H_

#include "main.h"

#define MIN(a, b) (a < b)? a : b
#define MAX(a, b) (a > b)? a : b


#define _4bit_swap(value)  (((value << 3) & 0x08) |  \
						    ((value << 1) & 0x04) |  \
						    ((value >> 1) & 0x02) |  \
						    ((value >> 3) & 0x01)) & 0x0F

#define _16bit_swap(value) ((uint16_t) ( \
							((uint16_t) (value) << 8) | \
							((uint16_t) (value) >> 8)))

#define _32bit_swap(value) ((uint32_t) ( \
							((uint32_t) (value)                          << 24) | \
							(((uint32_t) (value) & (uint32_t) 0x0000FF00) << 8) | \
							(((uint32_t) (value) & (uint32_t) 0x00FF0000) >> 8) | \
							((uint32_t) (value)                          >> 24)))

#define _64bit_swap(value) ((uint64_t) ( \
							((uint64_t) (value)                                  << 56)  | \
							(((uint64_t) (value) & (uint64_t) 0x000000000000FF00) << 40) | \
							(((uint64_t) (value) & (uint64_t) 0x0000000000FF0000) << 24) | \
							(((uint64_t) (value) & (uint64_t) 0x00000000FF000000) <<  8) | \
							(((uint64_t) (value) & (uint64_t) 0x000000FF00000000) >>  8) | \
							(((uint64_t) (value) & (uint64_t) 0x0000FF0000000000) >> 24) | \
							(((uint64_t) (value) & (uint64_t) 0x00FF000000000000) >> 40) | \
							((uint64_t) (value)                                  >> 56)))


#define BIT0 0x01
#define BIT1 0x02
#define BIT2 0x04
#define BIT3 0x08
#define BIT4 0x10
#define BIT5 0x20
#define BIT6 0x40
#define BIT7 0x80

#define BIT8  0x0100
#define BIT9  0x0200
#define BIT10 0x0400
#define BIT11 0x0800
#define BIT12 0x1000
#define BIT13 0x2000
#define BIT14 0x4000
#define BIT15 0x8000

#define INV_BIT0 0xFE //~0x01
#define INV_BIT1 0xFD //~0x02
#define INV_BIT2 0xFB //~0x04
#define INV_BIT3 0xF7 //~0x08
#define INV_BIT4 0xEF //~0x10
#define INV_BIT5 0xDF //~0x20
#define INV_BIT6 0xBF //~0x40
#define INV_BIT7 0x7F //~0x80


#define  MSB(u16)       (((U8  *)&(u16))[1]) //!< Most significant byte of \a u16.
#define  LSB(u16)       (((U8  *)&(u16))[0]) //!< Least significant byte of \a u16.

#define  MSH(u32)       (((U16 *)&(u32))[1]) //!< Most significant half-word of \a u32.
#define  LSH(u32)       (((U16 *)&(u32))[0]) //!< Least significant half-word of \a u32.
#define  MSB0W(u32)     (((U8  *)&(u32))[3]) //!< Most significant byte of 1st rank of \a u32.
#define  MSB1W(u32)     (((U8  *)&(u32))[2]) //!< Most significant byte of 2nd rank of \a u32.
#define  MSB2W(u32)     (((U8  *)&(u32))[1]) //!< Most significant byte of 3rd rank of \a u32.
#define  MSB3W(u32)     (((U8  *)&(u32))[0]) //!< Most significant byte of 4th rank of \a u32.
#define  LSB3W(u32)     MSB0W(u32)           //!< Least significant byte of 4th rank of \a u32.
#define  LSB2W(u32)     MSB1W(u32)           //!< Least significant byte of 3rd rank of \a u32.
#define  LSB1W(u32)     MSB2W(u32)           //!< Least significant byte of 2nd rank of \a u32.
#define  LSB0W(u32)     MSB3W(u32)           //!< Least significant byte of 1st rank of \a u32.

bool _CDB_Live_update_check(void);

void _Global_TCC_1s_init(void);
void _Global_TCC_1s_Polling(void);
void CDB_Live_Update_Function(void);
void _reset_mcu_keep_io_state(void);
void Debug_message_IntL(uint16_t _time);
void _reset_mcu(void);
uint16_t float_2_cmis_f16(double val);

enum reset_reason {
	RESET_REASON_UNKNOWN 	 	 = 0,
	RESET_REASON_BOR   	 	  	 = 1,
	RESET_REASON_PIN   	 		 = 2,
	RESET_REASON_POR 	 		 = 3,
	RESET_REASON_SFT    		 = 4,
	RESET_REASON_IWDG   		 = 5,
	RESET_REASON_WWDG   		 = 6,
	RESET_REASON_LPWR   		 = 7,
	RESET_REASON_CDB_LIVE_UPDATE = 8, //For CDB　live update reset
};
enum reset_reason _get_reset_reason(void);

#endif /* COMMON_H_ */
