#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

typedef struct {
    char c;
    uint8_t data[6];
} FontChar;

extern const FontChar Font6x8[];

#define OLED_ADDR  0x3C   
#define OLED_ADDR_WRITE   (OLED_ADDR << 1)

void Oled_DrawChar(char c);
void Oled_Command(uint8_t cmd);
void Oled_Data(uint8_t cmd);
void Oled_Init(void);
void Oled_SetCursor(uint8_t x, uint8_t page);
void Oled_Print(uint8_t x, uint8_t page, const char *str);
void Oled_Clear(void);
void Oled_ClearLine(uint8_t page);
void Oled_PrintLine(uint8_t x, uint8_t page, const char *str);

#endif