#include "drivers/i2c.h"
#include "drivers/ssd1306.h"
#define SSD1306_ADDR  (0x3C << 1) //0x78

void Oled_Command(uint8_t cmd){
    I2C1_Start();
    I2C1_Addres(OLED_ADDR);
    I2C1_Write(0x00);
    I2C1_Write(cmd);
    I2C1_Stop();
}