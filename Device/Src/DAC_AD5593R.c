//#include "DAC_AD5593R.h"
#include <string.h>
#include "All_Include.h"

/* ===== 內部小工具 ===== */

/* 寫一個「控制暫存器」（CONFIG 模式） */
static HAL_StatusTypeDef write_cfg16(ad5593r_t *dev, uint8_t reg4, uint16_t val)
{
    uint8_t buf[3];
    buf[0] = AD5593R_PTR_CONFIG(reg4);
    buf[1] = (uint8_t)((val >> 8) & 0xFFu);  /* MSB */
    buf[2] = (uint8_t)(val & 0xFFu);        /* LSB */
    return HAL_I2C_Master_Transmit(dev->hi2c, (uint16_t)(dev->addr7 << 1), buf, sizeof(buf), HAL_MAX_DELAY);
}

/* 寫一個 DAC 通道 12-bit 碼值（立即模式：資料高 4bit 必須為 0） */
static HAL_StatusTypeDef write_dac12(ad5593r_t *dev, uint8_t ch, uint16_t code12)
{
    if (ch > 7) return HAL_ERROR;
    if (code12 > AD5593R_DAC_MAX) code12 = AD5593R_DAC_MAX;

    uint8_t buf[3];
    buf[0] = AD5593R_PTR_DAC_WRITE(ch);
    buf[1] = (uint8_t)((code12 >> 8) & 0x0Fu);  /* MSB：高 4bit 必須為 0 */
    buf[2] = (uint8_t)(code12 & 0xFFu);
    return HAL_I2C_Master_Transmit(dev->hi2c, (uint16_t)(dev->addr7 << 1), buf, sizeof(buf), HAL_MAX_DELAY);
}

/* 夾制在 0~5V */
static inline float clamp_0_5V(float v)
{
    if (v < 0.0f) v = 0.0f;
    float vmax = AD5593R_DAC_RANGE_VOLTS; /* 5.0V */
    if (v > vmax) v = vmax;
    return v;
}

/* 依 0~5V 範圍換算 12-bit 碼值（straight binary） */
static inline uint16_t volt_to_code12(float v)
{
    v = clamp_0_5V(v);
    float code = (v / AD5593R_DAC_RANGE_VOLTS) * (float)AD5593R_DAC_MAX + 0.5f;
    if (code < 0.0f) code = 0.0f;
    if (code > (float)AD5593R_DAC_MAX) code = (float)AD5593R_DAC_MAX;
    return (uint16_t)code;
}

/* ===== 對外 API ===== */

void AD5593R_Attach(I2C_HandleTypeDef *hi2c, ad5593r_t *dev0, ad5593r_t *dev1)
{
    if (dev0) {
        dev0->hi2c = hi2c;
        dev0->addr7 = AD5593R_ADDR_A0_GND;
    }
    if (dev1) {
        dev1->hi2c = hi2c;
        dev1->addr7 = AD5593R_ADDR_A0_VCC;
    }
}

HAL_StatusTypeDef AD5593R_SoftwareReset(ad5593r_t *dev)
{
    /* 對 SW_RESET 寫 0x0DAC → 全部回預設（含 IO 85k 下拉） */
    return write_cfg16(dev, AD5593R_REG_SW_RESET, 0x0DACu);
}

HAL_StatusTypeDef AD5593R_Init_AllDAC(ad5593r_t *dev)
{
    HAL_StatusTypeDef st;

    /* 1)（可選）軟重置到已知狀態 */
    /* st = AD5593R_SoftwareReset(dev);
       if (st != HAL_OK) return st; */

    /* 2) 設定 LDAC = 即時更新（00） */
    st = write_cfg16(dev, AD5593R_REG_LDAC_MODE, AD5593R_LDAC_MODE_IMMEDIATE);
    if (st != HAL_OK) return st;

    /* 3) 所有 IO 宣告為 DAC 輸出：DAC_CONFIG = 0x00FF（bit0..7 = 1） */
    st = write_cfg16(dev, AD5593R_REG_DAC_CONFIG, 0x00FFu);
    if (st != HAL_OK) return st;

    /* 4) 設定 DAC 範圍 = 2×VREF（= 0~5V）
     *    這一步需寫入 GEN_CTRL 的對應 bit。
     *    下式將「DAC_RANGE bit」置 1，其餘維持 0；若你要同時設 ADC 範圍/Buffer/Precharge，請在此合併。
     */
    uint16_t gen_ctrl = 0x0000u
                      | AD5593R_GEN_DAC_RANGE_2xVREF;   /* 依 datasheet 確認 bit 位置 */
    st = write_cfg16(dev, AD5593R_REG_GEN_CTRL, gen_ctrl);
    if (st != HAL_OK) return st;

    /* 5)（可選）若你使用外部 2.5V 參考，通常不需啟用內參考；
     *    若要啟用內參考（僅示範），請設定 PD_REF_CTRL 的 EN_REF 位。
     *    本案預設略過。
     */
    /* st = write_cfg16(dev, AD5593R_REG_PD_REF_CTRL, AD5593R_PD_REF_EN_MASK); */
    st = write_cfg16(dev, AD5593R_REG_PD_REF_CTRL, AD5593R_PD_REF_EN_MASK);

    /* 6) 將 8 路 DAC 都寫為 2.5V（mid-scale=0x800） */
//    for (uint8_t ch = 0; ch < 8; ++ch) {
//        st = write_dac12(dev, ch, 0x0800u);
//        if (st != HAL_OK) return st;
//    }

    return HAL_OK;
}

