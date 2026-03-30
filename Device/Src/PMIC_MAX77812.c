#include "All_Include.h"

const uint8_t PMIC_MAX77812_DEFAULT[128] __attribute__((section("..FLASH_PMIC_MAX77812"))) =	//page 0xB0
{
	//MAX77812_1
	0x00,	//	uint8_t	REG_RESET;			//Address 0x80/0xC0 => Register address : 0x00
	0x00,	//	uint8_t	INT_SRC;			//Address 0x81/0xC1 => Register address : 0x01
	0x02,	//	uint8_t	INT_SRC_M;			//Address 0x82/0xC2 => Register address : 0x02
	0x00,	//	uint8_t	TOPSYS_INT;			//Address 0x83/0xC3 => Register address : 0x03
	0x13,	//	uint8_t	TOPSYS_INT_M;		//Address 0x84/0xC4 => Register address : 0x04
	0x00,	//	uint8_t	TOPSYS_STAT;		//Address 0x85/0xC5 => Register address : 0x05
	0x00,	//	uint8_t	EN_CTRL;			//Address 0x86/0xC6 => Register address : 0x06
	0x00,	//	uint8_t	STUP_DLY1;			//Address 0x87/0xC7 => Register address : 0x07
	0x00,	//	uint8_t	STUP_DLY2;			//Address 0x88/0xC8 => Register address : 0x08
	0x00,	//	uint8_t	STUP_DLY3;			//Address 0x89/0xC9 => Register address : 0x09
	0x00,	//	uint8_t	SHDN_DLY1;			//Address 0x8A/0xCA => Register address : 0x0A
	0x00,	//	uint8_t	SHDN_DLY2;			//Address 0x8B/0xCB => Register address : 0x0B
	0x00,	//	uint8_t	SHDN_DLY3;			//Address 0x8C/0xCC => Register address : 0x0C
	0x00,	//	uint8_t	SHDN_DLY4;			//Address 0x8D/0xCD => Register address : 0x0D
	0x02,	//	uint8_t	WDTRSTB_DEB;		//Address 0x8E/0xCE => Register address : 0x0E
	0x43,	//	uint8_t	GPI_FUNC;			//Address 0x8F/0xCF => Register address : 0x0F
	0x11,	//	uint8_t	GPI_DEB1;			//Address 0x90/0xD0 => Register address : 0x10
	0x11,	//	uint8_t	GPI_DEB2;			//Address 0x91/0xD1 => Register address : 0x11
	0x0F,	//	uint8_t	GPI_PD_CTRL;		//Address 0x92/0xD2 => Register address : 0x12
	0x82,	//	uint8_t	PROT_CFG;			//Address 0x93/0xD3 => Register address : 0x13
	0x00,	//	uint8_t	RESERVED_0x94;		//Address 0x94/0xD4
	0x10,	//	uint8_t	I2C_CFG;			//Address 0x95/0xD5 => Register address : 0x15
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,	//	uint8_t	RESERVED_0x96_0x9F;	//Address 0x96-0x9F/0xD6-0xDF
	0x00,	//	uint8_t	BUCK_INT;			//Address 0xA0/0xE0 => Register address : 0x20
	0x0F,	//	uint8_t	BUCK_INT_M;			//Address 0xA1/0xE1 => Register address : 0x21
	0x00,	//	uint8_t	BUCK_STAT;			//Address 0xA2/0xE2 => Register address : 0x22
	0x46,	//	uint8_t	M1_VOUT;			//Address 0xA3/0xE3 => Register address : 0x23
	0x46,	//	uint8_t	M2_VOUT;			//Address 0xA4/0xE4 => Register address : 0x24
	0x46,	//	uint8_t	M3_VOUT;			//Address 0xA5/0xE5 => Register address : 0x25
	0x5E,	//	uint8_t	M4_VOUT;			//Address 0xA6/0xE6 => Register address : 0x26
	0x78,	//	uint8_t	M1_VOUT_D;			//Address 0xA7/0xE7 => Register address : 0x27
	0x78,	//	uint8_t	M2_VOUT_D;			//Address 0xA8/0xE8 => Register address : 0x28
	0x78,	//	uint8_t	M3_VOUT_D;			//Address 0xA9/0xE9 => Register address : 0x29
	0x78,	//	uint8_t	M4_VOUT_D;			//Address 0xAA/0xEA => Register address : 0x2A
	0x1E,	//	uint8_t	M1_VOUT_S;			//Address 0xAB/0xEB => Register address : 0x2B
	0x1E,	//	uint8_t	M2_VOUT_S;			//Address 0xAC/0xEC => Register address : 0x2C
	0x1E,	//	uint8_t	M3_VOUT_S;			//Address 0xAD/0xED => Register address : 0x2D
	0x1E,	//	uint8_t	M4_VOUT_S;			//Address 0xAE/0xEE => Register address : 0x2E
	0xD1,	//	uint8_t	M1_CGF;				//Address 0xAF/0xEF => Register address : 0x2F
	0xD1,	//	uint8_t	M2_CGF;				//Address 0xB0/0xF0 => Register address : 0x30
	0xD1,	//	uint8_t	M3_CGF;				//Address 0xB1/0xF1 => Register address : 0x31
	0xD1,	//	uint8_t	M4_CGF;				//Address 0xB2/0xF2 => Register address : 0x32
	0x24,	//	uint8_t	GLB_CFG1;			//Address 0xB3/0xF3 => Register address : 0x33
	0x24,	//	uint8_t	GLB_CFG2;			//Address 0xB4/0xF4 => Register address : 0x34
	0x5F,	//	uint8_t	GLB_CFG3;			//Address 0xB5/0xF5 => Register address : 0x35
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,	//	uint8_t	RESERVED_0xB6_0xBF;	//Address 0xB6-0xBF/0xF6-0xFF

	//MAX77812_1
	0x00,	//	uint8_t	REG_RESET;			//Address 0x80/0xC0 => Register address : 0x00
	0x00,	//	uint8_t	INT_SRC;			//Address 0x81/0xC1 => Register address : 0x01
	0x02,	//	uint8_t	INT_SRC_M;			//Address 0x82/0xC2 => Register address : 0x02
	0x00,	//	uint8_t	TOPSYS_INT;			//Address 0x83/0xC3 => Register address : 0x03
	0x13,	//	uint8_t	TOPSYS_INT_M;		//Address 0x84/0xC4 => Register address : 0x04
	0x00,	//	uint8_t	TOPSYS_STAT;		//Address 0x85/0xC5 => Register address : 0x05
	0x00,	//	uint8_t	EN_CTRL;			//Address 0x86/0xC6 => Register address : 0x06
	0x00,	//	uint8_t	STUP_DLY1;			//Address 0x87/0xC7 => Register address : 0x07
	0x00,	//	uint8_t	STUP_DLY2;			//Address 0x88/0xC8 => Register address : 0x08
	0x00,	//	uint8_t	STUP_DLY3;			//Address 0x89/0xC9 => Register address : 0x09
	0x00,	//	uint8_t	SHDN_DLY1;			//Address 0x8A/0xCA => Register address : 0x0A
	0x00,	//	uint8_t	SHDN_DLY2;			//Address 0x8B/0xCB => Register address : 0x0B
	0x00,	//	uint8_t	SHDN_DLY3;			//Address 0x8C/0xCC => Register address : 0x0C
	0x00,	//	uint8_t	SHDN_DLY4;			//Address 0x8D/0xCD => Register address : 0x0D
	0x02,	//	uint8_t	WDTRSTB_DEB;		//Address 0x8E/0xCE => Register address : 0x0E
	0x43,	//	uint8_t	GPI_FUNC;			//Address 0x8F/0xCF => Register address : 0x0F
	0x11,	//	uint8_t	GPI_DEB1;			//Address 0x90/0xD0 => Register address : 0x10
	0x11,	//	uint8_t	GPI_DEB2;			//Address 0x91/0xD1 => Register address : 0x11
	0x0F,	//	uint8_t	GPI_PD_CTRL;		//Address 0x92/0xD2 => Register address : 0x12
	0x82,	//	uint8_t	PROT_CFG;			//Address 0x93/0xD3 => Register address : 0x13
	0x00,	//	uint8_t	RESERVED_0x94;		//Address 0x94/0xD4
	0x10,	//	uint8_t	I2C_CFG;			//Address 0x95/0xD5 => Register address : 0x15
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,	//	uint8_t	RESERVED_0x96_0x9F;	//Address 0x96-0x9F/0xD6-0xDF
	0x00,	//	uint8_t	BUCK_INT;			//Address 0xA0/0xE0 => Register address : 0x20
	0x0F,	//	uint8_t	BUCK_INT_M;			//Address 0xA1/0xE1 => Register address : 0x21
	0x00,	//	uint8_t	BUCK_STAT;			//Address 0xA2/0xE2 => Register address : 0x22
	0x82,	//	uint8_t	M1_VOUT;			//Address 0xA3/0xE3 => Register address : 0x23
	0x82,	//	uint8_t	M2_VOUT;			//Address 0xA4/0xE4 => Register address : 0x24
	0xFA,	//	uint8_t	M3_VOUT;			//Address 0xA5/0xE5 => Register address : 0x25
	0x5E,	//	uint8_t	M4_VOUT;			//Address 0xA6/0xE6 => Register address : 0x26
	0x78,	//	uint8_t	M1_VOUT_D;			//Address 0xA7/0xE7 => Register address : 0x27
	0x78,	//	uint8_t	M2_VOUT_D;			//Address 0xA8/0xE8 => Register address : 0x28
	0x78,	//	uint8_t	M3_VOUT_D;			//Address 0xA9/0xE9 => Register address : 0x29
	0x78,	//	uint8_t	M4_VOUT_D;			//Address 0xAA/0xEA => Register address : 0x2A
	0x1E,	//	uint8_t	M1_VOUT_S;			//Address 0xAB/0xEB => Register address : 0x2B
	0x1E,	//	uint8_t	M2_VOUT_S;			//Address 0xAC/0xEC => Register address : 0x2C
	0x1E,	//	uint8_t	M3_VOUT_S;			//Address 0xAD/0xED => Register address : 0x2D
	0x1E,	//	uint8_t	M4_VOUT_S;			//Address 0xAE/0xEE => Register address : 0x2E
	0xD1,	//	uint8_t	M1_CGF;				//Address 0xAF/0xEF => Register address : 0x2F
	0xD1,	//	uint8_t	M2_CGF;				//Address 0xB0/0xF0 => Register address : 0x30
	0xD1,	//	uint8_t	M3_CGF;				//Address 0xB1/0xF1 => Register address : 0x31
	0xD1,	//	uint8_t	M4_CGF;				//Address 0xB2/0xF2 => Register address : 0x32
	0x24,	//	uint8_t	GLB_CFG1;			//Address 0xB3/0xF3 => Register address : 0x33
	0x24,	//	uint8_t	GLB_CFG2;			//Address 0xB4/0xF4 => Register address : 0x34
	0x5F,	//	uint8_t	GLB_CFG3;			//Address 0xB5/0xF5 => Register address : 0x35
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,	//	uint8_t	RESERVED_0xB6_0xBF;	//Address 0xB6-0xBF/0xF6-0xFF
};

