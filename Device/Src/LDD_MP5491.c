/*
 * current_source_mp5491.c
 *
 *  Created on: Dec 2, 2025
 *      Author:
 */

/* Includes ------------------------------------------------------------------*/
//#include "Peripherals.h"
#include <All_Include.h>
/* Private define ------------------------------------------------------------*/
#define I2C_TIMEOUT_MS 1000
#define Bank0 0
#define Bank1 1

#define MP5491_REG_CTL0          0x00
#define MP5491_REG_CTL1          0x01
#define MP5491_REG_CTL2          0x03

#define MP5491_REG_GPO_CONFIG    0x19
#define MP5491_REG_GPO_PULL_UP   0x1A

#define MP5491_REG_PROTECT       0x29
#define MP5491_REG_CTL3          0x2D
#define MP5491_REG_STATUS1       0x2E
#define MP5491_REG_STATUS2       0x2F
#define MP5491_REG_STATUS3       0x30
#define MP5491_REG_STATUS4       0x31
#define MP5491_REG_INT           0x32
#define MP5491_REG_MASK          0x34
#define MP5491_REG_IADJ          0x36
/* Private function ---------------------------------------------------------*/

//-------------------------------------------------------------------------------------------------------------
#define MP5491_I2C_ADDR_7BIT 0x60 // 0x60 (43kΩ/short to GND)

// 暫存器地址基址
#define ID_MSB_REG_BASE 0x07
#define ID_LSB_REG_BASE 0x08

#define MP5491_REG_CTL1      0x01

#define MP5491_BIT_ID_EN     (1U << 7)   // ID block global enable
#define MP5491_BIT_ID1_EN    (1U << 3)   // ID1_EN
#define MP5491_BIT_ID2_EN    (1U << 2)   // ID2_EN
#define MP5491_BIT_ID3_EN    (1U << 1)   // ID3_EN
#define MP5491_BIT_ID4_EN    (1U << 0)   // ID4_EN

// LD 電流設定常數
#define LD_CURRENT_STEP_MA 0.25f // 0.25 mA/LSB

//-------------------------------------------------------------------------------------------------------------
/*
 * @brief 寫入單一暫存器到 MP5491。
 * * @param hi2c I2C 句柄。
 * @param reg_addr 要寫入的暫存器地址 (8 位元)。
 * @param data 要寫入的數據 (8 位元)。
 * @return HAL_StatusTypeDef
 */
HAL_StatusTypeDef mp5491_i2c_write(uint8_t reg_addr, uint8_t data_8bit,uint8_t u8Bank)
{
	HAL_StatusTypeDef hal_status;
    uint8_t tx_buffer[2]; // [Pointer Byte] [Data]

    // 1. 準備緩衝區
    tx_buffer[0] = reg_addr;
    // 3. Data (D[7:0])
    tx_buffer[1] = data_8bit;

    // 4. 執行 I2C 傳輸 (2 個數據位元組)
    if(u8Bank == Bank0)
    	hal_status = HAL_I2C_Master_Transmit(&hi2c2, (MP5491_I2C_ADDR_7BIT<<1), tx_buffer, 2, I2C_TIMEOUT_MS);
    else
    	hal_status = HAL_I2C_Master_Transmit(&hi2c3, (MP5491_I2C_ADDR_7BIT<<1), tx_buffer, 2, I2C_TIMEOUT_MS);

    return hal_status;
}

