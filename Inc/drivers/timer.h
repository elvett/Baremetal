#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

#define TIM7_BASE       0x40001400UL

#define TIM7_CR1        (*(volatile uint32_t *)(TIM7_BASE + 0x00U))
#define TIM7_DIER       (*(volatile uint32_t *)(TIM7_BASE + 0x0CU))
#define TIM7_SR         (*(volatile uint32_t *)(TIM7_BASE + 0x10U))
#define TIM7_CNT        (*(volatile uint32_t *)(TIM7_BASE + 0x24U))
#define TIM7_PSC        (*(volatile uint32_t *)(TIM7_BASE + 0x28U))
#define TIM7_ARR        (*(volatile uint32_t *)(TIM7_BASE + 0x2CU))


#define NVIC_ISER1      (*(volatile uint32_t *)(0xE000E104UL)) 

void Timer7_Interrupt_Init(void);

extern volatile uint8_t timer_flag;
extern volatile int hrs;
extern volatile int mins;
extern volatile int secs;

#endif