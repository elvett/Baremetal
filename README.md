**Baremetal Meteostation — STM32F407**  
Bare-metal weather station built on the **STM32F407VGT6** microcontroller (STM32F407-Discovery board).  
   
 No HAL libraries or RTOS — direct register-level peripheral control using pure C.  
**Features**  
- Temperature, atmospheric pressure and humidity measurement (BME280 sensor via I2C1)  
- Real-time data display on SSD1306 OLED (128×64, I2C)  
- Internal clock synchronization over UART via TIME:HH:MM:SS command  
- Sensor data streaming to PC over UART: [DATA] HH:MM:SS | T | P | H  
- Automatic CSV logging via Python script  
- Sleep mode with wake-up via USER button (PA0)  
- BME280 init error handling with retry on button press  
**Repository Structure**  
Baremetal/  
 ├── Inc/  
 │   ├── drivers/  
 │   │   ├── bme280.h       # BME280 sensor driver  
 │   │   ├── button.h       # Button / EXTI0 / Sleep mode  
 │   │   ├── gpio.h         # GPIO configuration  
 │   │   ├── i2c.h          # I2C1 bus driver  
 │   │   ├── rcc.h          # Clock enable (AHB1/APB1)  
 │   │   ├── ssd1306.h      # OLED display driver  
 │   │   ├── timer.h        # TIM7 / software clock  
 │   │   └── uart.h         # USART2 driver + time parser  
 │   └── system.h           # PLL init, SysTick, IRQ helpers  
 ├── Src/  
 │   ├── drivers/  
 │   │   ├── bme280.c  
 │   │   ├── button.c  
 │   │   ├── gpio.c  
 │   │   ├── i2c.c  
 │   │   ├── rcc.c  
 │   │   ├── ssd1306.c  
 │   │   ├── timer.c  
 │   │   └── uart.c  
 │   ├── main.c             # FSM: INIT / IDLE / READ / DISPLAY / SLEEP / ERROR  
 │   └── system.c           # SystemInit, delay_ms  
 ├── script/  
 │   └── logger.py          # UART time sync + CSV data logger  
 ├── startup_stm32f407xx.s  # Startup file  
 ├── STM32F407XX_FLASH.ld   # Linker script  
 ├── Makefile  
 └── STM32Make.make  
   
**Hardware Connections**  
| | | |  
|-|-|-|  
| **STM32 Pin** | **Peripheral** | **Function** |   
| PB6 | BME280 / SSD1306 | I2C1 SCL |   
| PB7 | BME280 / SSD1306 | I2C1 SDA |   
| PA2 | USB-UART (TX) | USART2 TX |   
| PA3 | USB-UART (RX) | USART2 RX |   
| PA0 | USER Button | EXTI0 |   
   
- BME280 address: 0x76 (SDO → GND)  
- SSD1306 address: 0x3C  
- UART: 115200 baud, 8N1  
**Build & Flash**  
**Requirements**  
- [ARM GCC (arm-none-eabi-gcc)](https://developer.arm.com/downloads/-/gnu-rm "https://developer.arm.com/downloads/-/gnu-rm")  
**Usage**  
**Time Sync & Data Logging (Python)**  
pip install pyserial  
 sudo python script/logger.py  
   
The script automatically:  
1. Opens /dev/ttyUSB0 at 115200 baud  
2. Sends TIME:HH:MM:SS sync command using the current PC time  
3. Prints all incoming STM32 messages to the console  
4. Saves measurements to log.csv  
**CSV Format**  
pc_timestamp,device_time,temp_c,pressure_hpa,humidity_pct  
 2026-06-13 04:00:00,04:00:00,24.5,1014,48  
   
**Button Control**  
- **Single press** — enter Sleep mode (display off, clock keeps running)  
- **Second press** — wake up and resume normal operation  
**UART Message Prefixes**  
| | |  
|-|-|  
| **Prefix** | **Description** |   
| [SYS] | System events (boot, sleep, wakeup) |   
| [DATA] | Measurement results |   
| [CRITICAL] | Sensor error |   
   
**FSM — Finite State Machine**  
STATE_INIT → STATE_IDLE ⇄ STATE_READ_SENSOR → STATE_DISPLAY → STATE_IDLE  
                 ↓  
            STATE_SLEEP ←→ (button press)  
                 ↓  
            STATE_ERROR ←→ (button press — retry init)  
   
