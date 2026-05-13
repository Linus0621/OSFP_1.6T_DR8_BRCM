//#include "DAC_AD5593R.h"
#include <string.h>
#include "All_Include.h"

ad5593r_t d0, d1;

/* ===== 預設值 ===== */
const uint8_t DAC_DEFAULT[2][128] __attribute__((section(".FLASH_DAC"))) =	//page 0xB1-0xB2
{
	{	//IO1
		0x00, 0x00,			//Address 0x80-0x81		ADC_SEQ
		0x10, 0x00,			//Address 0x82-0x83		GEN_CTRL_REG
		0x00, 0x00,			//Address 0x84-0x85		ADC_CONFIG
		0xFF, 0x00,			//Address 0x86-0x87		DAC_CONFIG
		0x00, 0x00,			//Address 0x88-0x89		PULLDWN_CONFIG
		0x00, 0x00,			//Address 0x8A-0x8B		LDAC_MODE
		0x00, 0x00,			//Address 0x8C-0x8D		GPIO_CONFIG (no output)
		0x00, 0x00,			//Address 0x8E-0x8F		GPIO_OUTPUT
		0x00, 0x00,			//Address 0x90-0x91		GPIO_INPUT (IO0~7 input enable)
		0x00, 0x02,			//Address 0x92-0x93		PD_REF_CTRL
		0x00, 0x00,			//Address 0x94-0x95		GPIO_OPENDRAIN_CONFIG
		0x00, 0x00,			//Address 0x96-0x97		IO_TS_CONFIG
		0x00, 0x00,			//Address 0x98-0x99		SW_RESET (do NOT use)
		0x00, 0x08,			//Address 0x9A-0x9B		DAC_WR_0
		0x00, 0x08,			//Address 0x9C-0x9D		DAC_WR_1
		0x00, 0x08,			//Address 0x9E-0x9F		DAC_WR_2
		0x00, 0x08,			//Address 0xA0-0xA1		DAC_WR_3
		0x00, 0x08,			//Address 0xA2-0xA3		DAC_WR_4
		0x00, 0x08,			//Address 0xA4-0xA5		DAC_WR_5
		0x00, 0x08,			//Address 0xA6-0xA7		DAC_WR_6
		0x00, 0x08,			//Address 0xA8-0xA9		DAC_WR_7
		0x00, 0x00,			//Address 0xAA-0xAB		ADC_RESULT_0
		0x00, 0x00,			//Address 0xAC-0xAD		ADC_RESULT_1
		0x00, 0x00,			//Address 0xAE-0xAF		ADC_RESULT_2
		0x00, 0x00,			//Address 0xB0-0xB1		ADC_RESULT_3
		0x00, 0x00,			//Address 0xB2-0xB3		ADC_RESULT_4
		0x00, 0x00,			//Address 0xB4-0xB5		ADC_RESULT_5
		0x00, 0x00,			//Address 0xB6-0xB7		ADC_RESULT_6
		0x00, 0x00,			//Address 0xB8-0xB9		ADC_RESULT_7
		0x00, 0x00,			//Address 0xBA-0xBB		DAC_DATA_RD_0
		0x00, 0x00,			//Address 0xBC-0xBD		DAC_DATA_RD_1
		0x00, 0x00,			//Address 0xBE-0xBF		DAC_DATA_RD_2
		0x00, 0x00,			//Address 0xC0-0xC1		DAC_DATA_RD_3
		0x00, 0x00,			//Address 0xC2-0xC3		DAC_DATA_RD_4
		0x00, 0x00,			//Address 0xC4-0xC5		DAC_DATA_RD_5
		0x00, 0x00,			//Address 0xC6-0xC7		DAC_DATA_RD_6
		0x00, 0x00,			//Address 0xC8-0xC9		DAC_DATA_RD_7
		0x00, 0x00,			//Address 0xCA-0xCB		GPIO_RESULT_0
		0x00, 0x00,			//Address 0xCC-0xCD		GPIO_RESULT_1
		0x00, 0x00,			//Address 0xCE-0xCF		GPIO_RESULT_2
		0x00, 0x00,			//Address 0xD0-0xD1		GPIO_RESULT_3
		0x00, 0x00,			//Address 0xD2-0xD3		GPIO_RESULT_4
		0x00, 0x00,			//Address 0xD4-0xD5		GPIO_RESULT_5
		0x00, 0x00,			//Address 0xD6-0xD7		GPIO_RESULT_6
		0x00, 0x00,			//Address 0xD8-0xD9		GPIO_RESULT_7
		0x00, 0x00,			//Address 0xDA-0xDB		TMP_SENSE_RESULT
							//Address 0xDC-0xFF		RSVD_DC_FFh[46]
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	},
	{	//IO2
		0x00, 0x00,			//Address 0x80-0x81		ADC_SEQ
		0x10, 0x00,			//Address 0x82-0x83		GEN_CTRL_REG
		0x00, 0x00,			//Address 0x84-0x85		ADC_CONFIG
		0xFF, 0x00,			//Address 0x86-0x87		DAC_CONFIG
		0x00, 0x00,			//Address 0x88-0x89		PULLDWN_CONFIG
		0x00, 0x00,			//Address 0x8A-0x8B		LDAC_MODE
		0x00, 0x00,			//Address 0x8C-0x8D		GPIO_CONFIG (no output)
		0x00, 0x00,			//Address 0x8E-0x8F		GPIO_OUTPUT
		0x00, 0x00,			//Address 0x90-0x91		GPIO_INPUT (IO0~7 input enable)
		0x00, 0x02,			//Address 0x92-0x93		PD_REF_CTRL
		0x00, 0x00,			//Address 0x94-0x95		GPIO_OPENDRAIN_CONFIG
		0x00, 0x00,			//Address 0x96-0x97		IO_TS_CONFIG
		0x00, 0x00,			//Address 0x98-0x99		SW_RESET (do NOT use)
		0x00, 0x08,			//Address 0x9A-0x9B		DAC_WR_0
		0x00, 0x08,			//Address 0x9C-0x9D		DAC_WR_1
		0x00, 0x08,			//Address 0x9E-0x9F		DAC_WR_2
		0x00, 0x08,			//Address 0xA0-0xA1		DAC_WR_3
		0x00, 0x08,			//Address 0xA2-0xA3		DAC_WR_4
		0x00, 0x08,			//Address 0xA4-0xA5		DAC_WR_5
		0x00, 0x08,			//Address 0xA6-0xA7		DAC_WR_6
		0x00, 0x08,			//Address 0xA8-0xA9		DAC_WR_7
		0x00, 0x00,			//Address 0xAA-0xAB		ADC_RESULT_0
		0x00, 0x00,			//Address 0xAC-0xAD		ADC_RESULT_1
		0x00, 0x00,			//Address 0xAE-0xAF		ADC_RESULT_2
		0x00, 0x00,			//Address 0xB0-0xB1		ADC_RESULT_3
		0x00, 0x00,			//Address 0xB2-0xB3		ADC_RESULT_4
		0x00, 0x00,			//Address 0xB4-0xB5		ADC_RESULT_5
		0x00, 0x00,			//Address 0xB6-0xB7		ADC_RESULT_6
		0x00, 0x00,			//Address 0xB8-0xB9		ADC_RESULT_7
		0x00, 0x00,			//Address 0xBA-0xBB		DAC_DATA_RD_0
		0x00, 0x00,			//Address 0xBC-0xBD		DAC_DATA_RD_1
		0x00, 0x00,			//Address 0xBE-0xBF		DAC_DATA_RD_2
		0x00, 0x00,			//Address 0xC0-0xC1		DAC_DATA_RD_3
		0x00, 0x00,			//Address 0xC2-0xC3		DAC_DATA_RD_4
		0x00, 0x00,			//Address 0xC4-0xC5		DAC_DATA_RD_5
		0x00, 0x00,			//Address 0xC6-0xC7		DAC_DATA_RD_6
		0x00, 0x00,			//Address 0xC8-0xC9		DAC_DATA_RD_7
		0x00, 0x00,			//Address 0xCA-0xCB		GPIO_RESULT_0
		0x00, 0x00,			//Address 0xCC-0xCD		GPIO_RESULT_1
		0x00, 0x00,			//Address 0xCE-0xCF		GPIO_RESULT_2
		0x00, 0x00,			//Address 0xD0-0xD1		GPIO_RESULT_3
		0x00, 0x00,			//Address 0xD2-0xD3		GPIO_RESULT_4
		0x00, 0x00,			//Address 0xD4-0xD5		GPIO_RESULT_5
		0x00, 0x00,			//Address 0xD6-0xD7		GPIO_RESULT_6
		0x00, 0x00,			//Address 0xD8-0xD9		GPIO_RESULT_7
		0x00, 0x00,			//Address 0xDA-0xDB		TMP_SENSE_RESULT
							//Address 0xDC-0xFF		RSVD_DC_FFh[46]
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	},
};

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

