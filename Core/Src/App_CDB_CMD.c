/*
 * App_CDB_CMD.c
 *
 * Created: 2018/12/26 9:40:21
 *  Author: ZhiWei_Yin
 *  Revise: 2019/07/17
 *  Author: Rick_Chen
 *
 */ 

#include "All_Include.h"

// #include "CDB_CMD.h"
// #include "Check_Sum_Code.h"
PAGE9F_MEMORY_MAP 	PAGE9F_MEMORY;
PAGEA0_AF_MEMORY_MAP PAGEA0_AF_MEMORY[16];
//uint8_t PAGEA0_AF_EPL[2048];
uint8_t last_EPL_Remain[128];
struct CMD_LIST *cmd_list_phead;
cdb_cmd_code_list cdb_cmd_code;

#if CDB_Function

//for CDB CMD_0109 jump sram back-up	//move to sram.c
//struct _CDB_CMD_Status CDB_CMD_Status_CDB; 
_CDB_CMD_Status CDB_CMD_Status=	//initial
{
	.Image_Size = 0,
	.addr_block_address = 0,
#if !CDB_CMIS4_1
	.Unlock_FW_Download = false,
#else
	.Unlock_FW_Download = true,
#endif
	//.Abort_FW_Download = false,
	.Abort_CDB_CMD = false,
	.Unlock_Level = MODULE_BOOT_UP,
	.update_area = 0,
	.crc_result = 0,
	.run_wo_commit = false,
	.Vendor_Data_FW_Ver = 0x0000,
	.CDB_CMD_STEP = 0,
	.DelayToReset = 0
};


