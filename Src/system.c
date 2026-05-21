#include "system.h"

#define RCC_BASE    0x40023800UL
#define FLASH_BASE  0x40023C00UL
#define PWR_BASE    0x40007000UL

#define RCC_CR        (*(volatile uint32_t *)(RCC_BASE  + 0x00))
#define RCC_PLLCFGR   (*(volatile uint32_t *)(RCC_BASE  + 0x04))
#define RCC_CFGR      (*(volatile uint32_t *)(RCC_BASE  + 0x08))
#define RCC_APB1ENR   (*(volatile uint32_t *)(RCC_BASE  + 0x40))
#define FLASH_ACR     (*(volatile uint32_t *)(FLASH_BASE + 0x00))
#define PWR_CR        (*(volatile uint32_t *)(PWR_BASE  + 0x00))

void SystemInit(void)
{
    /* 1. Flash latency — до підняття частоти */
    FLASH_ACR = (1 << 8)  |   /* prefetch enable      */
                (1 << 9)  |   /* instruction cache     */
                (1 << 10) |   /* data cache            */
                5U;           /* 5 wait states         */

    /* 2. PWR — увімкнути тактування і виставити Scale 1 */
    RCC_APB1ENR |= (1U << 28);         /* PWREN                */
    PWR_CR      |= (3U << 14);         /* VOS = Scale 1        */

    /* 3. HSI вже увімкнений після reset — чекаємо готовності */
    while (!(RCC_CR & (1U << 1))) {}   /* HSIRDY               */

    /* 4. PLLCFGR: M=8, N=168, P=2, source=HSI, Q=7 */
    RCC_PLLCFGR = (8U   <<  0) |   /* PLLM = 8             */
                  (168U <<  6) |   /* PLLN = 168           */
                  (0U   << 16) |   /* PLLP = 2 (00)        */
                  (0U   << 22) |   /* PLLSRC = HSI         */
                  (7U   << 24);    /* PLLQ = 7 (USB 48MHz) */

    /* 5. Увімкнути PLL і чекати готовності */
    RCC_CR |= (1U << 24);              /* PLLON                */
    while (!(RCC_CR & (1U << 25))) {}  /* PLLRDY               */

    /* 6. APB prescalers: AHB /1, APB1 /4, APB2 /2 */
    RCC_CFGR = (0U << 4)  |   /* HPRE  = /1  → 168 MHz */
               (5U << 10) |   /* PPRE1 = /4  →  42 MHz */
               (4U << 13);    /* PPRE2 = /2  →  84 MHz */

    /* 7. Перемкнути SYSCLK на PLL */
    RCC_CFGR |= (2U << 0);            /* SW = PLL             */
    while ((RCC_CFGR & (3U << 2)) != (2U << 2)) {}  /* SWS = PLL */
}


void delay_ms(uint32_t ms)
{
    if (ms == 0) return;

    SysTick->LOAD = 168000U - 1U;
    SysTick->VAL  = 0U;
    
    SysTick->CTRL = SYS_TICK_CLKSOURCE | SYS_TICK_ENABLE;

    for (uint32_t i = 0; i < ms; i++)
    {
        while (!(SysTick->CTRL & SYS_TICK_COUNTFLAG));
    }

    SysTick->CTRL = 0U;
}