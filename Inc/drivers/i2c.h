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

/* --- CR1 --- */
#define I2C_CR1_PE       (1U << 0)   // Peripheral Enable 
#define I2C_CR1_START    (1U << 8)   // Start Generation 
#define I2C_CR1_STOP     (1U << 9)   // Stop Generation 
#define I2C_CR1_ACK      (1U << 10)  // Acknowledge Enable 
#define I2C_CR1_SWRST    (1U << 15)  // Software Reset 

/* --- SR1 --- */
#define I2C_SR1_SB       (1U << 0)   // Start Bit 
#define I2C_SR1_ADDR     (1U << 1)   // Address sent 
#define I2C_SR1_BTF      (1U << 2)   // Byte Transfer Finished 
#define I2C_SR1_RXNE     (1U << 6)   // Receive register not empty 
#define I2C_SR1_TXE      (1U << 7)   // Data register empty 
#define I2C_SR1_AF       (1U << 10)  // Acknowledge Failure (Добавлено для защиты от зависания)

void    I2C_Init(void);
void    I2C_Start(void);
void    I2C_Stop(void);
uint8_t I2C_Addres(uint8_t addr);
void    I2C_Write(uint8_t data);
uint8_t I2C_Read_Ack(void);
uint8_t I2C_Read_Nack(void);

#endif /* I2C_H */