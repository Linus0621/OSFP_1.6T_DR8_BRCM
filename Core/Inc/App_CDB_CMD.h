/*
 * App_CDB_CMD.h
 *
 * Created: 2018/12/26 9:40:21
 *  Author: ZhiWei_Yin
 *  Revise: 2019/07/17
 *  Author: Rick_Chen
 *
 */ 

#ifndef APP_CDB_CMD_H_
#define APP_CDB_CMD_H_

#define MSA_ONE_PAGE_SIZE 128
//#define ARRAY_SIZE(x) (sizeof(x)/sizeof((x)[0]))
#define CDB_BLOCK1_COMPLETE (0x01<<6)

#define STS_BUSY (0X01<<7)
#define STS_IDLE (0X00)
#define STS_FAIL (0x01<<6)
#define STS_OK   (0x00)
//STS_BUSY = 0 STS_FAIL = 0
#define CMD_SUCCESS 0x01
//STS_BUSY = 0 STS_FAIL = 1

#define CMD_CODE_UNKNOWN 0X01
#define PARAMETER_RANGE_ERROR 0x02
#define CdbCheckCode_Error 0x05
#define PASSWORD_ERROR 0x06

//Unlock level and privileges
#define MODULE_BOOT_UP 0x00
#define PASSWORD_DENIED 0x00
#define PASSWORD_ACCEPTED 0x01
//RPLLen = 0,RLPLChkCode = 01h to FEh
//This should not be returned by the module.
#define NOT_RETURN 0x00


//CMD Code
/**
 * commend code about CDB
 */
typedef enum
{
	//Section_9.2 CDB Module Commands
	/*Return some basic status information of the module*/
	QUERY_STATUS = 0x0000,
	/*Enter the MSA password using CDB.  CDB provided status if password is accepted or rejected.*/
	ENTER_PASSWORD = 0x0001,
	//Set New module password and commit new password to Non Volatile Storage.
	CHANGE_PASSWORD = 0x0002,
	//Disable password protection for writing to the user EEPROM
	EN_OR_DIS_PASSWORD_PROTECTIOM = 0x0003,
	//Abort Current Background Operation.
	ABORT_CURRENT_BACKGROUND_OPT = 0x0004,
	/***0005-001F  CMIS Reserved*****/
	
	//Section_9.3 CDB Feature and Capabilities Implement
	//Firmware Download Commands
	MODULE_FEATURES = 0x0040,
	FW_UPDATE_FEATURES = 0x0041,
	PERFORMANCE_MONITORING = 0x0042,
	BERT_DIAGNOSTIC =0x0043,
	
	//Section_9.4-9.5 Reserved
	//RESERVED 0x0043-0x00FF
	
	//Section_9.6 CDB Firmware Download Commands
	GET_FW_INFO = 0x0100,
	STAET_FW_DOWNLOAD = 0x0101, 
	ABORT_FW_DOWNLOAD = 0x0102,
	FW_LOAD_DATA_LPL = 0x0103,
	FW_LOAD_DATA_EPL = 0x0104,
	FW_READBACK_DATA_LPL =0x0105,
	FW_READBACK_DATA_EPL = 0x0106,
	FW_DOWNLOAD_COMPLETE = 0x0107,
	FW_COPY_IMAGE = 0x0108,
	RUN_IMAGE = 0x0109,
	COMMIT_IMAGE = 0x010A,
	//RESERVED 0x010B-0x01FF
	
	//Section_9.7 CDB Performance Monitor
	PM_CONTROLS = 0x0200,
	PM_FEATURE_ADVERTISEMENT = 0x0201,
	//RESERVED 0x0202-020F
	PM_MODULE_PARAMS_LPL = 0x0210,
	PM_MODULE_PARAMS_EPL = 0x0211,
	PM_HOST_LPL = 0x0212,
	PM_HOST_EPL = 0x0213,
	PM_MEDIA_LPL = 0x0214,
	PM_MEDIA_EPL = 0x0215,
	PM_DATA_PATH_LPL = 0x0216,
	PM_DATA_PATH_EPL = 0x0217,
	//RESERVED 0x0218-0x02F7
	
	//Section_9.8 CDB Data Monitor and Recording
	DATA_MONITORING_CONTROLS = 0x0280,
	DATA_ADVERTISEMENT = 0x0281,
	//RESERVED 0x0282-0x028F
	DATA_TEMP_HISTOGRAM = 0x0290,
	//RESERVED 0x0291-0x02FF
	
	//Section_9.9 CDB PRBS BERT
	//RESERVED 0x0300-0x037F
	
	//Section_9.10 CDB Diagnostics and Debug
	DIAG_LOOPBACKS = 0x0380,
	
	/*//not Support
	//Section_9.7 Performance Monitoring
	PM_MODULE = 0x0200,
	PM_HOST_LPL = 0x0201,
	//0202-020F RESV	
	PM_MODULE_PARAMS_LPL = 0x210h,
	PM_MODULE_PARAMS_EPL = 0x211h,
	PM_HOST_SIDE_PER_LANE_LPL = 0x212h,
	PM_HOST_SIDE_PER_LANE_EPL = 0x213h,
	PM_MEDIA_SIDE_PER_LANE_LPL = 0x214h,
	PM_MEDIA_SIDE_PER_LANE_EPL = 0x215h,
	PM_DATA_PATH_LPL = 0x216h,
	PM_DATA_PATH_EPL = 0x217h,			
	//0218-027F RESV
	
	//Section_9.8 CDB Data Monitoring and Recording
	DATA_MONITORING_CONTROLS = 0x280,
	ADVERTISEMENT = 0x281,
	//0282-2FF RESV
	
	//Section_9.9 CDB PRBS BERT
	PRBS_CAPABILITIES = 0x0300,
	PRBS_GENERATOR = 0x0301,
	PRBS_GENERATOR_ERROR_INJECTOR = 0x0302,
	PRBS_DETECTOR = 0x0303,
	PRBS_ERROR_COUNTS = 0x0304,
	PRBS_BER = 0x0305,
	//0306-037F
	
	//Section_9.10 CDB Diagnostics and Debug
	LOOPBACKS = 0x0380,
	PAM_HISTOGRAM = 0x0390,
	
	*/
	
} cdb_cmd_code_list;
//CMD
/**
 * commend code and related operation
 */
