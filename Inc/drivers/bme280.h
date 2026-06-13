#ifndef BME280_H
#define BME280_H

#include <stdint.h>

#define BME280_CHIP_ADDR          0x76U
#define BME280_ADDR_WRITE         (BME280_CHIP_ADDR << 1)
#define BME280_ADDR_READ          ((BME280_CHIP_ADDR << 1) | 1U)

#define BME280_REG_CALIB_START    0x88U
#define BME280_REG_ID             0xD0U
#define BME280_REG_RESET          0xE0U
#define BME280_REG_CTRL_HUM       0xF2U  
#define BME280_REG_STATUS         0xF3U
#define BME280_REG_CTRL_MEAS      0xF4U  
#define BME280_REG_CONFIG         0xF5U
#define BME280_REG_PRESS_MSB      0xF7U  
#define BME280_REG_TEMP_MSB       0xFAU

#define BME280_CHIP_ID_VALUE      0x60U
uint8_t BME280_Init(void);

void    BME280_WriteReg(uint8_t reg, uint8_t value);

uint8_t BME280_GetValues(char *temp_str, char *press_str, char *hum_str);

#endif 