/* ===== 對外 API ===== */

HAL_StatusTypeDef AD5593R_SoftwareReset(ad5593r_t *dev)
{
    /* 對 SW_RESET 寫 0x0DAC → 全部回預設（含 IO 85k 下拉） */
    return write_cfg16(dev, AD5593R_REG_SW_RESET, 0x0DACu);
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

/*
 * 功用：
 *   讀出目前 AD5593R 內部可讀回的設定/狀態，並寫入 DAC_MAP 結構。
 *
 * 說明：
 *   1. 先讀控制類 register（ADC_SEQ ~ SW_RESET）
 *   2. 再讀 8 路 DAC readback（DAC_DATA_RD_0 ~ DAC_DATA_RD_7）
 *   3. ADC_RESULT / GPIO_RESULT / TMP_SENSE_RESULT 這類即時回讀值，
 *      是否能直接讀到正確資料，取決於你目前 AD5593R 的模式設定。
 *      這版先把最穩定、最明確的 config 與 DAC readback 補齊。
 *
 * 參數：
 *   dev : AD5593R 裝置 handle
 *   map : 要寫入的 DAC_MAP 結構位址，例如 &DAC[0] / &DAC[1]
 *
 * 回傳：
 *   HAL_OK    : 成功
 *   HAL_ERROR : 參數錯誤或 I2C 讀取失敗
 */
HAL_StatusTypeDef AD5593R_ReadAllToMap(ad5593r_t *dev, DAC_MAP *map)
{
    HAL_StatusTypeDef st;
    uint8_t ch, ch_rb;

    if ((dev == NULL) || (map == NULL))
        return HAL_ERROR;

    /* ---------- Config / Control Registers ---------- */
    st = AD5593R_ReadCfg16(dev, AD5593R_REG_ADC_SEQ, &map->ADC_SEQ);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_GEN_CTRL, &map->GEN_CTRL_REG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_ADC_CONFIG, &map->ADC_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_DAC_CONFIG, &map->DAC_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_PULLDWN_CONFIG, &map->PULLDWN_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_LDAC_MODE, &map->LDAC_MODE);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_GPIO_CONFIG, &map->GPIO_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_GPIO_OUTPUT, &map->GPIO_OUTPUT);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_GPIO_INPUT, &map->GPIO_INPUT);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_PD_REF_CTRL, &map->PD_REF_CTRL);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_GPIO_OPENDRAIN_CONFIG, &map->GPIO_OPENDRAIN_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_IO_TS_CONFIG, &map->IO_TS_CONFIG);
    if (st != HAL_OK) return st;

    st = AD5593R_ReadCfg16(dev, AD5593R_REG_SW_RESET, &map->SW_RESET);
    if (st != HAL_OK) return st;

    /* ---------- DAC write shadow / readback ---------- */
    for (ch = 0; ch < 8; ch++)
    {
        uint16_t *p_dac_rd = &map->DAC_DATA_RD_0_7[0] + ch;

        st = AD5593R_Read_DAC_Raw(dev, ch, p_dac_rd, &ch_rb);
        if (st != HAL_OK) return st;
    }

    return HAL_OK;
}

