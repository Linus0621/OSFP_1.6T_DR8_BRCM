/*
 * I2C_Master.h
 *
 *  Created on: Apr 10, 2023
 *      Author: Eric_Lu
 */

#ifndef INC_I2C_MASTER_H_
#define INC_I2C_MASTER_H_

#define I2C_TIMEOUT		100
#define I2C_Redo_times	5

uint8_t LDD_TIA_I2C_M_W(uint8_t slave_addr, uint8_t reg_addr, uint8_t data);
uint8_t LDD_TIA_I2C_M_R(uint8_t slave_addr, uint8_t reg_addr, uint8_t *buffer, uint8_t num_bytes);
void MACOM_I2C_M_RW(uint8_t slave_addr, uint8_t reg_addr, uint8_t data, uint8_t checkbit);

extern uint8_t DSP_I2C_M_W_SEQUENCE(uint8_t slave_addr, uint8_t reg_addr, uint8_t* data, uint8_t size);
extern uint8_t DSP_I2C_M_R_SEQUENCE(uint8_t slave_addr, uint8_t reg_addr, uint8_t* data, uint8_t size);

#endif /* INC_I2C_MASTER_H_ */
