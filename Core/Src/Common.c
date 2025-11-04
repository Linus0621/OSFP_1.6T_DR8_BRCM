/*
 * Common_function.c
 *
 * Created: 2021/11/8 �U�� 04:29:48
 *  Author: Eric_Lu
 */ 
#include "All_Include.h"
#include "core_cm33.h"

static void NVIC_SystemReset_internal(void);
static void CoreSoftReset(void);

bool _CDB_Live_update_check(void)
{
#if CDB_Function	
	//v00.10 add For CDB live update reset key 20201117
	uint8_t length = strlen(live_update_key);
	bool cdb_live_update = true;
	for (uint8_t key_index = 0 ; key_index < length ; key_index++)
	{
		//compare file info
		if (CDB_Reset_Flag.LIVE_UPDATE_KEY[key_index] != live_update_key[key_index])
		{
			cdb_live_update = false;
			break;
		}
	}
	
	if(!cdb_live_update)
	{
		memset((uint8_t*)&_memory_map_start, 0x00, 0x1800);//clean SRAM for Live update
	}
	else
	{
		memset(&CDB_Reset_Flag.LIVE_UPDATE_KEY[0], 0x00, sizeof(CDB_Reset_Flag.LIVE_UPDATE_KEY));
	}
	
	return cdb_live_update;
#else
	return false;
#endif
}

void CDB_Live_Update_Function(void)
{
	#if CDB_Function
	static uint16_t timer_counter_DelayToReset = 0;
	if(SW_Flag.CDB_0109_Modify_Flag)
	{
		SW_Flag.CDB_0109_Modify_Flag = 0;	//clean flag
		memcpy((uint8_t*)&PAGE9F_MEMORY,(uint8_t*)&SW_Flag.CDB_0109_back_up[0],128);
		__disable_irq();
		forceground_control();
		__enable_irq();
	}
	
	
	if(SW_Flag.CDB_Live_update_reset_Flag)//add CMD0109h Delay to reset function 20210331.
	{
		if((timer_counter_DelayToReset < CDB_CMD_Status.DelayToReset) && ((CDB_CMD_Status.DelayToReset - timer_counter_DelayToReset) > 1000))
		{
			if(CDB_TCC_Flag.F_CDB_0109_delay_1s)
			{
				CDB_TCC_Flag.F_CDB_0109_delay_1s = 0;
				timer_counter_DelayToReset += 1000;
			}
		}
		else if((timer_counter_DelayToReset < CDB_CMD_Status.DelayToReset) && ((CDB_CMD_Status.DelayToReset - timer_counter_DelayToReset) <= 1000))
		{
			delay_ms((CDB_CMD_Status.DelayToReset - timer_counter_DelayToReset));
			
			if(SW_Flag.CDB_Live_update_reset_Flag == 1)
			{
				//this is for CDB Live update
				SW_Flag.CDB_Live_update_reset_Flag = 0;
				timer_counter_DelayToReset = 0;	//�M��static �ܼ�
				_reset_mcu_keep_io_state();
			}
			else if(SW_Flag.CDB_Live_update_reset_Flag == 2)
			{
				SW_Flag.CDB_Live_update_reset_Flag = 0;
				timer_counter_DelayToReset = 0;	//�M��static �ܼ�
				NVIC_SystemReset();
			}
			
		}
		else
		{

			if(SW_Flag.CDB_Live_update_reset_Flag == 1)
			{
				//this is for CDB Live update
				SW_Flag.CDB_Live_update_reset_Flag = 0;
				timer_counter_DelayToReset = 0;	//�M��static �ܼ�
				_reset_mcu_keep_io_state();
			}
			else if(SW_Flag.CDB_Live_update_reset_Flag == 2)
			{
				SW_Flag.CDB_Live_update_reset_Flag = 0;
				timer_counter_DelayToReset = 0;	//�M��static �ܼ�
				NVIC_SystemReset();
			}
		}
		
	}
	
	#endif //#if CDB_Function
}

