#include "drivers/rcc.h"

void RCC_AHB1_Enable(RCC_AHB1_t peripheral) {
    RCC_AHB1ENR |= peripheral;
    (void)RCC_AHB1ENR;
}

void RCC_APB1_Enable(RCC_APB1_t peripheral) {
    RCC_APB1ENR |= peripheral;
    (void)RCC_APB1ENR;
}