#include "drivers/gpio.h"
#include "drivers/rcc.h"
#include "drivers/uart.h"
#include "drivers/timer.h"
#include "system.h"

void Uart_Init(void){
    RCC_AHB1_Enable(RCC_GPIOA);
    RCC_APB1_Enable(RCC_USART2);
    GPIO_Config_t cfg = {
        .mode      = GPIO_MODE_ALT,
        .otype     = GPIO_OTYPE_PP,
        .pull      = GPIO_PULL_UP,
        .speed     = GPIO_SPEED_HIGH,
        .alternate = 7U,
    };
    cfg.pin = 2U;                    /* PA2 = TX */
    GPIO_Init(GPIOA, &cfg);
    cfg.pin = 3U;                    /* PA3 = RX */
    GPIO_Init(GPIOA, &cfg);

    USART2->BRR = USART2_BRR_115200;
    USART2->CR1 |= (USART_CR1_UE | USART_CR1_TE | USART_CR1_RE);
}

void Uart_SendChar(uint8_t ch)
{
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = (uint32_t)ch;
}

uint8_t Uart_ReceiveChar(void)
{
    while (!(USART2->SR & USART_SR_RXNE));
    return (uint8_t)(USART2->DR & 0xFFU);
}


void Uart_SendString(const char *str)
{
    while (str && *str)
    {
        Uart_SendChar((uint8_t)*str);
        str++;
    }
}


void Uart_SendBytes(const uint8_t *data, uint32_t size)
{
    for (uint32_t i = 0; i < size; i++)
    {
        Uart_SendChar(data[i]);
    }
}

char* UART_ReadString(char *buffer, uint32_t max_len)
{
    uint32_t i = 0;
    while (i < (max_len - 1))
    {
        char c = (char)Uart_ReceiveChar();
        if (c == '\r' || c == '\n')
        {
            Uart_SendChar('\r');
            Uart_SendChar('\n');
            break;
        }
        Uart_SendChar((uint8_t)c);
        buffer[i] = c;
        i++;
    }
    buffer[i] = '\0';
    return buffer;
}

void UART_ParseAndSetTime(const char *buf)
{
    if (buf[0]=='T' && buf[1]=='I' && buf[2]=='M' && buf[3]=='E' && buf[4]==':') {
        int h = (buf[5]  - '0') * 10 + (buf[6]  - '0');
        int m = (buf[8]  - '0') * 10 + (buf[9]  - '0');
        int s = (buf[11] - '0') * 10 + (buf[12] - '0');

        if (h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60) {
            IRQ_Disable();
            hrs  = h;
            mins = m;
            secs = s;
            IRQ_Enable();
        }
    }
}