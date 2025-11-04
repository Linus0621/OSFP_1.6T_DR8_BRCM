/*
 * App_checkSum.h
 *
 * Created: 2018/10/31
 * Author: Clive_Ni
 */ 

#ifndef APP_CHECKSUM_H_
#define APP_CHECKSUM_H_


#define PAGE00_CHECKSUM_ERROR		BIT0	//0x01
#define PAGE01_CHECKSUM_ERROR		BIT1	//0x02
#define PAGE02_CHECKSUM_ERROR		BIT2	//0x04
#define CODE_CHECKSUM_ERROR			BIT3	//0x08

#define PAGE00_FLASH_IMCOMPLETE		BIT4	//0x10
#define PAGE00_BACKUP_IMCOMPLETE	BIT5	//0x20
#define PAGE02_FLASH_IMCOMPLETE		BIT6	//0x40
#define PAGE02_BACKUP_IMCOMPLETE	BIT7	//0x80


uint8_t CheckSumArithmatic_8t(uint8_t *startAddr, uint8_t *endAddr);
uint32_t CheckSumArithmatic_32t (uint8_t *startAddr, uint8_t *endAddr);
void crc_sync_crc32(CRC_HandleTypeDef *hcrc, uint32_t pBuffer[], uint32_t BufferLength , uint32_t *pcrc);


#endif /* APP_CHECKSUM_H_ */