void jump_application(uint32_t flash_address)
{
	uint32_t *app_check_address_ptr;	
	
	/* Read the first location of application section 
	   which contains the address of stack pointer.
	 * If it is 0xFFFFFFFF then the application section is empty. */
	app_check_address_ptr = (uint32_t *)flash_address;
	if(*app_check_address_ptr == 0xFFFFFFFF)
	{
		return;
	}
	/* Pointer to the Application Section */
	void (*application_code_entry)(void);
	/* Rebase the Stack Pointer */
	__set_MSP(*(uint32_t *) flash_address);
	/* Rebase the vector table base address */
	SCB->VTOR = ((uint32_t) flash_address & SCB_VTOR_TBLOFF_Msk);
	/* Load the Reset Handler address of the application */
	application_code_entry = (void (*)(void))(unsigned *)(*(unsigned *)(flash_address + 4));
	/* Jump to user Reset Handler in the application */
	application_code_entry();	
}


//G2 add, this will not change IO State will reset, under testing... 2002.09.30
void _reset_mcu_keep_io_state(void)
{
#if CDB_Function
	//this is for CDB Live update, do not clean SRAM
	memcpy(&CDB_Reset_Flag.LIVE_UPDATE_KEY, live_update_key, strlen(live_update_key));
#endif
	
	//HAL_RCC_DeInit();
	jump_application(BOOTLOADER_START_ADDRESS);
	//CoreSoftReset();
	//NVIC_SystemReset_internal();	//reset w/o change io state
	
}

void _Global_TCC_1s_init(void)
{
	memset((uint8_t*)&CDB_TCC_Flag, 0x00, sizeof(CDB_TCC_Flag));	//v00.06 add, Clean all Global TCC flag
	CDB_PM_current_value_address_init();
	HAL_TIM_Base_Start(&htim1);
	CDB_M.Total_Counter = 0;
}

void _Global_TCC_1s_Polling(void)
{
	//CDB & VDM timer 1s
	if(__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_UPDATE))
	{
		__HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);

		memset((uint8_t*)&CDB_TCC_Flag, 0x01, sizeof(CDB_TCC_Flag));	//set TCC flag for other function use
		//CDB_TCC_Flag.F_CDB_PM_Temp_HIST = 1
		//This is total Power on Time counter in Seconds, do not verify, Read only!!!!!!!!! feature use.
		CDB_M.Total_Counter ++;

		memset((uint8_t*)SW_Flag.PRBS_timer_flag, 0x01, sizeof(SW_Flag.PRBS_timer_flag)); //Set PRBS tcc flag
	}
	
}


void Debug_message_IntL(uint16_t _time_us_p_50)	//delay us
{
	#if 0
	uint8_t status = GPIO_ReadInputDataBit(INTL_PORT, INTL_PIN);
	
	if(_time_us_p_50 > 1)
		_time_us_p_50 -= 1;
	if(!status)
		INTL_DASRT;
	else
		INTL_ASRT;
	//delay_ms(1);
	delay_us(_time_us_p_50*10);
	
	if(!status)
		INTL_ASRT;
	else
		INTL_DASRT;
	#endif
	
}

void _reset_mcu(void)
{
	NVIC_SystemReset();
}