struct CDB_CMD_B
{
	/** CMD Code */
	cdb_cmd_code_list cdb_cmd_code;
	/** CMD operation */
	void (*opt)(void);
};
//LSIT
/**
 * LINK all CMD and operation
 */
struct CMD_LIST
{
	/** LIST Node */
	struct CDB_CMD_B CMD_Node;
	/** LINK NEXT LIST */
	struct CMD_LIST *Next_List;
};

typedef struct
{
	uint32_t Image_Size;
	uint32_t remain_image_size;
	uint32_t addr_block_address;
	bool Unlock_FW_Download;
	//bool Abort_FW_Download;
	bool Abort_CDB_CMD;
	uint8_t Unlock_Level;
	uint8_t update_area;				//record the bin file is for which area //2019.07.24
	uint32_t crc_result;
	uint8_t run_wo_commit;
	uint16_t Vendor_Data_FW_Ver;
	uint8_t CDB_CMD_STEP;
	uint8_t DSP_FW_update;				//2020.10.13 add, to identify the bin file is for loader DSP FW
	uint16_t DelayToReset;
}_CDB_CMD_Status;

extern PAGE9F_MEMORY_MAP PAGE9F_MEMORY;
extern PAGEA0_AF_MEMORY_MAP PAGEA0_AF_MEMORY[16];

extern _CDB_CMD_Status CDB_CMD_Status;

extern struct CMD_LIST *cmd_list_phead;
extern struct CMD_LIST * register_cmd(struct CDB_CMD_B cmds[],uint8_t cmd_num);
int8_t operation_cmd(struct CMD_LIST *cmd_list_head, cdb_cmd_code_list input_cmd_code);
void forceground_control(void);


#endif /* APP_CDB_CMD_H_ */
