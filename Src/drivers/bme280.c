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

void BME280_TempToStr(int32_t temp, char *buf)
{
    uint8_t i = 0;
    if (temp < 0) { buf[i++] = '-'; temp = -temp; }
    int32_t a = temp / 100;
    int32_t b = (temp % 100) / 10;
    if (a >= 10) buf[i++] = (char)('0' + a / 10);
    buf[i++] = (char)('0' + a % 10);
    buf[i++] = '.';
    buf[i++] = (char)('0' + b);
    buf[i++] = ' ' ;
    buf[i++] = 'C';
    buf[i]   = '\0';
}
void BME280_PressToStr(uint32_t press, char *buf)
{
    uint32_t hpa = press / 100U;
    uint8_t  i = 0;
    char     tmp[8];
    uint8_t  len = 0;
    if (hpa == 0) { buf[0] = '0'; buf[1] = '\0'; return; }
    while (hpa > 0) { tmp[len++] = (char)('0' + hpa % 10); hpa /= 10; }
    for (int8_t j = (int8_t)(len - 1); j >= 0; j--) buf[i++] = tmp[j];
    buf[i++] = ' '; buf[i++] = 'h'; buf[i++] = 'P'; buf[i++] = 'a';
    buf[i]   = '\0';
}

static void BME280_ReadCalibration(void)
{
    uint8_t buffer[24];
    I2C_Start();
    I2C_Addres(BME280_ADDR_WRITE);
    I2C_Write(0x88U);
    I2C_Start();
    I2C_Addres(BME280_ADDR_READ);

    for (int i = 0; i < 23; i++) {
        buffer[i] = I2C_Read_Ack();
    }
    buffer[23] = I2C_Read_Nack();
    I2C_Stop();

    calib.dig_T1 = (uint16_t)((buffer[1] << 8) | buffer[0]);
    calib.dig_T2 =  (int16_t)((buffer[3] << 8) | buffer[2]);
    calib.dig_T3 =  (int16_t)((buffer[5] << 8) | buffer[4]);
    calib.dig_P1 = (uint16_t)((buffer[7] << 8) | buffer[6]);
    calib.dig_P2 =  (int16_t)((buffer[9] << 8) | buffer[8]);
    calib.dig_P3 =  (int16_t)((buffer[11] << 8) | buffer[10]);
    calib.dig_P4 =  (int16_t)((buffer[13] << 8) | buffer[12]);
    calib.dig_P5 =  (int16_t)((buffer[15] << 8) | buffer[14]);
    calib.dig_P6 =  (int16_t)((buffer[17] << 8) | buffer[16]);
    calib.dig_P7 =  (int16_t)((buffer[19] << 8) | buffer[18]);
    calib.dig_P8 =  (int16_t)((buffer[21] << 8) | buffer[20]);
    calib.dig_P9 =  (int16_t)((buffer[23] << 8) | buffer[22]);
}

static void BME280_ReadRawData(int32_t *raw_press, int32_t *raw_temp)
{
    uint8_t buffer[6];

    I2C_Start();
    I2C_Addres(BME280_ADDR_WRITE);
    I2C_Write(BME280_REG_PRESS_MSB);
    I2C_Start();
    I2C_Addres(BME280_ADDR_READ);
    for (int i = 0; i < 5; i++) {
        buffer[i] = I2C_Read_Ack();
    }
    buffer[5] = I2C_Read_Nack();
    I2C_Stop();

    *raw_press = (int32_t)(((uint32_t)buffer[0] << 12) | 
                           ((uint32_t)buffer[1] <<  4) | 
                           ((uint32_t)buffer[2] >>  4));

    *raw_temp = (int32_t)(((uint32_t)buffer[3] << 12) | 
                          ((uint32_t)buffer[4] <<  4) | 
                          ((uint32_t)buffer[5] >>  4));
}

static int32_t BME280_CompensateTemp(int32_t raw)
{
    int32_t var1, var2;

    var1 = ((((raw >> 3) - ((int32_t)calib.dig_T1 << 1))) * (int32_t)calib.dig_T2) >> 11;
    var2 = (((((raw >> 4) - (int32_t)calib.dig_T1) * ((raw >> 4) - (int32_t)calib.dig_T1)) >> 12) * (int32_t)calib.dig_T3) >> 14;

    t_fine = var1 + var2;

    return (t_fine * 5 + 128) >> 8;  
}

static uint32_t BME280_CompensatePress(int32_t raw_press)
{
    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)calib.dig_P6;
    var2 = var2 + ((var1 * (int64_t)calib.dig_P5) << 17);
    var2 = var2 + (((int64_t)calib.dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)calib.dig_P3) >> 8) + ((var1 * (int64_t)calib.dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)calib.dig_P1) >> 33;

    if (var1 == 0) return 0;

    p = 1048576 - raw_press;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)calib.dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)calib.dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)calib.dig_P7) << 4);
    
    return (uint32_t)(p / 256);
}

uint8_t BME280_Init(void)
{
    if (BME280_ReadReg(BME280_REG_ID) != BME280_CHIP_ID_VALUE) return 1;

    BME280_WriteReg(BME280_REG_RESET, 0xB6U);
    delay_ms(10);

    BME280_WriteReg(BME280_REG_CTRL_MEAS, 0x24U); 
    BME280_WriteReg(BME280_REG_CONFIG,    0x00U); 

    BME280_ReadCalibration(); 

    return 0;
}

uint8_t BME280_GetValues(char *temp_str, char *press_str)
{
    int32_t raw_press, raw_temp;
    int32_t temperature;
    uint32_t pressure;
    uint8_t ctrl = BME280_ReadReg(BME280_REG_CTRL_MEAS);
    ctrl = (ctrl & 0xFCU) | 0x01U;  
    BME280_WriteReg(BME280_REG_CTRL_MEAS, ctrl);
    
    delay_ms(2); 
    
    while (BME280_ReadReg(BME280_REG_STATUS) & 0x09U) {
    }

    BME280_ReadRawData(&raw_press, &raw_temp);

    temperature = BME280_CompensateTemp(raw_temp);
    pressure = BME280_CompensatePress(raw_press);

    BME280_TempToStr(temperature, temp_str);
    BME280_PressToStr(pressure, press_str);
 
    return 0;
}