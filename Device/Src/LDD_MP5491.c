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

HAL_StatusTypeDef mp5491_i2c_write(uint8_t reg_addr, uint8_t data_8bit,uint8_t u8Bank);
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
    uint8_t Fail = 0;

    // 1. 準備緩衝區
    tx_buffer[0] = reg_addr;
    // 3. Data (D[7:0])
    tx_buffer[1] = data_8bit;

    // 4. 執行 I2C 傳輸 (2 個數據位元組)
    if(u8Bank == Bank0)
    	hal_status = HAL_I2C_Master_Transmit(&hi2c2, (MP5491_I2C_ADDR_7BIT<<1), tx_buffer, 2, I2C_TIMEOUT_MS);
    	//Fail = HAL_I2C_Mem_Write(&hi2c2, (MP5491_I2C_ADDR_7BIT<<1), reg_addr, I2C_MEMADD_SIZE_8BIT, data_8bit , 1, I2C_TIMEOUT_MS);
    else
    	hal_status = HAL_I2C_Master_Transmit(&hi2c3, MP5491_I2C_ADDR_7BIT, tx_buffer, 2, I2C_TIMEOUT_MS);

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
/*
 * @brief 設定指定通道的 LD 電流和斜率 (Slew Rate)。
 * * @param hi2c I2C 句柄。
 * @param channel_id 1 到 4 (對應 ID1 到 ID4)。
 * @param target_current_mA 目標電流 (0mA 到 250mA)。
 * @param slew_rate_code 斜率代碼 (00: 1.5mA/us, 01: 0.75mA/us, 10: 0.375mA/us, 11: 0.1875mA/us)。
 * @return HAL_StatusTypeDef
 */
HAL_StatusTypeDef mp5491_set_current(uint8_t channel_id, float target_current_mA,  uint8_t slew_rate_code,uint8_t bank)
{
    uint16_t total_code;
    uint8_t msb_data, lsb_slew_data;
    uint8_t msb_reg_addr, lsb_reg_addr;
    HAL_StatusTypeDef status_msb, status_lsb;

    // 1. 檢查輸入參數
    if (channel_id < 1 || channel_id > 4 || target_current_mA < 0 || target_current_mA > 250.0f)
    {
        return HAL_ERROR;
    }

    // 2. 計算 10-bit 總代碼
    // Total Code = Current (mA) / 0.25 (mA/LSB)
    total_code = (uint16_t)round(target_current_mA / LD_CURRENT_STEP_MA);
    if (total_code > 1000)// 最大 250mA / 0.25mA = 1000 (約 0x3E8)
        total_code = 1000;

    // 3. 分解代碼和斜率
    msb_data = (uint8_t)(total_code >> 2);        // MSB (D[9:2])
    uint8_t lsb_data = (uint8_t)(total_code & 0x03); // LSB (D[1:0])

    // LSB 暫存器數據: D[4:3] 為 SLEW_RATE, D[1:0] 為 LSB_2_BIT_OF_ID_CURRENT
    lsb_slew_data = (slew_rate_code << 3) | (lsb_data << 0);

    // 4. 計算暫存器地址
    // ID1 (07h/08h), ID2 (09h/0Ah), ID3 (0Bh/0Ch), ID4 (0Dh/0Eh)
    msb_reg_addr = ID_MSB_REG_BASE + (channel_id - 1) * 2;
    lsb_reg_addr = ID_LSB_REG_BASE + (channel_id - 1) * 2;

    // 5. 執行 I2C 寫入 (多暫存器寫入)
    // 寫入 LSB 暫存器 (通常先寫入 MSB，但此處為多位元組，寫入順序由數據手冊決定，這裡假設地址遞增順序)
    status_msb = mp5491_i2c_write(msb_reg_addr, msb_data,bank);
    status_lsb = mp5491_i2c_write(lsb_reg_addr, lsb_slew_data,bank);

    if (status_msb != HAL_OK || status_lsb != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef mp5491_read_current(uint8_t channel_id, uint16_t *read_back_buf)
{
    HAL_StatusTypeDef status_msb, status_lsb;
    uint8_t msb_reg_addr, lsb_reg_addr;
    uint8_t msb_data = 0, lsb_data = 0;
    uint16_t total_code;

    // 參數檢查
    if (read_back_buf == NULL)
        return HAL_ERROR;

    if (channel_id < 1 || channel_id > 4)
        return HAL_ERROR;

    // 計算暫存器位址：
    // ID1: 07h/08h, ID2: 09h/0Ah, ID3: 0Bh/0Ch, ID4: 0Dh/0Eh
    msb_reg_addr = ID_MSB_REG_BASE + (channel_id - 1) * 2;
    lsb_reg_addr = ID_LSB_REG_BASE + (channel_id - 1) * 2;

    // 這裡預設從 Bank0 讀，如果之後需要 Bank1，可以再把函式多加一個 bank 參數
    status_msb = mp5491_i2c_read(msb_reg_addr, &msb_data, Bank0);
    status_lsb = mp5491_i2c_read(lsb_reg_addr, &lsb_data, Bank0);

    if (status_msb != HAL_OK || status_lsb != HAL_OK)
    {
        return HAL_ERROR;
    }

    // 組合 10-bit 總 code：
    // MSB 暫存器：D[9:2]
    // LSB 暫存器：D[1:0] 為 LSB_2_BIT_OF_ID_CURRENT
    total_code = ((uint16_t)msb_data << 2) | (lsb_data & 0x03);

    *read_back_buf = total_code;

    return HAL_OK;
}

HAL_StatusTypeDef mp5491_set_channel_enable(uint8_t channel_id,
                                            uint8_t enable,
                                            uint8_t bank)
{
    HAL_StatusTypeDef status;
    uint8_t reg_val;
    uint8_t ch_bit;

    // channel_id 檢查：只接受 1~4 (ID1~ID4)
    if (channel_id < 1 || channel_id > 4)
        return HAL_ERROR;

    // 對應到 CTL1 的 bit
    switch (channel_id)
    {
        case 1: ch_bit = MP5491_BIT_ID1_EN; break;
        case 2: ch_bit = MP5491_BIT_ID2_EN; break;
        case 3: ch_bit = MP5491_BIT_ID3_EN; break;
        case 4: ch_bit = MP5491_BIT_ID4_EN; break;
        default: return HAL_ERROR;
    }

    // 1. 讀出目前 CTL1 (01h)，避免覆蓋 ID_DELAY_SLOT 等設定
    status = mp5491_i2c_read(MP5491_REG_CTL1, &reg_val, bank);
    if (status != HAL_OK)
        return status;

    // 2. 根據 enable 設 / 清該通道的 EN bit
    if (enable)
    {
        // 開啟該通道
        reg_val |= ch_bit;

        // 同時開啟 ID_EN，讓 ID block 有被使能
        reg_val |= MP5491_BIT_ID_EN;
    }
    else
    {
        // 關閉該通道
        reg_val &= (uint8_t)~ch_bit;

        // 如果四個通道都關掉了，順便關掉 ID_EN
        if ((reg_val & (MP5491_BIT_ID1_EN |
                        MP5491_BIT_ID2_EN |
                        MP5491_BIT_ID3_EN |
                        MP5491_BIT_ID4_EN)) == 0U)
        {
            reg_val &= (uint8_t)~MP5491_BIT_ID_EN;
        }
    }

    // 3. 寫回 CTL1
    status = mp5491_i2c_write(MP5491_REG_CTL1, reg_val, bank);
    return status;
}
//-------------------------------------------------------------------------------------------------------------EOF