/* 依資料表：V[mV] = 250 + 5*code */
uint8_t max77812_vout_code_from_mv(unsigned mv)
{
    if (mv < 250)  mv = 250;
    if (mv > 1525) mv = 1525;
    return (uint8_t)((mv - 250) / 5);
}

static inline uint8_t sr_code_from_mv_per_us(unsigned mv_per_us)
{
    switch (mv_per_us) {
        case 1:   return 0b000;
        case 2:   return 0b001;
        case 5:   return 0b010;
        case 10:  return 0b011;
        case 20:  return 0b100;
        case 40:  return 0b101;
        case 60:  return 0b110; /* 0b111 亦代表 60 */
        default:  return 0b100; /* 預設 20 */
    }
}

/* ---- 低階 I2C：用 HAL_I2C_Mem_*，自動左移位址 ---- */
static int i2c_write_reg8_hal(max77812_t *dev, uint8_t reg, uint8_t val)
{
    if (!dev || !dev->hi2c)
    	return -1;
    uint16_t dev8 = (uint16_t)(dev->addr7 << 1);
    if (HAL_I2C_Mem_Write(dev->hi2c, dev8, reg, I2C_MEMADD_SIZE_8BIT, &val, 1, dev->timeout_ms) != HAL_OK)
        return -1;
    return 0;
}
static int i2c_read_reg8_hal(max77812_t *dev, uint8_t reg, uint8_t *val)
{
    if (!dev || !dev->hi2c || !val)
    	return -1;
    uint16_t dev8 = (uint16_t)(dev->addr7 << 1);
    if (HAL_I2C_Mem_Read(dev->hi2c, dev8, reg, I2C_MEMADD_SIZE_8BIT, val, 1, dev->timeout_ms) != HAL_OK)
        return -1;
    return 0;
}

