/*
 * App_Tool.h
 *
 * Created: 2021/10/1 下午 02:04:18
 *  Author: Andy_Wu
 */ 


#ifndef APP_TOOL_H_
#define APP_TOOL_H_



uint8_t BIT_RSVD(uint8_t new_data, uint8_t start_bit, uint8_t bit_length, uint8_t original_data);
uint8_t BIT_REMIX(uint8_t data, uint8_t start_bit, uint8_t bit_length, uint8_t change_data);

#endif /* APP_TOOL_H_ */