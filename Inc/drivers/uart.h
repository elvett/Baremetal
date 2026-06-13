#ifndef UART_H
#define UART_H
#include <stdint.h>
#define USART2_BASE       0x40004400UL
#define USART2            ((USART_t *)USART2_BASE)
#define USART_SR_TXE      (1UL << 7U)   /* Transmit Data Register Empty   */
#define USART_SR_RXNE     (1UL << 5U)   /* Read Data Register Not Empty  */
#define USART_CR1_UE      (1UL << 13U)  /* USART Enable                         */
#define USART_CR1_TE      (1UL << 3U)   /* Transmitter Enable                   */
#define USART_CR1_RE      (1UL << 2U)   /* Receiver Enable                      */
/* * Baud Rate Register (BRR) Value
 * Calculated for 115200 baud rate @ APB1 clock = 42 MHz
 * 42000000 / 115200 = 364.58 -> rounded to 365 (0x16D)
 */
#define USART2_BRR_115200 0x16DU
typedef struct {
    volatile uint32_t SR;     /* Status register                            */
    volatile uint32_t DR;     /* Data register                              */
    volatile uint32_t BRR;    /* Baud rate register                         */
    volatile uint32_t CR1;    /* Control register 1                         */
    volatile uint32_t CR2;    /* Control register 2                         */
    volatile uint32_t CR3;    /* Control register 3                         */
    volatile uint32_t GTPR;   /* Guard time and prescaler register          */
} USART_t;

void Uart_Init(void);
void Uart_SendString(const char *str);
void Uart_SendChar(uint8_t ch);
void Uart_SendBytes(const uint8_t *data, uint32_t size);
uint8_t Uart_ReceiveChar(void);
char* UART_ReadString(char *buffer, uint32_t max_len);

void UART_ParseAndSetTime(const char *buf);

#endif