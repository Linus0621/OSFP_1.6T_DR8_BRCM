#ifndef __STATEMACHINE__
#define __STATEMACHINE__

#include <stdint.h>

#define ALL_CHANNEL   0xFF

#define MODULE_LP     0x02//1 << 1
#define MODULE_PWRUP  0x04//2 << 1
#define MODULE_READY  0x06//3 << 1
#define MODULE_PWRDN  0x08//4 << 1

//CMIS4.0_190516, Add 3 new states
#define DATA_PATH_DEACTIVATED 	0x01
#define DATA_PATH_INIT        	0x02
#define DATA_PATH_DEINIT      	0x03
#define DATA_PATH_ACTIVATED   	0x04
#define DATA_PATH_Tx_Turn_On  	0x05
#define DATA_PATH_Tx_Turn_Off 	0x06
#define DATA_PATH_Initialized 	0x07

//use in DEBUG_MEMORY.Now_State  Byte 0xD3
//Sub States of I2C Communication
#define EXE_CMD                 0x10 //CMIS4.0_190514, 0x01->0x10
#define FLAG_SETTING            0x20 //CMIS4.0_190514, 0x02->0x20
//CMIS4.0_190514, Set the State Same with MSA
#define MODULE_LOWPOWER_STATE   0x02
#define MODULE_PWRUP_STATE      0x04
#define MODULE_READY_STATE      0x06
#define MODULE_PWRDN_STATE      0x08
#define MANUAL           		0x01 //CMIS4.0_190514, 0x30->0x01


extern uint8_t LowPowerMode;
extern uint8_t UpdateTime;

//CMIS4.0_190514, Continuous Sample InitMode Signal
void setModuleState(void);

//SR8_G2,2020.09.23 add, remove from main.c to StateMachine.c
void monitor_LowPowerMode_init(void);
uint8_t LowPwrS(void);

//CMIS4.0_190516, For Configure DataPath State Machine
void DataPath_Config(void);
void QSFP_DD_SR8_StateMachine(void);

extern uint16_t Device_has_Read_Times;

#endif  //__STATEMACHINE__