/*
 * 功用：
 *   將兩顆 AD5593R 的目前狀態讀回，寫入全域 memory map：DAC[0], DAC[1]
 *
 * 回傳：
 *   HAL_OK    : 成功
 *   HAL_ERROR : 任一顆讀取失敗
 */
HAL_StatusTypeDef App_AD5593R_UpdateMap(void)
{
    HAL_StatusTypeDef st;

    st = AD5593R_ReadAllToMap(&d0, &DAC[0]);
    if (st != HAL_OK)
        return st;

    st = AD5593R_ReadAllToMap(&d1, &DAC[1]);
    if (st != HAL_OK)
        return st;

    return HAL_OK;
}
/* 讀回某一路 DAC 的 input register（DAC_DATA_RD 格式） */
HAL_StatusTypeDef AD5593R_Read_DAC_Raw(ad5593r_t *dev, uint8_t channel,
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

HAL_StatusTypeDef AD5593R_Set_DAC_Raw(ad5593r_t *dev, uint8_t channel, uint16_t code12)
{
    return write_dac12(dev, channel, code12);
}

HAL_StatusTypeDef AD5593R_Set_CtrlReg(ad5593r_t *dev, DAC_MAP *map)
{
    HAL_StatusTypeDef st;

    st = write_cfg16(dev, AD5593R_REG_ADC_SEQ, map->ADC_SEQ);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_GEN_CTRL, map->GEN_CTRL_REG);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_ADC_CONFIG, map->ADC_CONFIG);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_DAC_CONFIG, map->DAC_CONFIG);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_PULLDWN_CONFIG, map->PULLDWN_CONFIG);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_LDAC_MODE, map->LDAC_MODE);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_GPIO_CONFIG, map->GPIO_CONFIG);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_GPIO_OUTPUT, map->GPIO_OUTPUT);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_GPIO_INPUT, map->GPIO_INPUT);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_PD_REF_CTRL, map->PD_REF_CTRL);
    if (st != HAL_OK) return st;

    st = write_cfg16(dev, AD5593R_REG_GPIO_OPENDRAIN_CONFIG, map->GPIO_OPENDRAIN_CONFIG);
    if (st != HAL_OK) return st;

    return HAL_OK;
}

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

