#include "drivers/gpio.h"

void GPIO_Init(GPIO_t *port, GPIO_Config_t *config)
{
    uint32_t pin = (uint32_t)config->pin;

    /* MODER — FIX(bug): явний каст до uint32_t перед зсувом, захист від UB */
    port->MODER &= ~(0x3UL << (pin * 2U));
    port->MODER |=  ((uint32_t)config->mode << (pin * 2U));

    /* OTYPER */
    port->OTYPER &= ~(1UL << pin);
    port->OTYPER |=  ((uint32_t)config->otype << pin);

    /* OSPEEDR */
    port->OSPEEDR &= ~(0x3UL << (pin * 2U));
    port->OSPEEDR |=  ((uint32_t)config->speed << (pin * 2U));

    /* PUPDR */
    port->PUPDR &= ~(0x3UL << (pin * 2U));
    port->PUPDR |=  ((uint32_t)config->pull << (pin * 2U));

    /* AFR */
    if (config->mode == GPIO_MODE_ALT) {
        uint32_t reg = pin / 8U;
        uint32_t pos = (pin % 8U) * 4U;
        port->AFR[reg] &= ~(0xFUL << pos);
        port->AFR[reg] |=  ((uint32_t)config->alternate << pos);
    }
}

void GPIO_WritePin(GPIO_t *port, uint8_t pin, uint8_t state)
{
    if (state != 0U) {
        port->BSRR = (1UL << pin);
    } else {
        port->BSRR = (1UL << (pin + 16U));
    }
}