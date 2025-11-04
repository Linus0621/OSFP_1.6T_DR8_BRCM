/*
 * App_Tool.c
 *
 * Created: 2021/10/1 下午 02:04:31
 *  Author: Andy_Wu
 */ 

#include "All_Include.h"

uint8_t BIT_REMIX(uint8_t data, uint8_t start_bit, uint8_t bit_length, uint8_t change_data)
{
	uint8_t shift_data;
	uint8_t recoverd_data = 0;
	uint8_t i;
	if((start_bit + bit_length) <= 8)
	{
		shift_data = data >> (start_bit + bit_length);
		shift_data = shift_data << bit_length;
		shift_data |= change_data;
		shift_data = shift_data << start_bit;
		for(i=0;i<start_bit;i++)
		{
			recoverd_data |= (1 << i);
		}
		recoverd_data &= data;
		return (shift_data | recoverd_data);
	}
	else
	return data;
}

uint8_t BIT_RSVD(uint8_t new_data, uint8_t start_bit, uint8_t bit_length, uint8_t original_data)
{
	uint8_t reserved_data;
	uint8_t recoverd_data = 0;
	uint8_t i;
	if((start_bit + bit_length) <= 8)
	{
		for(i=0;i<(start_bit+bit_length);i++)
		{
			if(i<bit_length)
			reserved_data |= (1 << i);//set the bit that we want to reserved as 1
			else
			reserved_data = reserved_data << 1;//shift to the correct position
		}
		reserved_data &= original_data;	//Reserved the bits that we want, and other bits clear to 0
		
		//make the mask for new data and set the bit that we want to reserved as 0
		recoverd_data = BIT_REMIX(0xFF, start_bit, bit_length, 0);
		recoverd_data &= new_data;
		
		return (recoverd_data | reserved_data);
	}
	else
	return new_data;
}
