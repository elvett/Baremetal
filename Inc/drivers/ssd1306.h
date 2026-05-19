#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

#define OLED_ADDR  0x3CU

void Oled_Command(uint8_t cmd);
void Oled_Init();

#endif