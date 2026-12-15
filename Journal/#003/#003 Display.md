# 003 Display
[2026-11-30]

The main goal in this part is to put something animated in the display. For this task I bought the [] but I also have a [] available. It'll be nice to see if the code works on different displays. It'll be interesting! I hope to get a grasp on how SPI communication works and also make the ST7789 display show something. 

## Introduction - Hardware Investigation

So, the display uses the SPI communication. The place where I bought (AliExpress) wasn't that clear with which driver the display used. But after research I found [this](https://www.lcdwiki.com/1.44inch_SPI_Module_ST7735S_SKU:MSP1443) and I'll be using it as reference here. So, it is a ST7735S display and we're using ESP32-C3. Oh yes, of course. And the display:

<div style="flex: 1; text-align: center;">
    <a href="display-pic.jpg" target="_blank"> 
        <img src="display-pic.jpg" 
                alt="new-display" 
                style="width:30%; max-width: 300px; height: auto; border-radius: 8px; cursor: zoom-in;">
    </a> 
</div>

<!-- ![1.44inch_SPI_Module_ST7735S_SKU:MSP1443](display-pic.jpg) -->

So we can see the following pins:
- LED: Controls the back light. It's possible to dimmer it, we'll talk about it later.
- SCK: SPI's clock! 
- SDA: Equivalent of the MOSI pin of the SPI protocol. This is the data line.
- A0: Selects Data/Command
- RESET: Resets the display
- CS: Chip Select. Activates the display to receive data.
- GND: Ground
- VCC: Vcc

## SPI - Serial Peripheral Interface

SPI is a communication protocol used to make our display shows what we want. SPI is known as a fast protocol because, different from others, it doesn't check if data was transferred correctly, that is, it doesn't have the "hand-shakes" the other commonly have (you'd have to implement something). Another thing is that SPI uses the MASTER-SLAVE concept: One device is responsible to "make the decisions" and the other just obeys. In this case, for example, the MASTER device is responsible for the clock that controls the data transference between MASTER and SLAVE. It's the existence of this clock that makes SPI a synchronous protocol, since transference occurs only when the clock dictates and it the same for all devices involved (you have to define the clock border where this happens).

Common pins for this protocol are as it follows:
- MOSI: MASTER OUT SLAVE IN -> Data leaves the master and goes to slave.
- MISO: MASTER IN SLAVE ON -> Data leaves the slave and goes to master.
- CS: Chip select -> This is used to select which device will be using the data lines.

So during SPI's communication what generally happens is every clock step the MASTER sends data through MOSI and the SLAVE send data through MISO, both at the same time. The pins CS is used to activate the device that is supposed to receive the data. This means that we can have multiple devices using this protocol with the same microcontroler. A simple solution would be assigning a pin from the ESP32 for each device that we are going to use and through code activate the pin of the device we are to communicate. It is important to note that SPI doesn't check data. If the wrong CS is activated, that devide will have to deal with the wrong data sent through the MOSI port!

## Pins Configuration

We can finally dirty our hands with some electronics. First we assign a ESP32 pin to each display pin. We just avoid the strapping pins for now (GPIO2, GPIO8 e GPIO9), since they do stuff that has to do with the ESP32 initialization.

| Display Pin | GPIO |
| --- | --- |
| LED   | 3V3 |
| SCK   | GPIO 6 |
| SDA   | GPIO 7 |
| A0    | GPIO 4 |
| RESET | GPIO 5 |
| CS    | GPIO 10 |
| GND   | GND |
| VCC   | 3V3 |

## Fist steps

First, we created a new project for our display using the good old hello_world as template. We then build it, flash it and confirm that things are working as it should. Then, we connect the display. With this, we expect to see a white screen. Since the LED pin is directely connected to 3V3 pin of the ESP32.

<div style="flex: 1; text-align: center;">
    <a href="display-first-steps.jpeg" target="_blank"> 
        <img src="display-first-steps.jpeg" 
                alt="new-display" 
                style="width:30%; max-width: 300px; height: auto; border-radius: 8px; cursor: zoom-in;">
    </a> 
</div>

Success! Now we can start thinking on what we need to do based on the SPI section:

- Set-up a clock to sync the data transfer in the SLK pin.
- Set the CS pin to activate the display to receive data.
- Use the MOSI (SDA) pin to transfer data.

Reading the datasheet, we can see how to use the A0 pin. It defines how the data in the MOSI (SDA) pin should be interpreted: Either as commands (LOW) or data (HIGH) itself.