void AD5593R_Init(void)
{
	uint8_t rb1_ch[8],rb2_ch[8];

    /* Step1 : 配置I2C */
    AD5593R_Attach(&hi2c2, &d0, &d1);

    /* 初始化兩顆，IO0~IO7 全為 DAC、範圍 0~5V、預設 2.5V、即時更新 */
    if (AD5593R_Set_CtrlReg(&d0, &DAC[0]) != HAL_OK) {
        /* error handle */
    }
    if (AD5593R_Set_CtrlReg(&d1, &DAC[1]) != HAL_OK) {
        /* error handle */
    }

    /* 設定DAC電壓: 預設2.5V */
	for(uint8_t i=0 ; i<8 ; i++)
	{
		AD5593R_Set_DAC_Raw(&d0, i, DAC[0].DAC_WR_0_7[i]);
		AD5593R_Read_DAC_Raw(&d0, i, &DAC[0].DAC_DATA_RD_0_7[i], &rb1_ch[i]);
	}

	for(uint8_t i=0 ; i<8 ; i++)
	{
		AD5593R_Set_DAC_Raw(&d1, i, DAC[1].DAC_WR_0_7[i]);
		AD5593R_Read_DAC_Raw(&d1, i, &DAC[1].DAC_DATA_RD_0_7[i], &rb2_ch[i]);
	}

	App_AD5593R_UpdateMap();

}
