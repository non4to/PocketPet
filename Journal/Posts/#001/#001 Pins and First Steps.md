# 001 Pins and First Steps
[2026-11-07]

 **Wiki**: https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/

 **ESP32-C3 info**: https://documentation.espressif.com/esp32-c3_technical_reference_manual_en.pdf

![alt text](image.png)

![alt text](image-1.png)

| XIAO Pin | Function | Chip Pin | Alternate Functions | Description |
| :--- | :--- | :--- | :--- | :--- |
| **5V** | VBUS | - | - | Power Input/Output |
| **GND** | - | - | - | Ground |
| **3V3** | 3V3_OUT | - | - | Power Output |
| **D0** | Analog | GPIO2 | ADC1_CH2 | GPIO, ADC |
| **D1** | Analog | GPIO3 | ADC1_CH3 | GPIO, ADC |
| **D2** | Analog | GPIO4 | ADC1_CH4, FSPIHD, MTMS | GPIO, ADC |
| **D3** | Analog | GPIO5 | ADC2_CH0, FSPIWP, MTDI | GPIO, ADC |
| **D4** | SDA | GPIO6 | FSPICLK, MTCK | GPIO, I2C Data |
| **D5** | SCL | GPIO7 | FSPID, MTDO | GPIO, I2C Clock |
| **D6** | TX | GPIO21 | U0TXD | GPIO, UART Transmit |
| **D7** | RX | GPIO20 | U0RXD | GPIO, UART Receive |
| **D8** | SCK | GPIO8 | - | GPIO, SPI Clock |
| **D9** | MISO | GPIO9 | - | GPIO, SPI Data |
| **D10** | MOSI | GPIO10 | FSPICS0 | GPIO, SPI Data |
| - | MTDO | GPIO7 | - | JTAG |
| - | MTDI | GPIO5 | - | JTAG, ADC |
| - | MTCK | GPIO6 | - | JTAG, ADC |
| - | MTMS | GPIO4 | - | JTAG, ADC |
| - | Reset | CHIP_EN | - | EN |
| - | Boot | GPIO9 | - | Enter Boot Mode |
| - | U.FL-R-SMT1 | LNA_IN | - | UFL antenna |
| - | Light | VCC_3V3 | - | CHG-LED |

## Strapping pins
- Pins that are used to control the chip while it is booting or reseting. After the reset is released, these pins work as normal pins.
- The values of these pins determine the boot mode.
- GPIO2 / GPIO8 / GPIO9 (Internal Pull-up)

## Creating first project
- Installed EXPRESSIF-IDF through their website: https://dl.espressif.com/dl/eim/
- Installed EXPRESSIF extension to vscode and created first project: Hello World. (Can't light LEDs now 'cause I left all my components in the lab...)
- The structure created has a main folder with the program inside written in C.
- It uses CMakeLists: Configurations about how to build the project
- It has a python script to automate testing.

### Compiling first project.
- CTRL + SHIFT + P -> ESP-IDF Build Your Project
![alt text](image-2.png)

- Building is the process of transforming the project into archives that are executable by the microcontroller.
- My computer has a different architeture than ESP32-C3. For this reason, I can't just use my computer's compiler to compile the program. The instructions are different! 
    - **ESP32-C3:** RISC-V 
    - **My Computer:** x86_64
- The function 'void app_main(void)' is called after start-up procedures. This function is the entry one of the application.
    - ESP32 is turned on -> Bootloader -> app_main()
- CTRL + SHIFT + P -> ESP-IDF Flash Your Project
- CTRL + SHIFT + P -> ESP-IDF Monitor Device
- Success! The program is being executed in a loop!

```
Hello world!
This is esp32c3 chip with 1 CPU core(s), WiFi/BLE, silicon revision v0.4, 2MB external flash
Minimum free heap size: 339388 bytes
Restarting in 10 seconds...
Restarting in 9 seconds...
Restarting in 8 seconds...
Restarting in 7 seconds...
Restarting in 6 seconds...
Restarting in 5 seconds...
Restarting in 4 seconds...
Restarting in 3 seconds...
Restarting in 2 seconds...
Restarting in 1 seconds...
Restarting in 0 seconds...
```

- 2MB of Flash? Shouldn't be 4MB?
    - CTRL + SHIFT + P -> ESP-IDF: SDK Configuration Editor (Menuconfig)
    - Serial flasher config -> Flash size -> Set to 4mb
    - Build, and flash again.
    - Success! Hello world worked!

#### Memories

- ROM (Read-Only Memory)
- PROM (Programmable Read-Only Memory)
- EPROM (Erasable Programmable Read-Only Memory)
- EEPROM (Electrically Erasable Programmable Read-Only Memory)
- Flash 
    - Used to save persistent data, like configurations, histories or states.
- RAM (Random Access Memory)
- SRAM (Static Random Access Memory)
    - Used to save things that are being used during executions, like variables, current state, buffers and etc.
- DRAM (Dynamic Random Access Memory)