HAL_StatusTypeDef AD5593R_DAC_SetRaw(ad5593r_t *dev, uint8_t channel, uint16_t code12)
{
    return write_dac12(dev, channel, code12);
}

HAL_StatusTypeDef AD5593R_DAC_SetVolt(ad5593r_t *dev, uint8_t channel, float volts)
{
    uint16_t code = volt_to_code12(volts);
    return write_dac12(dev, channel, code);
}

HAL_StatusTypeDef AD5593R_DAC_SetAllVolt(ad5593r_t *dev, float volts)
{
    HAL_StatusTypeDef st;
    uint16_t code = volt_to_code12(volts);
    for (uint8_t ch = 0; ch < 8; ++ch) {
        st = write_dac12(dev, ch, code);
        if (st != HAL_OK) return st;
    }
    return HAL_OK;
}

/* 讀回 CONFIG 模式下的 16-bit 控制暫存器 */
HAL_StatusTypeDef AD5593R_ReadCfg16(ad5593r_t *dev, uint8_t reg4, uint16_t *out)
{
    if (!out) return HAL_ERROR;

    HAL_StatusTypeDef st;
    uint8_t ptr = AD5593R_PTR_REG_READ(reg4);   /* 0x70 | reg4 */
    uint8_t rx[2];

    /* 寫入「Register Read Pointer」 */
    st = HAL_I2C_Master_Transmit(dev->hi2c, (uint16_t)(dev->addr7 << 1),
                                 &ptr, 1, HAL_MAX_DELAY);
    if (st != HAL_OK) return st;

    /* 重新起始讀 2 bytes（MSB, LSB） */
    st = HAL_I2C_Master_Receive(dev->hi2c, (uint16_t)(dev->addr7 << 1),
                                rx, 2, HAL_MAX_DELAY);
    if (st != HAL_OK) return st;

    *out = (uint16_t)((((uint16_t)rx[0]) << 8) | rx[1]);
    return HAL_OK;
}

/* 讀回某一路 DAC 的 input register（DAC_DATA_RD 格式） */
HAL_StatusTypeDef AD5593R_ReadDacInput(ad5593r_t *dev, uint8_t channel,
                                       uint16_t *out_code12, uint8_t *out_chan_rb)
{
    if (!out_code12 || channel > 7) return HAL_ERROR;

    HAL_StatusTypeDef st;
    uint8_t ptr = AD5593R_PTR_DAC_READ(channel);  /* 0x50 | (ch & 0x7) */
    uint8_t rx[2];

    /* 寫入 DAC 讀回的 pointer（點名通道） */
    st = HAL_I2C_Master_Transmit(dev->hi2c, (uint16_t)(dev->addr7 << 1),
                                 &ptr, 1, HAL_MAX_DELAY);
    if (st != HAL_OK) return st;

    /* 重新起始讀回 2 bytes */
    st = HAL_I2C_Master_Receive(dev->hi2c, (uint16_t)(dev->addr7 << 1),
                                rx, 2, HAL_MAX_DELAY);
    if (st != HAL_OK) return st;

    /* 解析：D15=1（DAC），D14..12=通道，D11..0=12-bit 碼值 */
    uint16_t word = (uint16_t)((((uint16_t)rx[0]) << 8) | rx[1]);
    uint8_t ch_rb = (uint8_t)((word >> 12) & 0x07u);
    uint16_t code = (uint16_t)(word & 0x0FFFu);

    if (out_chan_rb) *out_chan_rb = ch_rb;
    *out_code12 = code;
    return HAL_OK;
}

ad5593r_t d0, d1;

void App_Init_AD5593R(void)
{
	uint16_t rb1_dac12[8],rb2_dac12[8];
	uint8_t rb1_ch[8],rb2_ch[8];

	memcpy((uint8_t*)&Temp, (uint8_t*)TEMP_DEFAULT, sizeof(Temp));

    /* 確保 hi2c1 已完成 MX_I2C1_Init() 且拉阻值適當 */

    AD5593R_Attach(&hi2c2, &d0, &d1);

    /* 初始化兩顆，IO0~IO7 全為 DAC、範圍 0~5V、預設 2.5V、即時更新 */
    if (AD5593R_Init_AllDAC(&d0) != HAL_OK) {
        /* error handle */
    }
    if (AD5593R_Init_AllDAC(&d1) != HAL_OK) {
        /* error handle */
    }

    /* 設定DAC電壓: 預設2.5V */
	for(uint8_t i=0 ; i<8 ; i++)
	{
		AD5593R_DAC_SetRaw(&d0, i, Temp.AD5593R1_DAC_Code[i]);
		//AD5593R_ReadDacInput(&d0, i, &rb1_dac12[i], &rb1_ch[i]);
		AD5593R_ReadDacInput(&d0, i, &Temp.AD5593R1_DAC_Code_Rb[i], &rb1_ch[i]);
	}

	for(uint8_t i=0 ; i<8 ; i++)
	{
		AD5593R_DAC_SetRaw(&d1, i, Temp.AD5593R2_DAC_Code[i]);
//		AD5593R_ReadDacInput(&d1, i, &rb2_dac12[i], &rb2_ch[i]);
		AD5593R_ReadDacInput(&d1, i, &Temp.AD5593R2_DAC_Code_Rb[i], &rb1_ch[i]);
	}


}