/* ---- 公開 API ---- */
void max77812_init(max77812_t *dev, I2C_HandleTypeDef *hi2c, uint8_t addr7, uint32_t timeout_ms)
{
    dev->hi2c = hi2c;
    dev->addr7 = (addr7 == 0) ? MAX77812_ADDR_DEFAULT : addr7;
    dev->timeout_ms = (timeout_ms == 0) ? 20u : timeout_ms; /* 20ms 預設 */
}

int max77812_set_vout_mv(max77812_t *dev, unsigned master_idx_1to4, unsigned mv)
{
    uint8_t reg = 0;
    switch (master_idx_1to4)
    {
        case 1: reg = MAX77812_REG_M1_VOUT; break;
        case 2: reg = MAX77812_REG_M2_VOUT; break;
        case 3: reg = MAX77812_REG_M3_VOUT; break;
        case 4: reg = MAX77812_REG_M4_VOUT; break;
        default: return -1;
    }
    uint8_t code = max77812_vout_code_from_mv(mv);
    return i2c_write_reg8_hal(dev, reg, code);
}

int max77812_set_vout_reg(max77812_t *dev, unsigned master_idx_1to4, uint8_t code)
{
    uint8_t reg = 0;
    switch (master_idx_1to4)
    {
        case 1: reg = MAX77812_REG_M1_VOUT; break;
        case 2: reg = MAX77812_REG_M2_VOUT; break;
        case 3: reg = MAX77812_REG_M3_VOUT; break;
        case 4: reg = MAX77812_REG_M4_VOUT; break;
        default: return -1;
    }
    return i2c_write_reg8_hal(dev, reg, code);
}

