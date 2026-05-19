#include "drivers/i2c.h"
#include "drivers/gpio.h"
#include "drivers/rcc.h"

void I2C1_GpioInit(void)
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
}