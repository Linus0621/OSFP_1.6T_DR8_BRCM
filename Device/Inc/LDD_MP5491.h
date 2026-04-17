#ifndef LDD_MP5491_H
#define LDD_MP5491_H

#ifdef __cplusplus
extern "C" {
#endif

extern HAL_StatusTypeDef mp5491_i2c_write(uint8_t reg_addr, uint8_t data_8bit,uint8_t u8Bank);
extern HAL_StatusTypeDef mp5491_i2c_read(uint8_t reg_addr, uint8_t *data_8bit, uint8_t u8Bank);
extern HAL_StatusTypeDef mp5491_write_all_registers_to_device(uint8_t bank);
extern HAL_StatusTypeDef mp5491_read_all_registers_to_map(uint8_t bank);

#ifdef __cplusplus
}
#endif
#endif /* LDD_MP5491_H */