int max77812_set_enable(max77812_t *dev, unsigned m1, unsigned m2, unsigned m3, unsigned m4)
{
    uint8_t val = 0;
    if (m1) val |= EN_M1;
    if (m2) val |= EN_M2;
    if (m3) val |= EN_M3;
    if (m4) val |= EN_M4;
    return i2c_write_reg8_hal(dev, MAX77812_REG_EN_CTRL, val);
}

int max77812_set_lpm(max77812_t *dev, unsigned m1, unsigned m2, unsigned m3, unsigned m4)
{
    uint8_t cur;
    if (i2c_read_reg8_hal(dev, MAX77812_REG_EN_CTRL, &cur))
    	return -1;
    cur &= ~(EN_M1_LPM|EN_M2_LPM|EN_M3_LPM|EN_M4_LPM);
    if (m1) cur |= EN_M1_LPM;
    if (m2) cur |= EN_M2_LPM;
    if (m3) cur |= EN_M3_LPM;
    if (m4) cur |= EN_M4_LPM;
    return i2c_write_reg8_hal(dev, MAX77812_REG_EN_CTRL, cur);
}

int max77812_get_pok(max77812_t *dev, uint8_t *pok_bits_out)
{
    return i2c_read_reg8_hal(dev, MAX77812_REG_BUCK_STAT, pok_bits_out);
}

int max77812_set_forced_pwm(max77812_t *dev, unsigned master_idx_2to4, int enable)
{
    uint8_t reg, v;
    switch (master_idx_2to4) {
        case 2: reg = MAX77812_REG_M2_CFG; break;
        case 3: reg = MAX77812_REG_M3_CFG; break;
        case 4: reg = MAX77812_REG_M4_CFG; break;
        default: return -1;
    }
    if (i2c_read_reg8_hal(dev, reg, &v)) return -1;
    if (enable) v |=  (1u<<1);  /* bit1: FPWM */
    else        v &= ~(1u<<1);
    return i2c_write_reg8_hal(dev, reg, v);
}

