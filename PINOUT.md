# NUCLEO-F410RB pinout

Explains every header pin in `~/Documents/Pdfs/01_Electronics/STM32/pinout.png`.
Abbreviations are explained in [BOARD.md → Glossary](BOARD.md#glossary-of-abbreviations).

## Where this comes from (look here later)

| What you want | Document (file in `~/Documents/Pdfs/01_Electronics/STM32/`) | Where in it |
|---|---|---|
| The picture itself (header layout) | UM1724, `stm32-nucleo64-boards-UserManual.pdf` | **Figure 26** "NUCLEO-F410RB" (p.36) |
| Morpho header CN7/CN10, pin by pin | UM1724 | **Table 33** "ST morpho connector on NUCLEO-F410RB" (p.62) |
| Arduino headers CN5/CN6/CN8/CN9 | UM1724 | **Table 20** "ARDUINO connectors on NUCLEO-F410RB" (p.49) |
| What the board wires to a pin (LED, button, ST-LINK, crystal) | UM1724 | **Table 10** "Solder bridges" (p.25–27), §6.4 LEDs, §6.5 buttons, §6.7 clocks, §6.8 USART |
| Chip pin number, 5 V tolerance, ADC channel, wakeup pin | DS11184, `stm32f410rb.pdf` | **Table 9** "STM32F410x8/B pin definitions" (p.35–39) |
| Which peripheral a pin can be (AF0–AF15) | DS11184 | **Table 10** "Alternate function mapping" (p.41–43) |
| How to program the GPIO registers (MODER, AFR, ...) | RM0401, `stm32f410-…ReferenceManual.pdf` | **Section 6** "General-purpose I/Os (GPIO)" (p.135) |
| Power pins, absolute max ratings, I/O current | DS11184 | Section 6 "Electrical characteristics" |
| BOOT0 / boot modes | RM0401 | Section 2.6 "Boot configuration" (p.43) |

## How to read the picture

- **Blue (Morpho)** = CN7 (left) and CN10 (right): two rows of male pins, 38 pins each. Almost every MCU pin is here. Odd pin numbers are the outer column, even numbers the inner one.
- **Pink (Arduino)** = CN6 + CN8 (left), CN5 + CN9 (right): the female sockets for Arduino Uno shields. **These are not extra pins:** each one is the same wire as a morpho pin next to it (for example D13 = PA5 = CN10 pin 11).
- **PXn** = port X, pin n. `PA5` is pin 5 of GPIO port A. Ports A, B and C have 16 pins each (0–15), port H has PH0 and PH1.
- **D0–D15 / A0–A5** = Arduino names (digital / analog).
- **NC** = Not Connected.

## Things to know before using any pin

1. **Logic level is 3.3 V.** A pin outputs 0 V or 3.3 V. Most inputs survive 5 V ("FT" = five-volt tolerant), **except PA5 and PB1** (type "TC", 3.3 V only), and no pin is 5 V tolerant while used as an analog input (DS11184 Table 9, note 4).
2. **Current is small.** About ±8 mA per pin is comfortable, ±25 mA absolute max, and a total limit for the whole chip (DS11184 §6.2). Drive motors, relays and big LEDs through a transistor or a driver board.
3. **After reset every pin is a floating input**, except the debug pins PA13, PA14, PA15, PB3 and PB4, which start in their JTAG/SWD function (DS11184 Table 10, AF0). To use PA15, PB3 or PB4 as GPIO, set their MODER bits yourself. **Never reconfigure PA13/PA14**: you would lose the ST-LINK connection (fix: hold the reset button while starting OpenOCD with `-c "reset_config srst_only connect_assert_srst"`).
4. **Some pins are already used by the board** (default solder bridges, UM1724 Table 10):

| Pin | Used by | Can you use it? |
|---|---|---|
| PA2, PA3 | USART2 to the ST-LINK virtual COM port (`/dev/ttyACM0`) | Yes for serial to the PC. As GPIO only if you don't need the VCP |
| PA5 | Green LED LD2 | Yes, but the LED will follow the pin |
| PA13, PA14 | SWD to the ST-LINK | **No** |
| PB3 | SWO trace to the ST-LINK (SB15) | Yes, if you don't use SWO |
| PC13 | Blue button B1 (pressed = LOW) | As input |
| PC14, PC15 | 32.768 kHz crystal X2 | **No** (unless you rework solder bridges) |
| PH0, PH1 | HSE input (X3 empty; PH0 may get 8 MHz from ST-LINK MCO) | Better not |
| PC0, PC1 | Also routed to Arduino A5/A4 (SB51/SB56) | Yes |
| PB8, PB9 | Arduino D15/D14 (I2C1). Can be bridged to A5/A4 instead of PC0/PC1 (SB46/SB52) | Yes |

## Power and control pins

| Name | Where | What it is |
|---|---|---|
| **VDD** | CN7-5 | The MCU's 3.3 V supply rail. Measure or tap 3.3 V here; don't feed it unless you power the board without USB |
| **+3V3 / +3.3V** | CN6-4, CN7-16 | 3.3 V output of the board regulator (LD39050, max ~500 mA shared with the board). Use it to power sensors |
| **+5V** | CN6-5, CN7-18 | 5 V rail of the board. Output when powered from USB; can be an input when JP5 is on E5V |
| **U5V** | CN10-8 | 5 V straight from the ST-LINK USB connector |
| **E5V** | CN7-6 | External 5 V input. Move jumper JP5 to E5V to power the board from here instead of USB |
| **VIN** | CN6-8, CN7-24 | 7–12 V input, goes through an on-board regulator to make 5 V (UM1724 §6.3) |
| **GND** | many | Ground (0 V). All GNDs are the same net. Always connect GND between the board and anything you wire to it |
| **AGND** | CN10-32 | Analog ground, same net as GND on this board |
| **AVDD** | CN10-7, CN5-8 (AREF) | Analog supply/reference for the ADC and DAC. Tied to VDD by SB57; can be fed an external reference |
| **IOREF** | CN6-2, CN7-12 | Tells Arduino shields the I/O voltage: 3.3 V |
| **RESET** | CN6-3, CN7-14 | The MCU's NRST pin (chip pin 7). Pull to GND to reset; same as pressing B2 |
| **BOOT0** | CN7-7 | Read at reset. LOW (default) = run your program from flash. HIGH (jumper CN7-5 to CN7-7) = start ST's built-in UART bootloader. Use HIGH to recover a chip you can't reach over SWD |
| **VBAT** | CN7-33 | Backup supply for the RTC and backup registers. Tied to VDD by SB45; cut it to run the RTC from a coin cell |

## Morpho CN7 (left blue header)

Columns: **Pin** = header pin · **Chip** = STM32F410RB LQFP64 pin number (DS11184 Table 9) · **Useful functions** = alternate functions (DS11184 Table 10) and extra functions (ADC, wakeup).

| Pin | Name | Chip | Useful functions | Board notes |
|---|---|---|---|---|
| 1 | **PC10** | 51 | TIM5_CH2, TRACED0 | Free GPIO |
| 2 | **PC11** | 52 | TIM5_CH3, TRACED1 | Free GPIO |
| 3 | **PC12** | 53 | TIM11_CH1, TRACED2 | Free GPIO |
| 4 | **PB11** | 54 | TIM5_CH4, I2C2_SDA, I2S2_CKIN, TRACED3 | Free GPIO. On the F410RB this replaces PD2 found on other Nucleos |
| 5 | **VDD** | — | 3.3 V MCU supply | See power table |
| 6 | **E5V** | — | External 5 V in | See power table |
| 7 | **BOOT0** | 60 | Boot mode select | LOW by default |
| 8 | GND | — | | |
| 9 | NC | — | | |
| 10 | NC | — | | |
| 11 | NC | — | | |
| 12 | **IOREF** | — | 3.3 V reference for shields | |
| 13 | **PA13** | 46 | SWDIO (JTMS) | **ST-LINK debug data. Don't use** |
| 14 | **RESET** | 7 | NRST | Reset |
| 15 | **PA14** | 49 | SWCLK (JTCK) | **ST-LINK debug clock. Don't use** |
| 16 | **+3.3V** | — | 3.3 V out | |
| 17 | **PA15** | 50 | JTDI, SPI1_NSS, I2S1_WS, USART1_TX | Starts as JTAG pin; set MODER to use as GPIO |
| 18 | **+5V** | — | 5 V | |
| 19 | GND | — | | |
| 20 | GND | — | | |
| 21 | **PB7** | 59 | I2C1_SDA, USART1_RX, LPTIM1_IN2 | Free GPIO |
| 22 | GND | — | | |
| 23 | **PC13** | 2 | RTC_TAMP1, RTC_OUT, RTC_TS | **Blue button B1.** Weak pin: max 3 mA, don't drive LEDs from it (DS11184 Table 9 note 2) |
| 24 | **VIN** | — | 7–12 V in | |
| 25 | **PC14** | 3 | OSC32_IN | **32.768 kHz crystal.** Not usable by default |
| 26 | NC | — | | |
| 27 | **PC15** | 4 | OSC32_OUT | **32.768 kHz crystal.** Not usable by default |
| 28 | **PA0** | 14 | TIM5_CH1, USART2_CTS, **ADC1_0**, **WKUP1** | Also Arduino A0. Can wake the chip from Standby |
| 29 | **PH0** | 5 | OSC_IN | HSE clock input. Better not |
| 30 | **PA1** | 15 | TIM5_CH2, USART2_RTS, **ADC1_1** | Also Arduino A1 |
| 31 | **PH1** | 6 | OSC_OUT | HSE clock output. Better not |
| 32 | **PA4** | 20 | SPI1_NSS, I2S1_WS, USART2_CK, **ADC1_4** | Also Arduino A2 |
| 33 | **VBAT** | 1 | RTC backup supply | Tied to VDD |
| 34 | **PB0** | 26 | TIM1_CH2N, SPI5_SCK, **ADC1_8** | Also Arduino A3 |
| 35 | **PC2** | 10 | SPI2_MISO, LPTIM1_IN2, **ADC1_12** | Free GPIO. *Your note: stepper driver ~ENBL* |
| 36 | **PC1** | 9 | LPTIM1_OUT, **ADC1_11**, **WKUP3** | Also Arduino A4. *Your note: ~SLEEP* |
| 37 | **PC3** | 11 | SPI2_MOSI, I2S2_SD, LPTIM1_ETR, **ADC1_13** | Free GPIO |
| 38 | **PC0** | 8 | LPTIM1_IN1, **ADC1_10**, **WKUP2** | Also Arduino A5. *Your note: DIR* |

## Morpho CN10 (right blue header)

| Pin | Name | Chip | Useful functions | Board notes |
|---|---|---|---|---|
| 1 | **PC9** | 40 | MCO_2 (clock out), I2C4_SDA, I2S2_CKIN | Free GPIO |
| 2 | **PC8** | 39 | USART6_CK | Free GPIO |
| 3 | **PB8** | 61 | I2C1_SCL, SPI5_MOSI, LPTIM1_OUT | Also Arduino D15 (SCL) |
| 4 | **PC6** | 37 | USART6_TX, I2C4_SCL, I2S2_MCK, TRACECLK | Free GPIO |
| 5 | **PB9** | 62 | I2C1_SDA, I2C2_SDA, TIM11_CH1, SPI2_NSS | Also Arduino D14 (SDA) |
| 6 | **PC5** | 25 | TIM9_CH2, I2C4_SMBA, **ADC1_15** | Free GPIO |
| 7 | **AVDD** | — | Analog supply / reference | Also Arduino AREF |
| 8 | **U5V** | — | 5 V from USB | |
| 9 | GND | — | | |
| 10 | NC | — | | |
| 11 | **PA5** | 21 | SPI1_SCK, I2S1_CK, **ADC1_5**, **DAC_OUT1** | **Green LED LD2.** Arduino D13. 3.3 V only (not 5 V tolerant) |
| 12 | **PA12** | 45 | USART6_RX, USART1_RTS, TIM1_ETR, SPI5_MISO | Free GPIO |
| 13 | **PA6** | 22 | SPI1_MISO, TIM1_BKIN, **ADC1_6** | Arduino D12 |
| 14 | **PA11** | 44 | USART6_TX, USART1_CTS, TIM1_CH4 | Free GPIO |
| 15 | **PA7** | 23 | SPI1_MOSI, TIM1_CH1N, **ADC1_7** | Arduino D11 |
| 16 | **PB12** | 33 | SPI2_NSS, TIM1_BKIN, TIM5_CH1, I2C2_SMBA | Free GPIO |
| 17 | **PB6** | 58 | I2C1_SCL, USART1_TX, LPTIM1_ETR | Arduino D10 |
| 18 | NC | — | | |
| 19 | **PC7** | 38 | USART6_RX, SPI2_SCK, I2C4_SDA | Arduino D9 |
| 20 | GND | — | | |
| 21 | **PA9** | 42 | USART1_TX, TIM1_CH2 | Arduino D8 |
| 22 | **PB2** | 28 | LPTIM1_OUT, BOOT1 | Free GPIO |
| 23 | **PA8** | 41 | TIM1_CH1, MCO_1 (clock out), I2C4_SCL, USART1_CK | Arduino D7 |
| 24 | **PB1** | 27 | TIM1_CH3N, SPI5_NSS, **ADC1_9** | 3.3 V only (not 5 V tolerant) |
| 25 | **PB10** | 29 | I2C2_SCL, SPI2_SCK, I2C4_SCL, I2S1_MCK | Arduino D6 |
| 26 | **PB15** | 36 | SPI2_MOSI, TIM1_CH3N, I2C4_SCL, RTC_50Hz | Free GPIO |
| 27 | **PB4** | 56 | SPI1_MISO, NJTRST | Arduino D5. Starts as JTAG pin; set MODER to use as GPIO |
| 28 | **PB14** | 35 | SPI2_MISO, TIM1_CH2N, I2C4_SDA | Free GPIO |
| 29 | **PB5** | 57 | SPI1_MOSI, I2C1_SMBA, LPTIM1_IN1 | Arduino D4 |
| 30 | **PB13** | 34 | SPI2_SCK, TIM1_CH1N, I2C4_SMBA | Free GPIO |
| 31 | **PB3** | 55 | SWO (JTDO), SPI1_SCK, USART1_RX, I2C2_SDA, I2C4_SDA | Arduino D3. Starts as JTAG/SWO pin; wired to ST-LINK SWO |
| 32 | **AGND** | — | Analog ground | |
| 33 | **PA10** | 43 | USART1_RX, TIM1_CH3, SPI5_MOSI | Arduino D2 |
| 34 | **PC4** | 24 | **TIM9_CH1**, **ADC1_14** | Free GPIO. *Your note: STEP.* TIM9_CH1 can generate the step pulses in hardware (PWM / one-pulse mode) |
| 35 | **PA2** | 16 | USART2_TX, TIM5_CH3, TIM9_CH1, **ADC1_2** | Arduino D1. **Wired to ST-LINK VCP** |
| 36 | NC | — | | |
| 37 | **PA3** | 17 | USART2_RX, TIM5_CH4, TIM9_CH2, **ADC1_3** | Arduino D0. **Wired to ST-LINK VCP** |
| 38 | NC | — | | |

## Arduino headers (pink) → same pins as above

| Arduino | Pin | Header | Arduino | Pin | Header |
|---|---|---|---|---|---|
| A0 | PA0 | CN8-1 | D0 (RX) | PA3 | CN9-1 |
| A1 | PA1 | CN8-2 | D1 (TX) | PA2 | CN9-2 |
| A2 | PA4 | CN8-3 | D2 | PA10 | CN9-3 |
| A3 | PB0 | CN8-4 | D3 | PB3 | CN9-4 |
| A4 | PC1 (or PB9) | CN8-5 | D4 | PB5 | CN9-5 |
| A5 | PC0 (or PB8) | CN8-6 | D5 | PB4 | CN9-6 |
| | | | D6 | PB10 | CN9-7 |
| | | | D7 | PA8 | CN9-8 |
| | | | D8 | PA9 | CN5-1 |
| | | | D9 | PC7 | CN5-2 |
| | | | D10 (CS) | PB6 | CN5-3 |
| | | | D11 (MOSI) | PA7 | CN5-4 |
| | | | D12 (MISO) | PA6 | CN5-5 |
| | | | D13 (SCK, LED) | PA5 | CN5-6 |
| | | | D14 (SDA) | PB9 | CN5-9 |
| | | | D15 (SCL) | PB8 | CN5-10 |

CN6 (power): NC, IOREF, RESET, +3V3, +5V, GND, GND, VIN.

**Board quirk** (UM1724 Table 20 warning): the "PWM" labels on D3, D5, D6, D9 and D10 are wrong for this chip; the STM32F410RB has no timer on PB3, PB4, PB10, PC7 or PB6. Real hardware PWM on the Arduino headers: D7 (PA8, TIM1_CH1), D8 (PA9, TIM1_CH2), D2 (PA10, TIM1_CH3), D11 (PA7, TIM1_CH1N), A0–A1 (TIM5), D0–D1 (TIM5/TIM9).

## Peripheral cheat sheet: which pins for what

| Want | Pins (default board, no solder changes) |
|---|---|
| Serial to the PC | USART2: PA2 TX, PA3 RX (`/dev/ttyACM0`), AF7 |
| Extra serial port | USART1: PA9 TX / PA10 RX (D8/D2), or PB6/PB7 · USART6: PC6 TX / PC7 RX, or PA11/PA12 |
| I2C | I2C1: PB8 SCL / PB9 SDA (D15/D14) · I2C2: PB10 SCL / PB11 or PB9 SDA · I2C4: PA8 or PB15 SCL / PB14 or PC9 SDA |
| SPI | SPI1: PA5 SCK, PA6 MISO, PA7 MOSI, PA4 or PB6 as CS (D13/D12/D11) · SPI2: PB13, PB14, PB15, PB12 |
| Analog in (ADC1) | PA0–PA7, PB0, PB1, PC0–PC5 (16 channels: ADC1_0 … ADC1_15) |
| Analog out (DAC) | PA5 only (DAC_OUT1), shared with LD2 |
| PWM / timers | TIM1: PA8–PA11 (CH1–4), PA7/PB0/PB1/PB13–15 (complementary) · TIM5: PA0–PA3, PB11, PB12, PC10, PC11 · TIM9: PA2, PA3, PC4, PC5 · TIM11: PB9, PC12 |
| Wake from Standby | PA0 (WKUP1), PC0 (WKUP2), PC1 (WKUP3) |
| Clock output (scope check) | PA8 (MCO_1), PC9 (MCO_2) |

## Your notes on pinout.png

The handwritten marks look like a stepper motor driver hookup (A4988 / DRV8825 style pin names):

| Driver pin | MCU pin | Header | Comment |
|---|---|---|---|
| ~ENBL (enable, active low) | PC2 | CN7-35 | Plain GPIO output |
| ~SLEEP (active low) | PC1 | CN7-36, also A4 | Plain GPIO output |
| DIR | PC0 | CN7-38, also A5 | Plain GPIO output |
| STEP | PC4 | CN10-34 | GPIO, or TIM9_CH1 (AF3) for hardware-timed step pulses |

The driver's logic supply should be 3.3 V (from +3V3) and its GND tied to the Nucleo GND; the motor supply goes to the driver only.
