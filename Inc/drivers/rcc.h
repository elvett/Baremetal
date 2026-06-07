#ifndef RCC_H
#define RCC_H

#include <stdint.h>

#define RCC_BASE     0x40023800UL

#define RCC_AHB1ENR  (*(volatile uint32_t *)(RCC_BASE + 0x30U))
#define RCC_APB1ENR  (*(volatile uint32_t *)(RCC_BASE + 0x40U))

typedef enum {
    RCC_GPIOA = (1U << 0),
    RCC_GPIOB = (1U << 1),
    RCC_GPIOC = (1U << 2),
    RCC_GPIOD = (1U << 3),
    RCC_GPIOE = (1U << 4),
    RCC_GPIOF = (1U << 5),
    RCC_GPIOG = (1U << 6),
    RCC_GPIOH = (1U << 7),
} RCC_AHB1_t;

typedef enum {
    RCC_TIM7   = (1U << 5),
    RCC_USART2 = (1U << 17),
    RCC_I2C1 = (1U << 21),
    RCC_I2C2 = (1U << 22),
    RCC_I2C3 = (1U << 23),
} RCC_APB1_t;

void RCC_AHB1_Enable(RCC_AHB1_t peripheral);
void RCC_APB1_Enable(RCC_APB1_t peripheral);

#endif