HAL_StatusTypeDef mp5491_i2c_read(uint8_t reg_addr, uint8_t *data_8bit, uint8_t u8Bank)
{
    HAL_StatusTypeDef hal_status;

    // 先送出要讀的暫存器位址
    if (u8Bank == Bank0)
    {
        hal_status = HAL_I2C_Master_Transmit(&hi2c2,
                                             (MP5491_I2C_ADDR_7BIT << 1),
                                             &reg_addr,
                                             1,
                                             I2C_TIMEOUT_MS);
        if (hal_status != HAL_OK)
            return hal_status;

        // 再讀回 1 byte
        hal_status = HAL_I2C_Master_Receive(&hi2c2,
                                            (MP5491_I2C_ADDR_7BIT << 1),
                                            data_8bit,
                                            1,
                                            I2C_TIMEOUT_MS);
    }
    else
    {
        hal_status = HAL_I2C_Master_Transmit(&hi2c3,
                                             (MP5491_I2C_ADDR_7BIT << 1),
                                             &reg_addr,
                                             1,
                                             I2C_TIMEOUT_MS);
        if (hal_status != HAL_OK)
            return hal_status;

        hal_status = HAL_I2C_Master_Receive(&hi2c3,
                                            (MP5491_I2C_ADDR_7BIT << 1),
                                            data_8bit,
                                            1,
                                            I2C_TIMEOUT_MS);
    }

    return hal_status;
}

//-------------------------------------------------------------------------------------------------------------


