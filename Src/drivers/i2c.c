#include "drivers/i2c.h"
#include "drivers/gpio.h"
#include "drivers/rcc.h"

void I2C1_Init(void)
{
    RCC_AHB1_Enable(RCC_GPIOB); 
    RCC_APB1_Enable(RCC_I2C1); 

    GPIO_Config_t cfg = {
        .mode      = GPIO_MODE_ALT,
        .otype     = GPIO_OTYPE_OD,
        .pull      = GPIO_PULL_UP,
        .speed     = GPIO_SPEED_HIGH,
        .alternate = 4U,            
    };

    cfg.pin = 6U;                    /* PB6 = SCL */
    GPIO_Init(GPIOB, &cfg);

    cfg.pin = 7U;                    /* PB7 = SDA */
    GPIO_Init(GPIOB, &cfg);

    I2C1->CR1 |= (1U << 15);
    I2C1->CR1 &= ~(1U << 15);

    I2C1->CR1  &= ~(1U << 0);  /* PE = 0 */

    I2C1->CR2   = 42U;         /* APB1 = 42 MHz */
    I2C1->CCR   = 210U;        /* 100 kHz       */
    I2C1->TRISE = 43U;         /* max rise time */

    I2C1->CR1  |= (1U << 0);   /* PE = 1 */
}

void I2C1_Start(void){
    I2C1->CR1 |= (1U << 8);
    while(!(I2C1->SR1 & (1U << 0)));
}

void I2C1_Stop(void){
    while(!(I2C1->SR1 & (1U << 2)));
    I2C1->CR1 |= (1U << 9);
}

void I2C1_Write(uint8_t data){
    while (!(I2C1->SR1 & (1U << 7)));
    I2C1->DR = data;
}

void I2C1_Addres(uint8_t addr){
    I2C1->DR = (addr << 1);
    while (!(I2C1->SR1 & (1U << 1)));  
    (void)I2C1->SR2;  
}