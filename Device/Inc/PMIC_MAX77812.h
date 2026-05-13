/*
 * MAX77812.h
 *
 *  Created on:
 *      Author:
 */

//#ifndef _MAX77812_H_
//#define _MAX77812_H_

//-----------------------------------------------------------------------------
// Includes
//-----------------------------------------------------------------------------
#include <stdint.h>
#include <stdbool.h>
#include "MAP_SRAM.h"

extern const uint8_t PMIC_MAX77812_DEFAULT[128];

//-----------------------------------------------------------------------------
// Defines
//-----------------------------------------------------------------------------
/* 預設 7-bit I2C 位址 */
#ifndef MAX77812_ADDR_DEFAULT
#define MAX77812_ADDR_DEFAULT 0x33u
#endif

/* ----（節錄）暫存器位址：足夠 bring-up ---- */
#define MAX77812_REG_EN_CTRL     0x06u
#define MAX77812_REG_STUP_DLY1   0x07u
#define MAX77812_REG_STUP_DLY2   0x08u
#define MAX77812_REG_STUP_DLY3   0x09u
#define MAX77812_REG_SHDN_DLY1   0x0Au
#define MAX77812_REG_SHDN_DLY2   0x0Bu
#define MAX77812_REG_SHDN_DLY3   0x0Cu
#define MAX77812_REG_SHDN_DLY4   0x0Du

#define MAX77812_REG_BUCK_INT    0x20u
#define MAX77812_REG_BUCK_INT_M  0x21u
#define MAX77812_REG_BUCK_STAT   0x22u

#define MAX77812_REG_M1_VOUT     0x23u
#define MAX77812_REG_M2_VOUT     0x24u
#define MAX77812_REG_M3_VOUT     0x25u
#define MAX77812_REG_M4_VOUT     0x26u

#define MAX77812_REG_M2_CFG      0x30u
#define MAX77812_REG_M3_CFG      0x31u
#define MAX77812_REG_M4_CFG      0x32u

#define MAX77812_REG_GLB_CFG1    0x33u
#define MAX77812_REG_GLB_CFG2    0x34u
#define MAX77812_REG_GLB_CFG3    0x35u

/* EN_CTRL 位元 */
#define EN_M1_LPM   (1u<<1)
#define EN_M2_LPM   (1u<<3)
#define EN_M3_LPM   (1u<<5)
#define EN_M4_LPM   (1u<<7)
#define EN_M1       (1u<<0)
#define EN_M2       (1u<<2)
#define EN_M3       (1u<<4)
#define EN_M4       (1u<<6)

/* 裝置控制物件 */
typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t addr7;      /* 7-bit I2C 地址（不含 R/W） */
    uint32_t timeout_ms;
} max77812_t;

/* ---- API ---- */
extern void max77812_init(max77812_t *dev, I2C_HandleTypeDef *hi2c, uint8_t addr7, uint32_t timeout_ms);

/* mV→VOUT code：V = 0.250V + 0.005V * code，限制 250~1525mV */
uint8_t max77812_vout_code_from_mv(unsigned mv);

/* 設定電壓（mV） */
int max77812_set_vout_mv(max77812_t *dev, unsigned master_idx_1to4, unsigned mv);

/* 啟用/停用各相位（M1..M4） */
int max77812_set_enable(max77812_t *dev, unsigned m1, unsigned m2, unsigned m3, unsigned m4);

/* 設 LPM 位（不改變 EN 位） */
int max77812_set_lpm(max77812_t *dev, unsigned m1, unsigned m2, unsigned m3, unsigned m4);

/* 讀取 POK bits（bit0=M1, bit1=M2, ...） */
int max77812_get_pok(max77812_t *dev, uint8_t *pok_bits_out);

/* 強制 PWM（M2..M4） */
int max77812_set_forced_pwm(max77812_t *dev, unsigned master_idx_2to4, int enable);

/* 設定全域斜率（mV/us）：軟啟動/上升/下降 */
int max77812_set_slew(max77812_t *dev, unsigned ss_mv_us, unsigned ru_mv_us, unsigned rd_mv_us);

/* 啟動/關機排序延遲（DLY_STEP=0→1ms/step，=1→2ms/step；其餘值 0~31 step） */
int max77812_set_power_seq(max77812_t *dev, int dly_step_2ms, uint8_t m2_up, uint8_t m3_up, uint8_t m4_up,
                           uint8_t m1_dn, uint8_t m2_dn, uint8_t m3_dn, uint8_t m4_dn);

/* 一次設好四相（mV）並開啟 */
int max77812_config_and_enable_4phase(max77812_t *dev, unsigned m1_mv, unsigned m2_mv,
                                      unsigned m3_mv, unsigned m4_mv);

/* 範例：快速 bring-up */
int max77812_example_quick_start(max77812_t *dev);

int max77812_read_all_regs_to_map(max77812_t *dev, MAX77812_MAP *map);
int max77812_read_two_devs_to_pmic(max77812_t *dev1, max77812_t *dev2);
int max77812_set_vout_reg(max77812_t *dev, unsigned master_idx_1to4, uint8_t code);

//#endif /* _MAX77812_H_ */
