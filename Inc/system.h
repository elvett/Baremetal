#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>

#define RCC_BASE    0x40023800UL
#define FLASH_BASE  0x40023C00UL
#define PWR_BASE    0x40007000UL

#define RCC_CR        (*(volatile uint32_t *)(RCC_BASE  + 0x00))
#define RCC_PLLCFGR   (*(volatile uint32_t *)(RCC_BASE  + 0x04))
#define RCC_CFGR      (*(volatile uint32_t *)(RCC_BASE  + 0x08))
#define RCC_APB1ENR   (*(volatile uint32_t *)(RCC_BASE  + 0x40))
#define FLASH_ACR     (*(volatile uint32_t *)(FLASH_BASE + 0x00))
#define PWR_CR        (*(volatile uint32_t *)(PWR_BASE  + 0x00))

void SystemInit(void);

#endif