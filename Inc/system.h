#ifndef SYSTEM_H
#define SYSTEM_H
#include <stdint.h>
#define SYS_TICK_BASE         0xE000E010UL
#define RCC_BASE    0x40023800UL
#define FLASH_BASE  0x40023C00UL
#define PWR_BASE    0x40007000UL
#define RCC_CR        (*(volatile uint32_t *)(RCC_BASE  + 0x00))
#define RCC_PLLCFGR   (*(volatile uint32_t *)(RCC_BASE  + 0x04))
#define RCC_CFGR      (*(volatile uint32_t *)(RCC_BASE  + 0x08))
#define FLASH_ACR     (*(volatile uint32_t *)(FLASH_BASE + 0x00))
#define PWR_CR        (*(volatile uint32_t *)(PWR_BASE  + 0x00))
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Type;
#define SysTick             ((SysTick_Type *)SYS_TICK_BASE)
#define SYS_TICK_ENABLE     (1U << 0)
#define SYS_TICK_CLKSOURCE  (1U << 2)
#define SYS_TICK_COUNTFLAG  (1U << 16)

void SystemInit(void);
void delay_ms(uint32_t ms);

static inline void IRQ_Disable(void)
{
    __asm volatile ("cpsid i" : : : "memory");
}

static inline void IRQ_Enable(void)
{
    __asm volatile ("cpsie i" : : : "memory");
}

#endif