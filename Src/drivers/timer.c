#include "drivers/timer.h"
#include "drivers/rcc.h"

volatile uint8_t timer_flag = 0;
volatile int hrs = 0;
volatile int mins = 0;
volatile int secs = 0;

void Timer7_Interrupt_Init(void)
{
    RCC_APB1_Enable(RCC_TIM7);

    /* 2. Configure counting frequency */
    /* Input 84 MHz / 42000 = 2000 Hz*/
    TIM7_PSC = 41999U; 

    TIM7_ARR = 1999U;  

    TIM7_DIER |= (1U << 0); /* UIE bit */

    NVIC_ISER1 |= (1U << 23);

    TIM7_CR1 |= (1U << 0); /* CEN bit */
}

void TIM7_IRQHandler(void)
{
    if (TIM7_SR & (1U << 0)) 
    {
        TIM7_SR &= ~(1U << 0); 

        secs++;
        if (secs >= 60) 
        { 
            secs = 0; 
            mins++; 
            if (mins >= 60) 
            { 
                mins = 0; 
                hrs++; 
                if (hrs >= 24) hrs = 0; 
            } 
        }
        timer_flag = 1; 
    }
}