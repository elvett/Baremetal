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
    /* Humidity calibration coefficients */
    uint8_t  dig_H1;
    int16_t  dig_H2;
    uint8_t  dig_H3;
    int16_t  dig_H4;
    int16_t  dig_H5;
    int8_t   dig_H6;
} bme280_calib_t;

static bme280_calib_t calib; 
static int32_t t_fine; 

void BME280_WriteReg(uint8_t reg, uint8_t value)
{
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_WRITE) != 0) return; /* ЗАЩИТА */
    I2C_Write(reg);
    I2C_Write(value);
    I2C_Stop();
}

static uint8_t BME280_ReadReg(uint8_t reg)
{
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_WRITE) != 0) return 0xFF; /* ЗАЩИТА */
    I2C_Write(reg);
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_READ) != 0) return 0xFF;  /* ЗАЩИТА */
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
    buf[i++] = ' ';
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

void BME280_HumToStr(uint32_t hum, char *buf)
{
    uint32_t integer_part = hum / 1024U;
    uint32_t fractional_part = ((hum % 1024U) * 10U) / 1024U;
    uint8_t i = 0;
    
    if (integer_part >= 100) {
        buf[i++] = '1'; buf[i++] = '0'; buf[i++] = '0';
    } else {
        if (integer_part >= 10) {
            buf[i++] = (char)('0' + integer_part / 10);
        }
        buf[i++] = (char)('0' + integer_part % 10);
    }
    buf[i++] = '.';
    buf[i++] = (char)('0' + fractional_part);
    buf[i++] = ' '; buf[i++] = '%';
    buf[i]   = '\0';
}

static uint8_t BME280_ReadCalibration(void)
{
    /* 1. Optimized 26-byte buffer (covers range 0x88...0xA1) */
    uint8_t buffer[26];
    
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_WRITE) != 0) return 1; /* ЗАЩИТА */
    I2C_Write(0x88U);
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_READ) != 0) return 1;  /* ЗАЩИТА */

    for (int i = 0; i < 25; i++) {
        buffer[i] = I2C_Read_Ack();
    }
    buffer[25] = I2C_Read_Nack(); 
    I2C_Stop();

    /* Unpack temperature and pressure coefficients */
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

    calib.dig_H1 = buffer[25]; 

    /* 2. Additional read for the remaining humidity registers (0xE1...0xE7) */
    uint8_t h_buffer[7];
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_WRITE) != 0) return 1; /* ЗАЩИТА */
    I2C_Write(0xE1U);
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_READ) != 0) return 1;  /* ЗАЩИТА */

    for (int i = 0; i < 6; i++) {
        h_buffer[i] = I2C_Read_Ack();
    }
    h_buffer[6] = I2C_Read_Nack();
    I2C_Stop();

    /* Unpack dig_H2...dig_H6 considering Bosch bit packing */
    calib.dig_H2 = (int16_t)((h_buffer[1] << 8) | h_buffer[0]);
    calib.dig_H3 = h_buffer[2];
    calib.dig_H4 = (int16_t)((h_buffer[3] << 4) | (h_buffer[4] & 0x0FU));
    calib.dig_H5 = (int16_t)((h_buffer[5] << 4) | (h_buffer[4] >> 4));
    calib.dig_H6 = (int8_t)h_buffer[6];
    
    return 0;
}

