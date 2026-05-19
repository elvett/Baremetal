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

void Oled_Init(void)
{
    Oled_Command(0xAE);     /* display OFF  */
    Oled_Command(0xA8); Oled_Command(0x3F);  /* mux 64       */
    Oled_Command(0x8D); Oled_Command(0x14);  /* charge pump  */
    Oled_Command(0x20); Oled_Command(0x00);  /* horiz. mode  */
    Oled_Command(0xA1);     /* seg remap    */
    Oled_Command(0xC8);     /* com scan     */
    Oled_Command(0xDA); Oled_Command(0x12);  /* com pins     */
    Oled_Command(0x81); Oled_Command(0xCF);  /* contrast     */
    Oled_Command(0xAF);     /* display ON   */
}
