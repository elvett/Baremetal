#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

#define GPIOA_BASE  (0x40020000U)
#define GPIOB_BASE  (0x40020000U + 0x0400U)
#define GPIOD_BASE  (0x40020000U + 0x0C00U)

typedef enum {
    GPIO_MODE_INPUT  = 0x00U,
    GPIO_MODE_OUTPUT = 0x01U,
    GPIO_MODE_ALT    = 0x02U,
    GPIO_MODE_ANALOG = 0x03U,
} GPIO_Mode_t;

typedef enum {
    GPIO_SPEED_LOW    = 0,
    GPIO_SPEED_MEDIUM = 1,
    GPIO_SPEED_FAST   = 2,
    GPIO_SPEED_HIGH   = 3,
} GPIO_Speed_t;

typedef enum {
    GPIO_OTYPE_PP = 0,
    GPIO_OTYPE_OD = 1,
} GPIO_OType_t;

typedef enum {
    GPIO_NO_PULL   = 0,
    GPIO_PULL_UP   = 1,
    GPIO_PULL_DOWN = 2,
} GPIO_Pull_t;

typedef struct {
    GPIO_Mode_t  mode;
    GPIO_OType_t otype;
    GPIO_Pull_t  pull;
    GPIO_Speed_t speed;
    uint8_t      pin;
    uint8_t      alternate;
} GPIO_Config_t;

typedef struct {
    volatile uint32_t MODER;    /* 0x00 */
    volatile uint32_t OTYPER;   /* 0x04 */
    volatile uint32_t OSPEEDR;  /* 0x08 */
    volatile uint32_t PUPDR;    /* 0x0C */
    volatile uint32_t IDR;      /* 0x10 */
    volatile uint32_t ODR;      /* 0x14 */
    volatile uint32_t BSRR;     /* 0x18 */
    volatile uint32_t LCKR;     /* 0x1C */
    volatile uint32_t AFR[2];   /* 0x20 */
} GPIO_t;

#define GPIOA  ((GPIO_t *) GPIOA_BASE)
#define GPIOB  ((GPIO_t *) GPIOB_BASE)
#define GPIOC  ((GPIO_t *) GPIOC_BASE)
#define GPIOD  ((GPIO_t *) GPIOD_BASE)
#define GPIOE  ((GPIO_t *) GPIOE_BASE)

void GPIO_Init(GPIO_t *port, GPIO_Config_t *config);
void GPIO_WritePin(GPIO_t *port, uint8_t pin, uint8_t state);

#endif