static uint8_t BME280_ReadRawData(int32_t *raw_press, int32_t *raw_temp, int32_t *raw_hum)
{
    uint8_t buffer[8];

    I2C_Start();
    if (I2C_Addres(BME280_ADDR_WRITE) != 0) return 1; /* ЗАЩИТА */
    I2C_Write(BME280_REG_PRESS_MSB); 
    I2C_Start();
    if (I2C_Addres(BME280_ADDR_READ) != 0) return 1;  /* ЗАЩИТА */
    
    for (int i = 0; i < 7; i++) {
        buffer[i] = I2C_Read_Ack();
    }
    buffer[7] = I2C_Read_Nack();
    I2C_Stop();

    *raw_press = (int32_t)(((uint32_t)buffer[0] << 12) | 
                           ((uint32_t)buffer[1] <<  4) | 
                           ((uint32_t)buffer[2] >>  4));

    *raw_temp = (int32_t)(((uint32_t)buffer[3] << 12) | 
                          ((uint32_t)buffer[4] <<  4) | 
                          ((uint32_t)buffer[5] >>  4));

    *raw_hum = (int32_t)(((uint32_t)buffer[6] << 8) | (uint32_t)buffer[7]);
    
    return 0;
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

static uint32_t BME280_CompensateHum(int32_t raw_hum)
{
    int32_t v_x1_u32r;
    v_x1_u32r = (t_fine - ((int32_t)76800));
    v_x1_u32r = (((((raw_hum << 14) - (((int32_t)calib.dig_H4) << 20) - (((int32_t)calib.dig_H5) * v_x1_u32r)) +
                   ((int32_t)16384)) >> 15) *
                 (((((((v_x1_u32r * ((int32_t)calib.dig_H6)) >> 10) * (((v_x1_u32r * ((int32_t)calib.dig_H3)) >> 11) + ((int32_t)32768))) >> 10) + ((int32_t)2097152)) *
                   ((int32_t)calib.dig_H2) + 8192) >> 14));
    v_x1_u32r = (v_x1_u32r - (((((v_x1_u32r >> 15) * (v_x1_u32r >> 15)) >> 7) * ((int32_t)calib.dig_H1)) >> 4));
    v_x1_u32r = (v_x1_u32r < 0 ? 0 : v_x1_u32r);
    v_x1_u32r = (v_x1_u32r > 419430400 ? 419430400 : v_x1_u32r);
    
    return (uint32_t)(v_x1_u32r >> 12);
}

uint8_t BME280_Init(void)
{
    if (BME280_ReadReg(BME280_REG_ID) != BME280_CHIP_ID_VALUE) return 1;

    BME280_WriteReg(BME280_REG_RESET, 0xB6U);
    delay_ms(10);

    BME280_WriteReg(BME280_REG_CTRL_HUM,  0x01U);
    BME280_WriteReg(BME280_REG_CTRL_MEAS, 0x24U);
    BME280_WriteReg(BME280_REG_CONFIG,    0x00U); 

    if (BME280_ReadCalibration() != 0) return 1; 

    return 0;
}

uint8_t BME280_GetValues(char *temp_str, char *press_str, char *hum_str)
{
    int32_t raw_press, raw_temp, raw_hum;
    int32_t temperature;
    uint32_t pressure;
    uint32_t humidity;
    
    uint8_t ctrl = BME280_ReadReg(BME280_REG_CTRL_MEAS);
    if (ctrl == 0xFF) return 1;  /* ЗАЩИТА: Датчик отключен */
    
    ctrl = (ctrl & 0xFCU) | 0x01U;  
    BME280_WriteReg(BME280_REG_CTRL_MEAS, ctrl);
    
    delay_ms(2); 
    
    /* ЗАЩИТА от бесконечного цикла, если датчик пропадет прямо во время измерения */
    uint32_t wait_timeout = 2000; 
    while (BME280_ReadReg(BME280_REG_STATUS) & 0x09U) {
        if (--wait_timeout == 0) return 1;
    }

    if (BME280_ReadRawData(&raw_press, &raw_temp, &raw_hum) != 0) return 1;

    /* Calculate compensated physical values */
    temperature = BME280_CompensateTemp(raw_temp);
    pressure = BME280_CompensatePress(raw_press);
    humidity = BME280_CompensateHum(raw_hum);

    /* Convert to formatted strings */
    BME280_TempToStr(temperature, temp_str);
    BME280_PressToStr(pressure, press_str);
    BME280_HumToStr(humidity, hum_str);
 
    return 0;
}