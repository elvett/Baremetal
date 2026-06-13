#ifndef BUTTON_H
#define BUTTON_H
#include <stdint.h>

/* SYSCFG — EXTI port mapping */
#define SYSCFG_BASE         0x40013800UL
#define SYSCFG_EXTICR1      (*(volatile uint32_t *)(SYSCFG_BASE + 0x08U))

/* EXTI */
#define EXTI_BASE           0x40013C00UL
#define EXTI_IMR            (*(volatile uint32_t *)(EXTI_BASE + 0x00U))
#define EXTI_RTSR           (*(volatile uint32_t *)(EXTI_BASE + 0x08U))
#define EXTI_PR             (*(volatile uint32_t *)(EXTI_BASE + 0x14U))

/* PWR — STOP mode control */
#define PWR_BASE            0x40007000UL
#define PWR_CR              (*(volatile uint32_t *)(PWR_BASE  + 0x00U))

/* SCB — SLEEPDEEP bit */
#define SCB_SCR             (*(volatile uint32_t *)(0xE000ED10UL))

/* NVIC — EXTI0 is IRQ6, lives in ISER0 bit 6 */
#define NVIC_ISER0          (*(volatile uint32_t *)(0xE000E100UL))

/* RCC APB2 — SYSCFG clock enable */
#define RCC_APB2ENR         (*(volatile uint32_t *)(0x40023800UL + 0x44U))

extern volatile uint8_t button_flag;

void Button_Init(void);
void Enter_Sleep_Mode(void);

#endif