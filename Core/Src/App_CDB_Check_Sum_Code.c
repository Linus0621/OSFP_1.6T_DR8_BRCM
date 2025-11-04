/*
 * Check_Sum_Code.c
 *
 * Created: 2019/5/23 16:46:11
 *  Author: ZhiWei_Yin
 *  Revise: 2019/07/17
 *  Author: Rick_Chen
 */ 



#include "All_Include.h"

#if CDB_Function
static uint32_t crc32table[256];

struct _check_sum_code check_sum;
int8_t cdb_check_code(struct _check_sum_code * check_sum_code_tmp)
{
	unsigned char *address_add_tmp;
	unsigned char check_sum_value = 0;
	//The start address greater than the end address
	if (check_sum_code_tmp->start_address > check_sum_code_tmp->end_address)
	{
		//error
		return -1;
	}
	switch(check_sum_code_tmp->type_code)
	{
		case Normal_Mode:
			//calculate checksum that all of value
			for (address_add_tmp = check_sum_code_tmp->start_address;
				 address_add_tmp < check_sum_code_tmp->end_address; 
				 address_add_tmp++)
			{
				check_sum_value += *address_add_tmp;
			}
			//return checksum
			check_sum_code_tmp->value = 0xFF - check_sum_value;
			break;
		case Cdb_check_code_mode:
			//calculate checksum that all of value
			for (address_add_tmp = check_sum_code_tmp->start_address;\
				 address_add_tmp < check_sum_code_tmp->end_address; 
				 address_add_tmp++)
			{
				//CdbChkCode the Bytes 133 134 135 equal to 0
				if (address_add_tmp-check_sum_code_tmp->start_address != 5 && \
					address_add_tmp-check_sum_code_tmp->start_address != 6 && \
					address_add_tmp-check_sum_code_tmp->start_address != 7)
				{
					check_sum_value += *address_add_tmp;
				}
			}
			//return checksum
			check_sum_code_tmp->value = 0xFF - check_sum_value;
		break;
	}
	//no error
	return 0;
}


// Application of crc32 function, Initial data 0xffff / Final XOR 0x0000 are not included
void crc32_compute( const unsigned char* addr, const uint32_t nBytes, uint32_t *pcrc32) //(data address, data length, crc result address)
{
	
	uint32_t offset;
	uint8_t byte;
	/* Divide the message by the polynomial, a byte at a time. */
	for( offset = 0; offset < nBytes; offset++)
	{
		// 	   byte = ( *pcrc32 >> 24) ^ addr[offset]; // for big endian
		// 	   *pcrc32 = crc32table[byte] ^ ( *pcrc32 << 8);

		byte = ( (*pcrc32  ^ addr[offset]) & 0xff);    //for little endian ;
		*pcrc32 = crc32table[byte] ^ ( *pcrc32 >> 8);  //save the crc32 result in a address

	}
}


void Init_Crc32Table(void)
{
	uint16_t bit;
	uint32_t dividend,crc;

	/* Perform binary long division, a bit at a time. */
	for (dividend = 0; dividend < 256; dividend++)
	{
		/* Initialize the remainder.  */
		//crc = dividend << 24; //big endian
		crc = dividend ; //little endian
		/* Shift and XOR with the polynomial.   */
		for (bit = 0; bit < 8; bit++)
		{
			/* Try to divide the current data bit.  */
			//crc = crc & 0x80000000 ? (crc << 1) ^ 0xEDB88320 : (crc << 1); //if topbit == 1 shift and xor;else shift ; big endian
			crc = (crc & 0x01) ? ((crc >> 1) ^ 0xEDB88320) : (crc >> 1);   //little endian

		}
		crc32table[dividend] = crc ;
	}

}

#pragma GCC optimize ("O0")	//do not optimize this function
void clean_Crc32Table(void)
{
	memset(&crc32table[0],0x00,256);
}


#endif //#if CDB_Function
