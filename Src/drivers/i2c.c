#include "drivers/i2c.h"
#include "drivers/gpio.h"
#include "drivers/rcc.h"
#include "system.h"


void I2C_Init(void)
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


    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

  
    I2C1->CR1 &= ~I2C_CR1_PE;

    I2C1->CR2   = 42U;         /* APB1 = 42 MHz */
    I2C1->CCR   = 210U;       /* 100 kHz       */
    I2C1->TRISE = 43U;         /* max rise time */

    I2C1->CR1 |= I2C_CR1_PE;
}

void I2C_Start(void) {
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB));
}

void I2C_Stop(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
    delay_ms(1);
}

void I2C_Write(uint8_t data) {
    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = data;
    while (!(I2C1->SR1 & I2C_SR1_TXE));
}

void I2C_Addres(uint8_t addr) {
    I2C1->DR = addr;                    
    while (!(I2C1->SR1 & I2C_SR1_ADDR)); 
    (void)I2C1->SR2;
}
uint8_t I2C_Read_Ack(void){
    I2C1->CR1 |= I2C_CR1_ACK;
    while (!(I2C1->SR1 & I2C_SR1_RXNE));
    return (uint8_t)I2C1->DR;
}

uint8_t I2C_Read_Nack(void){
    I2C1->CR1 &= ~I2C_CR1_ACK;
    while (!(I2C1->SR1 & I2C_SR1_RXNE));
    return (uint8_t)I2C1->DR;
}