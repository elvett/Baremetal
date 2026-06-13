#include "drivers/i2c.h"
#include "drivers/ssd1306.h"
#include "drivers/uart.h"
#include "drivers/timer.h"
#include "drivers/button.h"
#include "drivers/bme280.h"
#include "system.h"

typedef enum {
    STATE_INIT,
    STATE_IDLE,
    STATE_READ_SENSOR,
    STATE_DISPLAY,
    STATE_SLEEP,
    STATE_ERROR
} SystemState;

static void int_to_str2(int num, char *out)
{
    out[0] = (num / 10) + '0';
    out[1] = (num % 10) + '0';
    out[2] = '\0';
}

int main(void)
{
    SystemState state = STATE_INIT;

    char string_buf[32];
    char time_str[9];
    char temp_str[16];
    char press_str[16];
    char hum_str[16];

    while (1)
    {
        switch (state)
        {
            case STATE_INIT:
            {
                SystemInit();
                I2C_Init();
                Uart_Init();
                Timer7_Interrupt_Init();
                Button_Init();

                Oled_Init();
                Oled_Clear();
                Oled_PrintLine(0, 0, "BME280 init...");

                Uart_SendString("\r\n[SYS] STATE_INIT: Initializing peripherals...\r\n");

                /* Short delay for sensor power rail to stabilize */
                delay_ms(100);

                if (BME280_Init() != 0) {
                    state = STATE_ERROR;
                    break;
                }

                Oled_Clear();
                Oled_PrintLine(0, 0, "BME280 OK");
                Oled_PrintLine(0, 1, "Addr: 0x76");
                Oled_PrintLine(0, 2, "ID:   0x60");

                Uart_SendString("[SYS] BME280 OK (Addr: 0x76, ID: 0x60). Entering STATE_IDLE.\r\n");
                delay_ms(1000);

                Oled_Clear();
                state = STATE_IDLE;
                break;
            }

            case STATE_IDLE:
                if (button_flag) {
                    button_flag = 0;
                    state = STATE_SLEEP;
                    break;
                }

                if (USART2->SR & USART_SR_RXNE) {
                    UART_ReadString(string_buf, sizeof(string_buf));
                    UART_ParseAndSetTime(string_buf);
                }

                if (timer_flag) {
                    timer_flag = 0;
                    state = STATE_READ_SENSOR;
                }
                break;

            case STATE_READ_SENSOR:
                if (BME280_GetValues(temp_str, press_str, hum_str) != 0) {
                    temp_str[0]  = '-'; temp_str[1]  = '-'; temp_str[2]  = '\0';
                    press_str[0] = '-'; press_str[1] = '-'; press_str[2] = '\0';
                    hum_str[0]   = '-'; hum_str[1]   = '-'; hum_str[2]   = '\0';
                }
                state = STATE_DISPLAY;
                break;

            case STATE_DISPLAY:
            {
                char h_s[3], m_s[3], s_s[3];
                int_to_str2(hrs,  h_s);
                int_to_str2(mins, m_s);
                int_to_str2(secs, s_s);

                time_str[0] = h_s[0]; time_str[1] = h_s[1]; time_str[2] = ':';
                time_str[3] = m_s[0]; time_str[4] = m_s[1]; time_str[5] = ':';
                time_str[6] = s_s[0]; time_str[7] = s_s[1]; time_str[8] = '\0';

                Oled_PrintLine(0, 0, time_str);
                Oled_PrintLine(0, 1, temp_str);
                Oled_PrintLine(0, 2, press_str);
                Oled_PrintLine(0, 3, hum_str);

                Uart_SendString("[DATA] ");
                Uart_SendString(time_str);  Uart_SendString(" | ");
                Uart_SendString(temp_str);  Uart_SendString(" | ");
                Uart_SendString(press_str); Uart_SendString(" | ");
                Uart_SendString(hum_str);   Uart_SendString("\r\n");

                state = STATE_IDLE;
                break;
            }

            case STATE_SLEEP:
                Oled_Clear();
                Uart_SendString("[SYS] Entering SLEEP mode (Display OFF).\r\n");

                while (!button_flag) {
                    Enter_Sleep_Mode();

                    if (timer_flag) {
                        timer_flag = 0;
                    }
                }

                button_flag = 0;
                Oled_Clear();
                Uart_SendString("[SYS] Waking up from SLEEP mode (Display ON).\r\n");
                state = STATE_IDLE;
                break;

            case STATE_ERROR:
                Oled_Clear();
                Oled_PrintLine(0, 0, "BME280 ERROR");
                Oled_PrintLine(0, 1, "Check wiring");
                Oled_PrintLine(0, 2, "Addr: 0x76");
                Oled_PrintLine(0, 3, "Press Btn to retry");

                Uart_SendString("[CRITICAL] STATE_ERROR: BME280 connection lost or failed! Check SDA/SCL. Press USER button to retry.\r\n");

                while (1) {
                    if (button_flag) {
                        button_flag = 0;
                        Uart_SendString("[SYS] Retry button pressed. Restarting initialization...\r\n");
                        state = STATE_INIT;
                        break;
                    }
                }
                break;

            default:
                state = STATE_IDLE;
                break;
        }
    }
}