int max77812_set_slew(max77812_t *dev, unsigned ss_mv_us, unsigned ru_mv_us, unsigned rd_mv_us)
{
    uint8_t ss = sr_code_from_mv_per_us(ss_mv_us);
    uint8_t ru = sr_code_from_mv_per_us(ru_mv_us);
    uint8_t rd = sr_code_from_mv_per_us(rd_mv_us);
    if (i2c_write_reg8_hal(dev, MAX77812_REG_GLB_CFG1, (uint8_t)(ss & 0x7))) return -1;
    uint8_t cfg2 = (uint8_t)((rd & 0x7) << 4) | (uint8_t)(ru & 0x7);
    return i2c_write_reg8_hal(dev, MAX77812_REG_GLB_CFG2, cfg2);
}

int max77812_set_power_seq(max77812_t *dev, int dly_step_2ms, uint8_t m2_up, uint8_t m3_up, uint8_t m4_up,
                           uint8_t m1_dn, uint8_t m2_dn, uint8_t m3_dn, uint8_t m4_dn)
{
    uint8_t stup1 = (dly_step_2ms ? 0x80u : 0x00u) | (m2_up & 0x1Fu);
    if (i2c_write_reg8_hal(dev, MAX77812_REG_STUP_DLY1, stup1)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_STUP_DLY2, m3_up & 0x1Fu)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_STUP_DLY3, m4_up & 0x1Fu)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_SHDN_DLY1, m1_dn & 0x1Fu)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_SHDN_DLY2, m2_dn & 0x1Fu)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_SHDN_DLY3, m3_dn & 0x1Fu)) return -1;
    if (i2c_write_reg8_hal(dev, MAX77812_REG_SHDN_DLY4, m4_dn & 0x1Fu)) return -1;
    return 0;
}

int max77812_config_and_enable_4phase(max77812_t *dev, unsigned m1_mv, unsigned m2_mv,
                                      unsigned m3_mv, unsigned m4_mv)
{
    if (max77812_set_vout_mv(dev, 1, m1_mv)) return -1;
    if (max77812_set_vout_mv(dev, 2, m2_mv)) return -1;
    if (max77812_set_vout_mv(dev, 3, m3_mv)) return -1;
    if (max77812_set_vout_mv(dev, 4, m4_mv)) return -1;
    return max77812_set_enable(dev, 1, 1, 1, 1);
}

int max77812_example_quick_start(max77812_t *dev)
{
    if (max77812_set_slew(dev, 10, 20, 20)) return -1;  /* SS 10 / RU 20 / RD 20 mV/us */
    if (max77812_set_power_seq(dev, 0, 0, 1, 2, 2, 1, 0, 0)) return -1; /* 上電 M2/M3/M4 0/1/2 step；關機反序 */
    return max77812_config_and_enable_4phase(dev, 1000, 1000, 1000, 1000);
}

/*
 * 功用：
 * 讀取單顆 MAX77812 目前 0x00~0x3F 的所有暫存器值，
 * 並寫入指定的 MAX77812_MAP 結構。
 *
 * 參數：
 * dev : MAX77812 裝置控制物件
 * map : 目的地結構指標
 *
 * 回傳：
 * 0  : 成功
 * -1 : 失敗
 */
