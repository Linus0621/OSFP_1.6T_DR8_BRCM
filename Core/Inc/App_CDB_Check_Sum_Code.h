/*
 * App_CDB_Check_Sum_Code.h
 *
 * Created: 2019/5/23 16:46:24
 *  Author: ZhiWei_Yin
 *  Revise: 2019/07/17
 *  Author: Rick_Chen
 */ 


#ifndef CHECK_SUM_CODE_H_
#define CHECK_SUM_CODE_H_

typedef enum
{
	Normal_Mode = 0,
	Cdb_check_code_mode
}_type_of_check_sum;
struct _check_sum_code
{
	_type_of_check_sum type_code;
	unsigned char * start_address;
	unsigned char * end_address;
	unsigned char value;
};
extern struct _check_sum_code check_sum;
int8_t cdb_check_code(struct _check_sum_code * check_sum_code_tmp);
void crc32_compute( const unsigned char* addr, const uint32_t nBytes, uint32_t *pcrc32);
void Init_Crc32Table(void);
void clean_Crc32Table(void);
#endif /* APP_CDB_CHECK_SUM_CODE_H_ */

