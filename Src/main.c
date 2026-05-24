#include "drivers/i2c.h"
#include "drivers/bme280.h"
#include "drivers/ssd1306.h"
#include "system.h"

int main(void)
{
    /* 1. Ініціалізація тактування системи на 168 МГц */
    SystemInit(); 

    /* 2. Ініціалізація шини I2C1 (100 кГц, PB6/PB7) */
    I2C_Init();
    delay_ms(100);

    /* 3. Ініціалізація OLED дисплею */
    Oled_Init();
    Oled_Clear();
    Oled_Print(0, 0, "BME280 init...");
    delay_ms(1000);

    /* 4. Ініціалізація BME280 та перевірка зв'язку */
    uint8_t result = BME280_Init();
    Oled_Clear();

    if (result == 0) {
        Oled_Print(0, 0, "BME280 OK");
        Oled_Print(0, 1, "Addr: 0x76");
        Oled_Print(0, 2, "ID:   0x60");
        delay_ms(2000);
    } else {
        Oled_Print(0, 0, "BME280 ERROR");
        Oled_Print(0, 1, "Not found!");
        while (1) {
        }
    }

    /* Буфери для збереження формованих рядків даних */
    char temp_buf[12];
    char press_buf[16];

    while (1) {
        /* Зчитування даних, компенсація та конвертація у рядки всередині драйвера */
        BME280_GetValues(temp_buf, press_buf);

        /* Оновлення інформації на екрані */
        Oled_Clear();
        Oled_Print(0, 0, "Temp:");
        Oled_Print(0, 1, temp_buf);

        Oled_Print(0, 3, "Press:");
        Oled_Print(0, 4, press_buf);

        delay_ms(2000); 
    }
}