static void CoreSoftReset(void)
{
    __disable_irq();                 /* 關總中斷 */

    /* 1. 停 SysTick，避免在 reset 過程中又被打斷 */
    SysTick->CTRL = 0;

    /* 2. 動態計算 NVIC word 數 (每 word 32 個 IRQ) */
    uint32_t n_words = 1U + (SCnSCB->ICTR & 0x1FUL);
    for (uint32_t i = 0; i < n_words; ++i) {
        NVIC->ICER[i] = 0xFFFFFFFFUL;   /* Disable IRQs */
        NVIC->ICPR[i] = 0xFFFFFFFFUL;   /* Clear pending */
    }

    /* 3. 將優先權分組 & VTOR 指回應用程式的向量表（通常是 Flash 起始位址） */
    extern uint32_t g_pfnVectors[];
    SCB->VTOR = (uint32_t)g_pfnVectors;

    /* 4. 把主堆疊指標 MSP 重設為向量表的第 0 格 */
    __set_MSP(g_pfnVectors[0]);

    /* 5. 保證前述寫入都已完成 */
    __DSB();
    __ISB();

    /* 6. 跳到 ResetHandler（向量表第 1 格） */
    ((void (*)(void))g_pfnVectors[1])();

    /* 不會回來；若回來就停在這裡當保險絲 */
    for (;;)
        ;
}

static void NVIC_SystemReset_internal(void)
{
  __DSB();                                                          /* Ensure all outstanding memory accesses included
                                                                       buffered write are completed before reset */
  SCB->AIRCR  = (uint32_t)((0x5FAUL << SCB_AIRCR_VECTKEY_Pos)    |
                           (SCB->AIRCR & SCB_AIRCR_PRIGROUP_Msk) );
                            //SCB_AIRCR_SYSRESETREQ_Msk    );         /* Keep priority group unchanged */
						    //SCB_AIRCR_VECTRESET_Msk		 );

  __DSB();                                                          /* Ensure completion of memory access */

  for(;;)                                                           /* wait until reset */
  {
    __NOP();
  }

}

enum reset_reason _get_reset_reason(void)
{
	uint8_t reset_cause = RESET_REASON_UNKNOWN;
	if (__HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST))
	{
		reset_cause = RESET_REASON_LPWR;
	}
	else if (__HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST))
	{
		reset_cause = RESET_REASON_WWDG;
	}
	else if (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST))
	{
		reset_cause = RESET_REASON_IWDG;
	}
	else if (__HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST))
	{
		reset_cause = RESET_REASON_SFT; // This reset is induced by calling the ARM CMSIS `NVIC_SystemReset()` function!
	}
	else if (__HAL_RCC_GET_FLAG(RCC_FLAG_PINRST))
	{
		reset_cause = RESET_REASON_PIN;
	}
	else if (__HAL_RCC_GET_FLAG(RCC_FLAG_BORRST))
	{
		reset_cause = RESET_REASON_BOR;
	}


	return reset_cause;
}

#if 0 //FEC Monitor calculate
uint16_t float_2_cmis_f16(double val)
{
    // check some exceptional values
    switch(fpclassify(val)) {
        case FP_INFINITE:
            return 0xffff;
        case FP_ZERO:
            return 0;
        case FP_NAN:
            //max exponent, but 0 mantissa
            return ((F16_EXP_MASK)<<F16_MAN_BITS);
        //rest are handled below
        default:
            break;
    }
    if(val < 0.0) {
        //could also assert
        return 0;
    }
    if(val > 65534) { //Eric revise. 20220516
        //not quite the max possible value, which is infinite
        return 0xffff-1;
    }

    //these represent the range of mantissa values to get the most precision (2 dec places) but also
    //not run over our 2047 limit
    //these must be separated by at least 1000
    const int min_val = (F16_MAN_MASK/10); //floor(2047/10)
    const int max_val = F16_MAN_MASK;
    //the calculated exponent
    int exp = 0;
    //bring val above min_val, keep exp from saturating low
    while((val < min_val) && (exp > F16_EXP_BIAS)) {
        val *= 10;
        exp -= 1;
    }
    //bring val below max_val, keep exp from saturating high
    while((val > max_val) && (exp < (F16_EXP_MASK+F16_EXP_BIAS))) {
        val = val/10;
        exp += 1;
    }
    //round the mantissa, returning an int in the process
    return F16_EXP_SET(exp) | F16_MAN_SET(lround(val));
}
#endif