HAL_StatusTypeDef mp5491_write_all_registers_to_device(uint8_t bank)
{
    HAL_StatusTypeDef status;

    // CTL0
    status = mp5491_i2c_write(MP5491_REG_CTL0, LDD.CTL0, bank);
    if (status != HAL_OK) return status;

    // CTL1
    status = mp5491_i2c_write(MP5491_REG_CTL1, LDD.CTL1, bank);
    if (status != HAL_OK) return status;

    // CTL2
    status = mp5491_i2c_write(MP5491_REG_CTL2, LDD.CTL2, bank);
    if (status != HAL_OK) return status;

    // ID1 ~ ID4 current code
    status = mp5491_i2c_write(ID_MSB_REG_BASE, (LDD.LDD_Current_Code[0]&0xFF), bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_write(ID_LSB_REG_BASE, ((LDD.LDD_Current_Code[0]>>8)&0xFF), bank);
    if (status != HAL_OK) return status;

    status = mp5491_i2c_write(ID_MSB_REG_BASE+2, (LDD.LDD_Current_Code[1]&0xFF), bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_write(ID_LSB_REG_BASE+2, ((LDD.LDD_Current_Code[1]>>8)&0xFF), bank);
    if (status != HAL_OK) return status;

    status = mp5491_i2c_write(ID_MSB_REG_BASE+4, (LDD.LDD_Current_Code[2]&0xFF), bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_write(ID_LSB_REG_BASE+4, ((LDD.LDD_Current_Code[2]>>8)&0xFF), bank);
    if (status != HAL_OK) return status;

    status = mp5491_i2c_write(ID_MSB_REG_BASE+6, (LDD.LDD_Current_Code[3]&0xFF), bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_write(ID_LSB_REG_BASE+6, ((LDD.LDD_Current_Code[3]>>8)&0xFF), bank);
    if (status != HAL_OK) return status;

    // GPO_CONFIG
    status = mp5491_i2c_write(MP5491_REG_GPO_CONFIG, LDD.GPO_CONFIG, bank);
    if (status != HAL_OK) return status;

    // GPO_PULL_UP
    status = mp5491_i2c_write(MP5491_REG_GPO_PULL_UP, LDD.GPO_PULL_UP, bank);
    if (status != HAL_OK) return status;

    // PROTECT
    status = mp5491_i2c_write(MP5491_REG_PROTECT, LDD.PROTECT, bank);
    if (status != HAL_OK) return status;

    // CTL3
    status = mp5491_i2c_write(MP5491_REG_CTL3, LDD.CTL3, bank);
    if (status != HAL_OK) return status;

    // MASK
    status = mp5491_i2c_write(MP5491_REG_MASK, LDD.MASK, bank);
    if (status != HAL_OK) return status;

    // IADJ
    status = mp5491_i2c_write(MP5491_REG_IADJ, LDD.IADJ, bank);
    if (status != HAL_OK) return status;

    return HAL_OK;
}

HAL_StatusTypeDef mp5491_read_all_registers_to_map(uint8_t bank)
{
    HAL_StatusTypeDef status;
    uint8_t reg_val;
    uint8_t reg_msb,reg_lsb;

    // CTL0
    status = mp5491_i2c_read(MP5491_REG_CTL0, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.CTL0 = reg_val;

    // CTL1
    status = mp5491_i2c_read(MP5491_REG_CTL1, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.CTL1 = reg_val;

    // CTL2
    status = mp5491_i2c_read(MP5491_REG_CTL2, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.CTL2 = reg_val;

    // ID1 ~ ID4 current code
    status = mp5491_i2c_read(ID_MSB_REG_BASE, &reg_msb, bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_read(ID_LSB_REG_BASE, &reg_lsb, bank);
    if (status != HAL_OK) return status;
    LDD.LDD_Current_Code[0] = ((uint16_t)reg_lsb << 8) | reg_msb;
//    LDD.LDD_Current_Code[0] = ((uint16_t)reg_msb << 2) | (reg_lsb & 0x03);

    status = mp5491_i2c_read(ID_MSB_REG_BASE+2, &reg_msb, bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_read(ID_LSB_REG_BASE+2, &reg_lsb, bank);
    if (status != HAL_OK) return status;
    LDD.LDD_Current_Code[1] = ((uint16_t)reg_lsb << 8) | reg_msb;
//    LDD.LDD_Current_Code[1] = ((uint16_t)reg_msb << 2) | (reg_lsb & 0x03);

    status = mp5491_i2c_read(ID_MSB_REG_BASE+4, &reg_msb, bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_read(ID_LSB_REG_BASE+4, &reg_lsb, bank);
    if (status != HAL_OK) return status;
    LDD.LDD_Current_Code[2] = ((uint16_t)reg_lsb << 8) | reg_msb;
//    LDD.LDD_Current_Code[2] = ((uint16_t)reg_msb << 2) | (reg_lsb & 0x03);

    status = mp5491_i2c_read(ID_MSB_REG_BASE+6, &reg_msb, bank);
    if (status != HAL_OK) return status;
    status = mp5491_i2c_read(ID_LSB_REG_BASE+6, &reg_lsb, bank);
    if (status != HAL_OK) return status;
    LDD.LDD_Current_Code[3] = ((uint16_t)reg_lsb << 8) | reg_msb;
//    LDD.LDD_Current_Code[3] = ((uint16_t)reg_msb << 2) | (reg_lsb & 0x03);

    // GPO_CONFIG
    status = mp5491_i2c_read(MP5491_REG_GPO_CONFIG, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.GPO_CONFIG = reg_val;

    // GPO_PULL_UP
    status = mp5491_i2c_read(MP5491_REG_GPO_PULL_UP, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.GPO_PULL_UP = reg_val;

    // PROTECT
    status = mp5491_i2c_read(MP5491_REG_PROTECT, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.PROTECT = reg_val;

    // CTL3
    status = mp5491_i2c_read(MP5491_REG_CTL3, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.CTL3 = reg_val;

    // STATUS1
    status = mp5491_i2c_read(MP5491_REG_STATUS1, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.STATUS1 = reg_val;

    // STATUS2
    status = mp5491_i2c_read(MP5491_REG_STATUS2, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.STATUS2 = reg_val;

    // STATUS3
    status = mp5491_i2c_read(MP5491_REG_STATUS3, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.STATUS3 = reg_val;

    // STATUS4
    status = mp5491_i2c_read(MP5491_REG_STATUS4, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.STATUS4 = reg_val;

    // INT
    status = mp5491_i2c_read(MP5491_REG_INT, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.INT = reg_val;

    // MASK
    status = mp5491_i2c_read(MP5491_REG_MASK, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.MASK = reg_val;

    // IADJ
    status = mp5491_i2c_read(MP5491_REG_IADJ, &reg_val, bank);
    if (status != HAL_OK) return status;
    LDD.IADJ = reg_val;

    return HAL_OK;
}
//-------------------------------------------------------------------------------------------------------------EOF