void forceground_control(void)
{
	//int8_t errorno = 0;
	//calculate CdbChkCode
	LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_BUSY;	//Clean other state and show busy
// 	check_sum.type_code = Cdb_check_code_mode;
// 	check_sum.start_address = (uint8_t*)&PAGE9F_MEMORY.CMD_Code;
// 	check_sum.end_address =	(uint8_t*)(&PAGE9F_MEMORY.LPL_Data[0] + PAGE9F_MEMORY.LPL_Len);
// 	(void)cdb_check_code(&check_sum);
	//if the checksum is same that the host write to the module and the module calculate
// 	if (check_sum.value == PAGE9F_MEMORY.CdbChkCode)
// 	{
		//get cmd code
		cdb_cmd_code = (cdb_cmd_code_list)_16bit_swap(PAGE9F_MEMORY.CMD_Code);
		//if can't match CMD
		if(operation_cmd(cmd_list_phead,cdb_cmd_code) == -1)
		{
			//don't know this CDB CMD
			LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | CMD_CODE_UNKNOWN  ;	//0x42
		}
		else
		{
			if(PAGE9F_MEMORY.RLPL_Len <= 120 && PAGE9F_MEMORY.RLPL_Len > 0)
			{
				//calculate the check sum
				check_sum.type_code = Normal_Mode;
				check_sum.start_address = &PAGE9F_MEMORY.LPL_Data[0];
				check_sum.end_address = &PAGE9F_MEMORY.LPL_Data[0] + PAGE9F_MEMORY.RLPL_Len;

				(void)cdb_check_code(&check_sum);

				//return check sum
				PAGE9F_MEMORY.RLPLChkCode = check_sum.value;
			}
			else
			{
				if (PAGE9F_MEMORY.RLPL_Len >= 0xF0 && PAGE9F_MEMORY.RLPL_Len <= 0xFF)
				{
					//calculate the check sum
					check_sum.type_code = Normal_Mode;
					check_sum.start_address = &PAGEA0_AF_MEMORY[0].EPL_Data[0];
					check_sum.end_address = &PAGEA0_AF_MEMORY[0].EPL_Data[0] + (PAGE9F_MEMORY.RLPL_Len- 0xF0+1) * MSA_ONE_PAGE_SIZE;
					(void)cdb_check_code(&check_sum);
					//return check sum
					PAGE9F_MEMORY.RLPLChkCode = check_sum.value;
				}
			}
		}
// 	}
// 	else
// 	{
// 		//CDB Check code error
// 		LOWER_MEMORY.CDB_BLOCK1_STATUS = STS_IDLE | STS_FAIL | CdbCheckCode_Error  ;	//0x45
// 	}
	//clear
	PAGE9F_MEMORY.CdbChkCode = 0;
	PAGE9F_MEMORY.EPL_Len = 0;
	PAGE9F_MEMORY.LPL_Len = 0;
	//CDB complete flag
	//LOWER_MEMORY.L_MODULE_FLAG |= CDB_BLOCK1_COMPLETE;
	//LOWER_MEMORY.L_ModuleStateChange |= CDB_BLOCK1_COMPLETE;
	
	
	MSA_FLAG.stateChangeStatus |= CDB_BLOCK1_COMPLETE << 8;		//v11.16
	LOWER_MEMORY.L_ModuleStateChange |= CDB_BLOCK1_COMPLETE ;
	CheckMask(LOWER_MEMORY.L_ModuleStateChange & 0xC0, CDB_INT, LOWER_MEMORY.M_ModuleStateChange & 0xC0);
	
}
struct CMD_LIST * register_cmd(struct CDB_CMD_B cmds[],uint8_t cmd_num)
{
	uint8_t num;
	/*head list*/
	struct CMD_LIST *CMD_Head;
	/*end list*/
	struct CMD_LIST *CMD_End;
	/*tmp list*/
	struct CMD_LIST *CMD_Tmp;
	/*assign memory*/
	CMD_Head = (struct CMD_LIST *)malloc(sizeof(struct CMD_LIST));
	/*if assign*/
	if(CMD_Head == NULL)
	{
		//error
		goto exit;
	}
	/*LIST tmp*/
	CMD_Tmp = CMD_Head;
	/*create list*/
	for(num = 0; num < cmd_num; num++)
	{
		/*assign memory*/
		CMD_End = (struct CMD_LIST *)malloc(sizeof(struct CMD_LIST));
		/*if assign memory failed*/
		if(CMD_End == NULL)
		{
			
			CMD_Tmp = CMD_Head;
			while(CMD_Tmp != NULL)
			{
				CMD_End = CMD_Tmp->Next_List;
				free(CMD_Tmp);
			}
			goto exit;
		}
		/*write cmd and operation*/
		CMD_End->CMD_Node.cdb_cmd_code = cmds[num].cdb_cmd_code;
		CMD_End->CMD_Node.opt = cmds[num].opt;
		/*write into the previous linked list*/
		CMD_Tmp->Next_List = CMD_End;
		/*link next cmd;*/
		CMD_Tmp = CMD_End;
	}
	/*end list,complete list*/
	CMD_Tmp->Next_List = NULL;
	
	exit:
	
	CMD_Head->CMD_Node.opt = cmds[0].opt;
	/*retrun head list*/
	//return CMD_Head;
	//2019.07.19, first head's opt would be 0x0 = Reset, so remove
	return CMD_Head->Next_List;
	free(CMD_Head);	//remove first
}
/**traversal linked list*/
int8_t operation_cmd(struct CMD_LIST *cmd_list_head, cdb_cmd_code_list input_cmd_code)
{
	/** Temporary variable */
	struct CMD_LIST *cmd_list_tmp;
	cmd_list_tmp = cmd_list_head;
	/* the end link list is NULL*/
	while(cmd_list_tmp != NULL)
	{
		//if input cmd code is one of cdb cmd code
		if(cmd_list_tmp->CMD_Node.cdb_cmd_code == input_cmd_code)
		{
			//execute operation
			cmd_list_tmp->CMD_Node.opt();
			//CMD operation complete
			return 0;
		}
		else
		{
			//next linked list
			cmd_list_tmp = cmd_list_tmp->Next_List;
		}
	}
	//Can't match CMD
	return -1;
}


#endif //#if CDB_Function
