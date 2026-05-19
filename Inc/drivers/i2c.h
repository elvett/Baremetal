#ifndef I2C_H
#define I2C_H
#include <stdint.h>

#define I2C1_BASE  0x40005400UL

typedef struct {
    volatile uint32_t CR1;    // 0x00
    volatile uint32_t CR2;    // 0x04
    volatile uint32_t OAR1;   // 0x08
    volatile uint32_t OAR2;   // 0x0C
    volatile uint32_t DR;     // 0x10
    volatile uint32_t SR1;    // 0x14
    volatile uint32_t SR2;    // 0x18
    volatile uint32_t CCR;    // 0x1C
    volatile uint32_t TRISE;  // 0x20
    volatile uint32_t FLTR;   // 0x24
} I2C_t;

#define I2C1  ((I2C_t *) I2C1_BASE)

void I2C1_Init(void);

void I2C1_Start(void);
void I2C1_Stop(void);
void I2C1_Addres(uint8_t addr);
void I2C1_Write(uint8_t data);



#endif