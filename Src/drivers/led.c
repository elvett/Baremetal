#include "drivers/led.h"
#include "drivers/gpio.h"

void Led_OFF (LEDS led){
    GPIO_WritePin(GPIOD, led, 0);
}
void Led_On (LEDS led){
    GPIO_WritePin(GPIOD, led, 1);
}
void delay(volatile uint32_t ms) {
    while (ms--)
        for (volatile uint32_t i = 0; i < 1000; i++);
}
void Led_Blink (LEDS led){
    Led_On(led);
    delay(500);
    Led_OFF(led);
    delay(500);
}