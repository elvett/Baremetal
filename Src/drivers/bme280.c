#include "drivers/bme280.h"
#include "drivers/i2c.h"
#include "system.h"

typedef struct {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
} bme280_calib_t;

static bme280_calib_t calib; 
static int32_t t_fine; 

void BME280_WriteReg(uint8_t reg, uint8_t value)
{
    I2C_Start();
    I2C_Addres(BME280_ADDR_WRITE);
    I2C_Write(reg);
    I2C_Write(value);
    I2C_Stop();
}

static uint8_t BME280_ReadReg(uint8_t reg)
{
    I2C_Start();
    I2C_Addres(BME280_ADDR_WRITE);
    I2C_Write(reg);
    I2C_Start();
    I2C_Addres(BME280_ADDR_READ);
    uint8_t value = I2C_Read_Nack();
    I2C_Stop();
    return value;
}


static void BME280_ReadCalibration(void)
{
}

static void BME280_ReadRawData(int32_t *raw_press, int32_t *raw_temp)
{
}

static int32_t BME280_CompensateTemp(int32_t raw)
{

}

static uint32_t BME280_CompensatePress(int32_t raw_press)
{

}

uint8_t BME280_Init(void)
{
    if (BME280_ReadReg(BME280_REG_ID) != BME280_CHIP_ID_VALUE) return 1;

    BME280_WriteReg(BME280_REG_RESET, 0xB6U);
    delay_ms(10);

    BME280_WriteReg(BME280_REG_CTRL_MEAS, 0x24U); 
    BME280_WriteReg(BME280_REG_CONFIG,    0x00U); 

    return 0;
}

uint8_t BME280_GetValues(char *temp_str, char *press_str)
{
    return 0;
}