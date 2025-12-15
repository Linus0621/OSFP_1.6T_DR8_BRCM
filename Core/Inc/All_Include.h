/*
 * All_Include.h
 *
 *  Created on: 2023年7月14日
 *      Author: Andy_Chiu
 */

#ifndef INC_ALL_INCLUDE_H_
#define INC_ALL_INCLUDE_H_


#include "main.h"
#include "adc.h"
#include "crc.h"
#include "i2c.h"
//#include "spi.h"	//[Linus] 暫無SPI
#include "tim.h"
#include "gpio.h"


#include "OptionFunction.h"
#include "Common.h"

#include "init.h"
#include "I2C_Master.h"
#include "I2C_Slave.h"
#include "Temperature_Sensor.h"

#include "MAP_FLASH.h"
#include "MAP_MSA.h"
#include "MAP_SRAM.h"

#include "APP_ADC.h"
#include "App_CDB_CMD.h"
#include "App_CDB_Check_Sum_Code.h"
#include "App_CDB_CMD_OPT.h"
#include "App_CDB_PM.h"
#include "App_checkSum.h"
#include "APP_CTLE.h"
#include "App_DataPath_Check.h"
#include "APP_EEPROM.h"
//#include "APP_EXT_FLASH.h"	//[Linus] 暫無外部FLASH
#include "APP_MCU_FLASH.h"
#include "APP_VDM.h"
#include "App_Tool.h"
#include "Alarms_Warns.h"
#include "ExecuteCmd.h"
#include "StateMachine.h"

//[Linus] Device後續再加
#include "PMIC_MAX77812.h"
//#include "LDD_Control.h"
#include "TIA_MATA40764.h"
//#include "CMD_DSP.h"
//#include "App_DSP_Control_BRCM.h"
#include "DAC_AD5593R.h"

//[Linus] DSP後續再加
////*=========== BRCM DSP ==============**/
///*======app_interface======*/
///*===capi===*/
//#include "capi.h"
//#include "capi_custom.h"
//#include "capi_diag.h"
//#include "capi_test.h"
//#include "host_avs.h"
//#include "host_chip_wrapper.h"
//#include "host_diag.h"
//#include "host_diag_fec_statistics.h"
//#include "host_diag_util.h"
//#include "host_download_util.h"
//#include "host_fec_prbs.h"
//#include "host_gpio_util.h"
//#include "host_log_util.h"
//#include "host_lw_wrapper.h"
//#include "host_power_util.h"
//#include "host_test.h"
//#include "host_to_chip_ipc.h"
////#include "../../DSP/app_interface/capi/inc/host_diag_lw.h"
//
///*======Chip======*/
///*===dep===*/
////chal
//#include "chal_cw_rtmr_status_check.h"
//#include "chal_kp4_fec.h"
//#include "chal_cw_prbs.h"
//#include "chal_cw_rtmr_clkrst_control.h"
//#include "chal_cw_rtmr_clockrst_mux.h"
//#include "chal_cw_rtmr_datapath_cfg.h"
//#include "chal_cw_rtmr_kp4prbs.h"
////#include "../../DSP/chip/dep/chal/inc/chal_cw_rtmr_xdec.h"
////#include "../../DSP/chip/dep/chal/inc/chal_cw_rtmr_xenc.h"
////#include "../../DSP/chip/dep/chal/inc/chal_cw_top.h"
////#include "../../DSP/chip/dep/chal/inc/chal_cw_utils.h"
////#include "../../DSP/chip/dep/chal/inc/chal_gpio.h"
////#include "../../DSP/chip/dep/chal/inc/chal_lw_diag_info.h"
//
////common
//#include "chip_mem_map.h"
//#include "chip_mode_def.h"
//#include "cw_def.h"
//#include "cygnus_p_fw_regs.h"
//#include "cygnus_p_regs.h"
//#include "dp_wrapper_4p.h"
//#include "dsp_config.h"
//#include "dsp_utils.h"
//#include "fec_pp_regs.h"
//#include "fw_gp_reg_map.h"
//#include "host_chip_mem_map.h"
//#include "ieee_fec_align.h"
//#include "ipc_regs.h"
//#include "pam4_prbs_def.h"
////#include "../../DSP/chip/dep/common/inc/portofino_fw_regs.h"
////#include "../../DSP/chip/dep/common/inc/portofino_pp_regs.h"
////#include "../../DSP/chip/dep/common/inc/portofino_regs.h"
////#include "../../DSP/chip/dep/common/inc/portofino_rtmr_pp_regs.h"
////#include "../../DSP/chip/dep/common/inc/hw_chip_common_def_dep.h"
////ml
//#include "ml_cw_rtmr_modes.h"
////#include "../../DSP/chip/dep/ml/inc/ml_cw_rtmr_handler.h"
////#include "../../DSP/chip/dep/ml/inc/ml_cw_xbar.h"
////#include "../../DSP/chip/dep/ml/inc/DSP/chip/dep/ml/inc/ml_lw_fast_cdr_profile.h"
///*===indep===*/
//#include "access.h"
//#include "capi_custom_def.h"
//#include "capi_def.h"
//#include "capi_diag_def.h"
//#include "capi_fw_intf.h"
//#include "capi_test_def.h"
//#include "chip_common.h"
//#include "chip_common_config_ind.h"
//#include "chip_config_def.h"
//#include "common_def.h"
//#include "common_util.h"
//#include "cw_comm_def.h"
//#include "diag_fec_statistics_def.h"
//#include "fw_event_log.h"
//#include "lw_common_config_ind.h"
//#include "regs_common.h"
//#include "type_defns.h"
//#include "hw_mutex_handler.h"
//
///*======platform======*/
///*===reg_access===*/
//#include "MON2_HSIP_ENG.h"
//#include "reg_access.h"
//#include "tunnel_def.h"
///*===utills===*/
//#include "hr_time.h"
//#include "logger.h"







//#include "DSP_BRCM_MAP.h"


#endif /* INC_ALL_INCLUDE_H_ */
