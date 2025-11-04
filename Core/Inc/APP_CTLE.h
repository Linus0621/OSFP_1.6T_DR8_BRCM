
#ifndef _CTLE_H_
#define _CTLE_H_


#define EQUALIZATION_SET 0x01
#define AMPLITUDE_SET    0x02
#define EMPHASIS_SET     0x04
#define CTLE_SET         0x07


void CTLE_Index(uint8_t cmd);

uint8_t TX_EQU_Compare(uint16_t Level);
uint8_t TX_EQU_Index(uint16_t *Address);

uint8_t RX_PRE_Compare(int16_t Level);
uint8_t RX_PRE_Index(int16_t *Address);

uint8_t RX_POST_Compare(int16_t Level);
uint8_t RX_POST_Index(int16_t *Address);

uint8_t RX_AMP_Compare(int16_t Level);
uint8_t RX_AMP_Index(int16_t *Address);


void setToActiveCTLE(uint8_t acceptCh);
void setActiveCTLE(uint8_t acceptCh);


#endif 