int max77812_read_all_regs_to_map(max77812_t *dev, MAX77812_MAP *map)
{
    uint8_t reg_val;

    if ((dev == NULL) || (map == NULL))
        return -1;

    if (i2c_read_reg8_hal(dev, 0x00, &map->REG_RESET)) return -1;
    if (i2c_read_reg8_hal(dev, 0x01, &map->INT_SRC)) return -1;
    if (i2c_read_reg8_hal(dev, 0x02, &map->INT_SRC_M)) return -1;
    if (i2c_read_reg8_hal(dev, 0x03, &map->TOPSYS_INT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x04, &map->TOPSYS_INT_M)) return -1;
    if (i2c_read_reg8_hal(dev, 0x05, &map->TOPSYS_STAT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x06, &map->EN_CTRL)) return -1;
    if (i2c_read_reg8_hal(dev, 0x07, &map->STUP_DLY1)) return -1;
    if (i2c_read_reg8_hal(dev, 0x08, &map->STUP_DLY2)) return -1;
    if (i2c_read_reg8_hal(dev, 0x09, &map->STUP_DLY3)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0A, &map->SHDN_DLY1)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0B, &map->SHDN_DLY2)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0C, &map->SHDN_DLY3)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0D, &map->SHDN_DLY4)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0E, &map->WDTRSTB_DEB)) return -1;
    if (i2c_read_reg8_hal(dev, 0x0F, &map->GPI_FUNC)) return -1;
    if (i2c_read_reg8_hal(dev, 0x10, &map->GPI_DEB1)) return -1;
    if (i2c_read_reg8_hal(dev, 0x11, &map->GPI_DEB2)) return -1;
    if (i2c_read_reg8_hal(dev, 0x12, &map->GPI_PD_CTRL)) return -1;
    if (i2c_read_reg8_hal(dev, 0x13, &map->PROT_CFG)) return -1;
    if (i2c_read_reg8_hal(dev, 0x14, &map->RESERVED_0x94)) return -1;
    if (i2c_read_reg8_hal(dev, 0x15, &map->I2C_CFG)) return -1;

    for (uint8_t i = 0; i < 10; i++)
    {
        if (i2c_read_reg8_hal(dev, (uint8_t)(0x16 + i), &reg_val)) return -1;
        map->RESERVED_0x96_0x9F[i] = reg_val;
    }

    if (i2c_read_reg8_hal(dev, 0x20, &map->BUCK_INT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x21, &map->BUCK_INT_M)) return -1;
    if (i2c_read_reg8_hal(dev, 0x22, &map->BUCK_STAT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x23, &map->M1_VOUT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x24, &map->M2_VOUT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x25, &map->M3_VOUT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x26, &map->M4_VOUT)) return -1;
    if (i2c_read_reg8_hal(dev, 0x27, &map->M1_VOUT_D)) return -1;
    if (i2c_read_reg8_hal(dev, 0x28, &map->M2_VOUT_D)) return -1;
    if (i2c_read_reg8_hal(dev, 0x29, &map->M3_VOUT_D)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2A, &map->M4_VOUT_D)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2B, &map->M1_VOUT_S)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2C, &map->M2_VOUT_S)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2D, &map->M3_VOUT_S)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2E, &map->M4_VOUT_S)) return -1;
    if (i2c_read_reg8_hal(dev, 0x2F, &map->M1_CGF)) return -1;
    if (i2c_read_reg8_hal(dev, 0x30, &map->M2_CGF)) return -1;
    if (i2c_read_reg8_hal(dev, 0x31, &map->M3_CGF)) return -1;
    if (i2c_read_reg8_hal(dev, 0x32, &map->M4_CGF)) return -1;
    if (i2c_read_reg8_hal(dev, 0x33, &map->GLB_CFG1)) return -1;
    if (i2c_read_reg8_hal(dev, 0x34, &map->GLB_CFG2)) return -1;
    if (i2c_read_reg8_hal(dev, 0x35, &map->GLB_CFG3)) return -1;

    for (uint8_t i = 0; i < 10; i++)
    {
        if (i2c_read_reg8_hal(dev, (uint8_t)(0x36 + i), &reg_val)) return -1;
        map->RESERVED_0xB6_0xBF[i] = reg_val;
    }

    return 0;
}

/*
 * 功用：
 * 讀取兩顆 MAX77812 的所有暫存器，
 * 並分別存入全域 PMIC.MAX77812[0] 與 PMIC.MAX77812[1]。
 *
 * 參數：
 * dev1 : 第 1 顆 MAX77812
 * dev2 : 第 2 顆 MAX77812
 *
 * 回傳：
 * 0  : 成功
 * -1 : 任一顆讀取失敗
 */
int max77812_read_two_devs_to_pmic(max77812_t *dev1, max77812_t *dev2)
{
    if (max77812_read_all_regs_to_map(dev1, &PMIC.MAX77812[0]) != 0)
        return -1;

    if (max77812_read_all_regs_to_map(dev2, &PMIC.MAX77812[1]) != 0)
        return -1;

    return 0;
}

