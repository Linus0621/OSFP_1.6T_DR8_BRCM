/*
 * App_checkSum.c
 *
 * Created: 2018/10/31
 * Author: Clive_Ni
 */ 

#include "All_Include.h"uint8_t CheckSumArithmatic_8t(uint8_t *startAddr, uint8_t *endAddr)
{
	uint8_t arithCheckSum = 0, temp;
	
	for(; startAddr <= endAddr; startAddr++){
		memcpy(&temp , startAddr, 1);
		arithCheckSum += temp;
	}
	
	return arithCheckSum;
}
uint32_t CheckSumArithmatic_32t(uint8_t *startAddr, uint8_t *endAddr)
{
	uint32_t arithCheckSum = 0;
	uint8_t temp;

	for(;startAddr <= endAddr; startAddr++){
		memcpy(&temp , startAddr, 1);
		arithCheckSum += temp;
	}

	return arithCheckSum;
}


void crc_sync_crc32(CRC_HandleTypeDef *hcrc, uint32_t pBuffer[], uint32_t BufferLength , uint32_t *pcrc)
{
	/*
	 * Param(CRC_Handle, Data[], Length, ResetHALCrcDR?)
	 */
  uint32_t index;      /* CRC input data buffer index */
  uint32_t temp = 0U;  /* CRC output (read from hcrc->Instance->DR register) */

  /* Change CRC peripheral state */
  hcrc->State = HAL_CRC_STATE_BUSY;

//  if (RstCrcDR)
  {
	  /* Reset CRC Calculation Unit (hcrc->Instance->INIT is
	   * written in hcrc->Instance->DR) */
	  __HAL_CRC_DR_RESET(hcrc);
  }

  /* Enter 32-bit input data to the CRC calculator */
  for (index = 0U; index < BufferLength; index++)
  {
    hcrc->Instance->DR = _32bit_swap(pBuffer[index]);
  }
  temp = hcrc->Instance->DR;

  /* Change CRC peripheral state */
  hcrc->State = HAL_CRC_STATE_READY;

  /* Return the CRC computed value */
  *pcrc = temp;
}

void CRC_DR_Rst(CRC_HandleTypeDef *hcrc)
{
	/* Change CRC peripheral state */
	hcrc->State = HAL_CRC_STATE_BUSY;

	/* Reset CRC Calculation Unit (hcrc->Instance->INIT is
	* written in hcrc->Instance->DR) */
	__HAL_CRC_DR_RESET(hcrc);

	/* Change CRC peripheral state */
	hcrc->State = HAL_CRC_STATE_READY;
}

