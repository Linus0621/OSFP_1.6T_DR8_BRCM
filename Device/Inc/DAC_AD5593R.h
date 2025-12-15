#ifndef AD5593R_H
#define AD5593R_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32h5xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* ========= 裝置定義 ========= */

/* 兩顆晶片的 7-bit I2C 位址：
 * A0=GND → 0x10,  A0=VCC → 0x11
 * （HAL 傳入 DevAddress 使用 7-bit，不要左移；HAL 內部會處理 R/W 位）
 */
#define AD5593R_ADDR_A0_GND   (0x10u)
#define AD5593R_ADDR_A0_VCC   (0x11u)

/* 你系統中的兩顆裝置 ID */
typedef enum {
    AD5593R_DEV0 = 0,   /* A0=GND */
    AD5593R_DEV1 = 1    /* A0=VCC */
} ad5593r_dev_t;

/* ========= Pointer Byte（高 4bit=模式，低 4bit=子欄位） ========= */

/* CONFIG 模式下：低 4bit = 控制暫存器代號 */
#define AD5593R_PTR_CONFIG(reg4)      ((uint8_t)(0x00u | ((reg4) & 0x0Fu)))

/* DAC 寫入（低 3bit = 通道 0..7）→ 後接 16bit：Bits[11:0]=碼值，Bits[15:12]=0 */
#define AD5593R_PTR_DAC_WRITE(ch)     ((uint8_t)(0x10u | ((ch) & 0x07u)))

/* 讀回類（供參考，本範例未用到）： */
#define AD5593R_PTR_ADC_READ          (0x40u)
#define AD5593R_PTR_DAC_READ(ch)      ((uint8_t)(0x50u | ((ch) & 0x07u)))
#define AD5593R_PTR_GPIO_READ         (0x60u)
#define AD5593R_PTR_REG_READ(reg4)    ((uint8_t)(0x70u | ((reg4) & 0x0Fu)))

/* ========= CONFIG 模式下的「控制暫存器代號」（低 4bit） =========
 * 這些值在 datasheet 的「Table 10」或「Register Map」。
 * 若你的手冊不同，請對照後調整。
 */
#define AD5593R_REG_ADC_SEQ           (0x02u)
#define AD5593R_REG_GEN_CTRL          (0x03u)
#define AD5593R_REG_ADC_CONFIG        (0x04u)
#define AD5593R_REG_DAC_CONFIG        (0x05u)
#define AD5593R_REG_GPIO_WCONF        (0x08u)
#define AD5593R_REG_GPIO_WDATA        (0x09u)
#define AD5593R_REG_GPIO_RCONF        (0x0Au)
#define AD5593R_REG_PD_REF_CTRL       (0x0Bu)
#define AD5593R_REG_OPEN_DRAIN        (0x0Cu)
#define AD5593R_REG_TRISTATE          (0x0Du)
#define AD5593R_REG_LDAC_MODE         (0x07u)
#define AD5593R_REG_SW_RESET          (0x0Fu)

/* ========= GEN_CTRL 與相關 bit（請依 datasheet 確認 bit 位置） =========
 * 下列巨集為常見版本示意：設定 DAC 範圍為 2×VREF（= 0~5V）
 * 如你的手冊 bit 位置不同，請調整 *_POS 與 mask。
 */
#define AD5593R_GEN_DAC_RANGE_POS     (4u)     /* <<-- 請對照手冊確認 */
#define AD5593R_GEN_ADC_RANGE_POS     (2u)     /* <<-- 請對照手冊確認 */
#define AD5593R_GEN_RANGE_MASK(pos)   (1u << (pos))
#define AD5593R_GEN_DAC_RANGE_2xVREF  (AD5593R_GEN_RANGE_MASK(AD5593R_GEN_DAC_RANGE_POS))
#define AD5593R_GEN_ADC_RANGE_2xVREF  (AD5593R_GEN_RANGE_MASK(AD5593R_GEN_ADC_RANGE_POS))
/* 其他像 buffer / precharge / IO_LOCK 亦可在此補齊巨集 */

/* PD_REF_CTRL：內部 2.5V 參考啟用（如需）→ 本案 VREF 已接 2.5V 外部，通常可關閉內部參考。 */
#define AD5593R_PD_REF_EN_POS         (9u)     /* <<-- 如需使用內參考請確認 bit 位置 */
#define AD5593R_PD_REF_EN_MASK        (1u << AD5593R_PD_REF_EN_POS)

/* LDAC Mode：00=即時更新、01=暫存、10=觸發一次「全更新」 */
#define AD5593R_LDAC_MODE_IMMEDIATE   (0x0000u)
#define AD5593R_LDAC_MODE_BUFFER      (0x0001u)
#define AD5593R_LDAC_MODE_TRIGGER     (0x0002u)

/* ========= 轉換與界限 ========= */
#define AD5593R_DAC_BITS              (12u)
#define AD5593R_DAC_MAX               ((1u << AD5593R_DAC_BITS) - 1u) /* 4095 */
#define AD5593R_VREF_VOLTS            (2.5f)   /* 你的硬體 VREF=2.5V */
#define AD5593R_DAC_RANGE_VOLTS       (AD5593R_VREF_VOLTS * 2.0f) /* 設定 0~5V */

/* 裝置物件 */
typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t addr7;  /* 7-bit address */
} ad5593r_t;

/* ========= API ========= */

/* 建立兩顆裝置的物件（不觸發 I2C） */
void AD5593R_Attach(I2C_HandleTypeDef *hi2c, ad5593r_t *dev0, ad5593r_t *dev1);

/* 初始化：將 IO0~IO7 全部設為 DAC、DAC 範圍=0~5V、LDAC=即時、預設 2.5V */
HAL_StatusTypeDef AD5593R_Init_AllDAC(ad5593r_t *dev);

/* 設定單一通道（0..7）的 DAC raw 12-bit 值，立即更新輸出 */
HAL_StatusTypeDef AD5593R_DAC_SetRaw(ad5593r_t *dev, uint8_t channel, uint16_t code12);

/* 設定單一通道（0..7）的 DAC 電壓（0~5V），立即更新輸出 */
HAL_StatusTypeDef AD5593R_DAC_SetVolt(ad5593r_t *dev, uint8_t channel, float volts);

/* 批次把 8 路都寫成同一個電壓（例如 2.5V 上電預設） */
HAL_StatusTypeDef AD5593R_DAC_SetAllVolt(ad5593r_t *dev, float volts);

/* 軟體重置（可選）：寫 0x0DAC 到 SW_RESET */
HAL_StatusTypeDef AD5593R_SoftwareReset(ad5593r_t *dev);

/* 讀回 CONFIG 模式下的 16-bit 控制暫存器（例如 GEN_CTRL、DAC_CONFIG...）
 * reg4 = 低 4bit 暫存器代號（如 AD5593R_REG_GEN_CTRL）
 * out  = 回讀的 16-bit 值
 */
HAL_StatusTypeDef AD5593R_ReadCfg16(ad5593r_t *dev, uint8_t reg4, uint16_t *out);

/* 讀回某一路 DAC 的 input register（確認已寫入的 12-bit 碼值）
 * channel = 0..7
 * out_code12 = 12-bit 碼值（0..4095）
 * out_chan_rb（可為 NULL）= 回讀封包中的通道代碼（理論上會等於 channel）
 */
HAL_StatusTypeDef AD5593R_ReadDacInput(ad5593r_t *dev, uint8_t channel,
                                       uint16_t *out_code12, uint8_t *out_chan_rb);

extern void App_Init_AD5593R(void);

#ifdef __cplusplus
}
#endif
#endif /* AD5593R_H */
