#include "drivers/gpio.h"
#include "drivers/rcc.h"
#include "drivers/uart.h"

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

uint8_t Uart_ReceiveChar(void)
{
    while (!(USART2->SR & USART_SR_RXNE));
    return (uint8_t)(USART2->DR & 0xFFU);
}