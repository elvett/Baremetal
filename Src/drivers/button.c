#include "drivers/button.h"
#include "drivers/gpio.h"
#include "rcc.h"

volatile uint8_t button_flag = 0;

void Button_Init(void)
{
    RCC_AHB1_Enable(RCC_GPIOA);

    /* 2. PA0 as input, no pull
     *    USER button on F407-Discovery is externally pulled to GND,
     *    press gives HIGH on the line */
    GPIO_Config_t btn_cfg = {
        .mode  = GPIO_MODE_INPUT,
        .pull  = GPIO_NO_PULL,
        .pin   = 0,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_LOW,
    };
    GPIO_Init(GPIOA, &btn_cfg);

    /* 3. Enable SYSCFG clock (bit 14 of APB2ENR) */
    RCC_APB2ENR |= (1U << 14);

    /* 4. Route EXTI0 to PA (bits [3:0] = 0000 in EXTICR1) */
    SYSCFG_EXTICR1 &= ~(0xFU << 0);

    /* 5. Unmask line 0, rising edge trigger
     *    (PA0 goes HIGH when button is pressed) */
    EXTI_IMR  |= (1U << 0);
    EXTI_RTSR |= (1U << 0);

    /* 6. Enable EXTI0_IRQn (IRQ6) in NVIC ISER0 */
    NVIC_ISER0 |= (1U << 6);
}

void Enter_Sleep_Mode(void)
{
    /* SLEEPDEEP = 0 -> plain Sleep mode (not STOP):
     *   - CPU halted
     *   - All peripherals keep running: TIM7, UART, I2C, EXTI
     *   - Time counter keeps ticking in TIM7 IRQ
     *   - Wakes on any enabled IRQ (EXTI0, TIM7, UART...) */
    SCB_SCR &= ~(1U << 2);

    __asm volatile ("wfi");
    /* execution resumes here after any IRQ */
}

void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & (1U << 0)) {
        EXTI_PR = (1U << 0);   /* clear pending flag by writing 1 */
        button_flag = 1;
    }
}