# NUCLEO-F410RB (MB1136 rev C)

Identified from the board photos (silkscreen "NUCLEO-F410RB", "MB1136 rev C", sticker "MB1136 C-04")
and the USB ID `0483:374b` (ST-LINK/V2-1).

## In plain words

The board has two halves, separated by the perforated line across it:

- **Top (small part): the programmer.** An ST-LINK/V2-1 debugger, itself a small 
STM32F103 chip. It talks to your PC over the mini-USB cable, writes your program 
into the main chip, lets GDB pause and inspect it, and forwards a serial port (USART2) 
to the PC as `/dev/ttyACM0`. You could snap it off and use it to program other boards.

- **Bottom (big part): the target.** The STM32F410RB microcontroller, the chip your 
code runs on. Around it: one green LED you can control (LD2, PA5), a blue button 
you can read (B1, PC13), a black reset button, a 32.768 kHz watch crystal for the 
real-time clock, and headers that bring almost every pin out (Arduino-shaped 
sockets plus the two long double rows of pins, called "morpho").

The STM32F410RB is a small, low-power member of the STM32F4 family: 
an Arm Cortex-M4 processor that can run up to 100 MHz, with 128 KB of flash for 
your program and 32 KB of RAM for your variables and stacks. After reset it runs 
from an internal 16 MHz oscillator, which is what this project uses: no clock setup needed.

## Abbreviations

See [Glossary](#glossary-of-abbreviations) at the end of this file for every abbreviation used here (MCU, MPU, DSP, FPU, HSI, SWD, ...).

## Board specifications

| Item | Value | Source |
|---|---|---|
| Board | NUCLEO-F410RB, STM32 Nucleo-64, PCB MB1136 rev C | UM1724 §1, photo |
| Target MCU | STM32F410RBT6 (LQFP64, 10×10 mm) | UM1724 Table 1 |
| Core | Arm Cortex-M4 with FPU (single precision), MPU, DSP instructions | DS11184 p.1 |
| Max core clock | 100 MHz (125 DMIPS) | DS11184 p.1 |
| Clock after reset | HSI internal RC, 16 MHz | RM0401 §5.2 |
| Flash | 128 KB at `0x0800 0000` – `0x0801 FFFF` | DS11184, RM0401 §2.3 |
| SRAM | 32 KB at `0x2000 0000` – `0x2000 7FFF` | DS11184, RM0401 §2.3 |
| OTP | 512 bytes | DS11184 |
| Supply (MCU) | 1.7 V – 3.6 V; board runs the MCU at 3.3 V | DS11184, UM1724 §6.3 |
| HSE | X3 crystal not fitted. Optional 8 MHz from ST-LINK MCO (solder bridges SB16/SB50, depends on board version) | UM1724 §6.7.1 |
| LSE | 32.768 kHz crystal (X2) fitted | UM1724 §6.7.2 |
| Timers | TIM1 (adv.), TIM5 (32-bit), TIM9, TIM11, TIM6 (basic), LPTIM1, IWDG, WWDG, SysTick | DS11184 §3.20 |
| ADC / DAC | 1× 12-bit ADC 2.4 MSPS, up to 16 ch; 1× 12-bit DAC | DS11184 |
| Comms | 3× USART, 3× I2C (one Fm+ 1 MHz), 3× SPI/I2S | DS11184 |
| Other | TRNG, CRC unit, RTC, 96-bit unique ID, 16-stream DMA (DMA1 + DMA2) | DS11184 |
| GPIO | Up to 50 I/O, PA/PB/PC full, PH0/PH1 | DS11184 |
| **User LED LD2 (green)** | **PA5** (Arduino D13), active high: HIGH = on. Enabled by SB21 | UM1724 §6.4, Table 20 |
| User button B1 (blue) | PC13, pressed = LOW | UM1724 §6.5 |
| Reset button B2 (black) | NRST | UM1724 §6.5 |
| LD1 (COM, red/green) | ST-LINK communication status | UM1724 §6.4 |
| LD3 (PWR, red) | 5 V present | UM1724 §6.4 |
| Debugger | On-board ST-LINK/V2-1 (STM32F103CBT6), SWD, USB mini-B (CN1); mass-storage drag-and-drop flashing | UM1724 §6.2 |
| Virtual COM port | USART2: PA2 (TX) / PA3 (RX) via ST-LINK | UM1724 §6.8 |
| Expansion | Arduino Uno V3 (CN5, CN6, CN8, CN9) + ST morpho (CN7, CN10) | UM1724 §6.11–6.12 |
| Jumpers | CN2 both fitted = ST-LINK programs the on-board MCU; JP5 on U5V = power from USB; JP6 = IDD measurement | UM1724 §6.2–6.3 |
| Board quirk | No PWM on D3, D5, D6, D9, D10 (no timer on PB6, PC7, PB10, PB4, PB3) | UM1724 Table 20 note |

### Bare-metal register addresses used for the LED

| Register | Address | Notes |
|---|---|---|
| RCC base | `0x4002 3800` | RM0401 Table 1 |
| RCC_AHB1ENR | `0x4002 3830` | bit 0 = GPIOAEN |
| GPIOA base | `0x4002 0000` | RM0401 Table 1 |
| GPIOA_MODER | `0x4002 0000` | bits [11:10] = `01` → PA5 output |
| GPIOA_ODR | `0x4002 0014` | bit 5 = LD2 |
| GPIOA_BSRR | `0x4002 0018` | write `1<<5` = on, `1<<21` = off (atomic) |

## Which documents in `~/Documents/Pdfs/01_Electronics/STM32/` apply

| File | Document | Relevant? |
|---|---|---|
| `stm32-nucleo64-boards-UserManual.pdf` | UM1724, Nucleo-64 (MB1136) user manual | **Yes: the board manual** (pinout, LEDs, jumpers, solder bridges) |
| `nucleo-f410rb.pdf` | Nucleo-64 data brief | Yes, overview |
| `stm32f410rb.pdf` | DS11184, STM32F410x8/xB datasheet | **Yes: chip datasheet** (pinout, electrical, memory sizes) |
| `stm32f410-advanced-armbased-32bit-mcus-ReferenceManual.pdf` | RM0401, STM32F410 reference manual | **Yes: register-level reference** (RCC, GPIO, vector table Table 39) |
| `es0325-stm32f410x8-stm32f410xb-device-errata-sheet-…pdf` | ES0325, STM32F410 errata | Yes |
| `pm0214-stm32-cortexm4-mcus-and-mpus-programming-manual-…pdf` | PM0214, Cortex-M4 programming manual | Yes: SysTick, NVIC, SCB, PendSV |
| `arm_cortex_m4_DeviceGenericUserGuide.pdf` | Arm Cortex-M4 generic user guide | Yes, core |
| `arm_cortexm4_processor_TechRefManual_en.pdf` | Cortex-M4 TRM | Yes, core |
| `armv7m_Architecture_Refrence_Manual.pdf` | ARMv7-M ARM | Yes, deep core reference |
| `um1727-getting-started-with-stm32-nucleo-board-software-development-tools-…pdf` | UM1727, Nucleo toolchain getting started | Yes, general |
| `tn1235-overview-of-stlink-derivatives-…pdf` | TN1235, ST-LINK derivatives | Yes: describes the on-board ST-LINK/V2-1 |
| `ce_nucleo-64_compliancy_certificate.pdf` | CE certificate | Marginal |
| `an4488-getting-started-with-stm32f4xxxx-mcu-hardware-development-…pdf` | AN4488, F4 hardware design | Only if you design your own PCB |
| `an4739-stm32cube-firmware-examples-for-stm32f4-series-…pdf` | AN4739, Cube examples list | HAL-based, not bare metal |
| `audio-and-waveform-generation-using-the-dac-in-stm32-products.pdf` | DAC app note | Generic |
| `stm32_eval-tools_portfolio.pdf` | ST tools catalogue | No |
| `pinout.png`, `STM32f410Nucleo-64.odt` | Your own notes | — |

## What was wrong in the original kit

The course kit targets the **STM32F407 Discovery** board, not this one:

| | STM32F4-Discovery (kit) | NUCLEO-F410RB (your board) |
|---|---|---|
| Flash | 1 MB | 128 KB |
| SRAM | 128 KB (+64 KB CCM) | 32 KB |
| LEDs | 4 user LEDs on PD12–PD15 | 1 user LED, LD2 on PA5 |
| OpenOCD config | `board/stm32f4discovery.cfg` (ST-LINK/V2) | `board/st_nucleo_f4.cfg` (ST-LINK/V2-1) |

## Glossary of abbreviations

### Board and parts

| Term | Stands for | What it means here |
|---|---|---|
| NUCLEO | (ST product name) | ST's family of cheap development boards with a built-in programmer |
| Nucleo-64 | | Nucleo boards for 64-pin chips |
| MB1136 | Main Board 1136 | ST's internal PCB number for this board design; "rev C" is the board revision |
| PCB | Printed Circuit Board | The board itself |
| MCU | MicroController Unit | A complete computer on one chip: processor, flash, RAM and peripherals. Here: the STM32F410RB |
| STM32F410RBT6 | | Part number: STM32 family, **F4** series, **10** line, **R** = 64 pins, **B** = 128 KB flash, **T** = LQFP package, **6** = -40 to 85 °C |
| LQFP64 | Low-profile Quad Flat Package, 64 pins | The square chip with legs on all four sides |
| LD1, LD2, LD3 | LED Designator | Labels of the LEDs on the board |
| B1, B2 | Button | B1 = blue user button, B2 = black reset button |
| CN | CoNnector | Board connector labels (CN1 = USB, CN2 = ST-LINK jumpers, CN5–CN10 = headers) |
| JP | JumPer | Removable jumper (JP5 = power source, JP6 = current measurement) |
| SB | Solder Bridge | Tiny 0 Ω pads on the board that connect or disconnect signals; changed with a soldering iron |
| X2, X3 | Crystal | X2 = 32.768 kHz watch crystal (fitted), X3 = spot for an 8 MHz crystal (empty) |
| U5V / E5V | USB 5 V / External 5 V | Where JP5 takes power from |
| VIN | Voltage IN | 7–12 V input pin on the header |
| IDD | Current into V<sub>DD</sub> | Remove JP6 and put an ammeter there to measure what the MCU draws |
| IOREF | I/O REFerence | Arduino pin that tells shields the logic level (3.3 V) |
| AVDD / AREF | Analog V<sub>DD</sub> / Analog REFerence | Supply/reference for the ADC and DAC |
| Arduino Uno V3 | | The socket layout of the Arduino Uno, so Arduino shields plug in |
| morpho | (ST name) | The two long pin rows (CN7, CN10) that expose nearly all MCU pins |
| ECOPACK | | ST's label for lead-free / RoHS packaging |

### Processor core

| Term | Stands for | What it means here |
|---|---|---|
| Arm | (company, formerly Advanced RISC Machines) | Designs the processor core; ST builds the chip around it |
| Cortex-M4 | | The processor core inside the MCU, made for real-time embedded work |
| ARMv7-M | | The instruction set architecture the Cortex-M4 implements |
| Thumb / Thumb-2 | | The compact 16/32-bit instruction set Cortex-M cores run (hence `-mthumb`) |
| FPU | Floating-Point Unit | Hardware for `float` maths (single precision). This project uses `-mfloat-abi=soft`, so it is left off |
| DSP | Digital Signal Processing | Extra instructions (multiply-accumulate, saturating and SIMD maths) that speed up filters and audio |
| SIMD | Single Instruction, Multiple Data | One instruction working on several small values at once |
| MPU | Memory Protection Unit | Lets you mark memory regions read-only, no-execute or privileged, so a bug faults instead of corrupting other data. Not the same as "MicroProcessor Unit" |
| NVIC | Nested Vectored Interrupt Controller | The part of the core that prioritises and dispatches interrupts |
| IRQ | Interrupt ReQuest | A peripheral interrupt; IRQ0 = WWDG ... IRQ97 = LPTIM1 on this chip |
| ISR | Interrupt Service Routine | The function that runs for an interrupt (`*_IRQHandler`) |
| Vector table | | Array at the start of flash: initial stack pointer, then one handler address per exception/IRQ |
| SysTick | System Tick timer | 24-bit timer built into the core; this project uses it for the 1 ms scheduler tick |
| PendSV | Pendable SerVice call | Low-priority exception used to switch tasks in the scheduler |
| SVC / SVCall | SuperVisor Call | Exception triggered by the `svc` instruction, for system calls |
| MSP / PSP | Main / Process Stack Pointer | The two stack pointers; the scheduler runs on MSP, tasks on PSP |
| PRIMASK | PRIority MASK register | Setting it (`cpsid i`) disables interrupts |
| SCB | System Control Block | Core registers for faults, reset, sleep (`SHCSR`, `ICSR` are in here) |
| SHCSR | System Handler Control and State Register | Enables the MemManage, BusFault and UsageFault exceptions |
| ICSR | Interrupt Control and State Register | Writing bit 28 pends PendSV |
| NMI | Non-Maskable Interrupt | Interrupt that cannot be disabled |
| ETM | Embedded Trace Macrocell | Instruction trace hardware (needs a trace probe; not on the Nucleo) |
| DMIPS | Dhrystone Million Instructions Per Second | A benchmark score; 125 DMIPS at 100 MHz |
| ART Accelerator | Adaptive Real-Time accelerator | ST's flash prefetch/cache so code runs from flash without wait states |
| eBAM / BAM | (enhanced) Batch Acquisition Mode | Low-power mode where DMA keeps collecting data while the CPU sleeps |

### Memory

| Term | Stands for | What it means here |
|---|---|---|
| Flash | | Non-volatile memory holding your program (128 KB at `0x08000000`) |
| SRAM | Static Random-Access Memory | Working memory for variables and stacks (32 KB at `0x20000000`) |
| OTP | One-Time Programmable | 512 bytes you can write once, e.g. serial numbers or keys |
| `.text`, `.data`, `.bss` | | Linker sections: code + constants, initialised variables, zero-initialised variables |
| LMA / VMA | Load / Virtual Memory Address | `.data` is stored in flash (LMA) and copied to SRAM (VMA) by `Reset_Handler` |

### Clocks, power and reset

| Term | Stands for | What it means here |
|---|---|---|
| RCC | Reset and Clock Control | Peripheral that selects clocks and switches each peripheral's clock on (`RCC_AHB1ENR`) |
| HSI | High-Speed Internal oscillator | 16 MHz on-chip RC oscillator; the clock after reset |
| HSE | High-Speed External oscillator | External 4–26 MHz crystal or clock (X3 empty; optional 8 MHz from ST-LINK) |
| LSE | Low-Speed External oscillator | The 32.768 kHz crystal X2, used by the RTC |
| LSI | Low-Speed Internal oscillator | ~32 kHz on-chip RC, used by the watchdog |
| RC | Resistor-Capacitor (oscillator) | Cheap on-chip oscillator, less accurate than a crystal |
| PLL | Phase-Locked Loop | Multiplies a clock up, e.g. to reach 100 MHz |
| MCO | Microcontroller Clock Output | A pin that outputs a clock; the ST-LINK's MCO can feed 8 MHz to the target |
| AHB / APB | Advanced High-performance / Peripheral Bus | Internal buses; GPIO ports sit on AHB1 |
| POR / PDR | Power-On / Power-Down Reset | Holds the chip in reset while the supply is too low |
| BOR | Brown-Out Reset | Resets the chip if the supply dips |
| PVD | Programmable Voltage Detector | Interrupts when the supply crosses a threshold you set |
| VBAT | Battery supply | Pin that keeps the RTC running from a coin cell |
| NRST | Not ReSeT (active low reset) | Reset pin, wired to B2 |
| BOOT0 | | Pin read at reset: low = boot from flash (normal), high = built-in bootloader |

### Peripherals

| Term | Stands for | What it means here |
|---|---|---|
| GPIO | General-Purpose Input/Output | Pins you set or read in software; ports A, B, C, H here |
| PA5 | Port A, pin 5 | The pin driving LD2 |
| MODER / ODR / IDR / BSRR | MODE / Output Data / Input Data / Bit Set-Reset Register | GPIO registers: pin direction, output state, input state, atomic set/clear |
| EXTI | EXTernal Interrupt controller | Turns pin edges (and some internal events) into interrupts |
| DMA | Direct Memory Access | Moves data between peripherals and memory without the CPU |
| TIM | TIMer | TIM1 = advanced (motor control, PWM), TIM5 = 32-bit general purpose, TIM9/TIM11 = general purpose, TIM6 = basic |
| LPTIM | Low-Power TIMer | Timer that keeps running in Stop mode |
| PWM | Pulse-Width Modulation | Square wave with adjustable duty cycle (LED dimming, motors) |
| IWDG / WWDG | Independent / Window WatchDog | Reset the chip if software stops responding |
| RTC | Real-Time Clock | Calendar clock that runs from the LSE crystal |
| ADC | Analog-to-Digital Converter | Measures voltages; 12-bit, 2.4 MSPS |
| DAC | Digital-to-Analog Converter | Outputs a voltage; 12-bit |
| MSPS | Mega Samples Per Second | ADC speed: 2.4 million readings per second |
| USART | Universal Synchronous/Asynchronous Receiver-Transmitter | Serial port; USART2 goes to the PC through the ST-LINK |
| TX / RX | Transmit / Receive | Serial data pins |
| I2C | Inter-Integrated Circuit | Two-wire bus (SDA data, SCL clock) for sensors |
| SMBus / PMBus | System / Power Management Bus | Variants of I2C used for power and battery chips |
| Fm+ | Fast-mode Plus | 1 MHz I2C speed (I2C4 here) |
| SPI | Serial Peripheral Interface | Fast 4-wire bus (SCK, MISO, MOSI, CS) for displays, flash, SD cards |
| MISO / MOSI / SCK / CS | Master In Slave Out / Master Out Slave In / Serial ClocK / Chip Select | SPI signals |
| I2S | Inter-IC Sound | SPI variant for digital audio |
| ISO 7816 / LIN / IrDA | | Smart-card, automotive bus and infrared modes of the USART |
| RNG / TRNG | (True) Random Number Generator | Hardware source of random numbers |
| CRC | Cyclic Redundancy Check | Hardware checksum unit |
| UID | Unique IDentifier | 96-bit serial number burned into every chip |

### Debugging and tools

| Term | Stands for | What it means here |
|---|---|---|
| ST-LINK/V2-1 | | ST's debugger/programmer, built into the top of the board |
| SWD | Serial Wire Debug | 2-wire debug interface (SWDIO, SWCLK) the ST-LINK uses |
| JTAG | Joint Test Action Group | Older 4/5-wire debug interface; the chip supports it too |
| SWO | Serial Wire Output | Debug pin for printf-style trace output |
| VCP | Virtual COM Port | The serial port the ST-LINK shows on the PC (`/dev/ttyACM0`) |
| COM | COMmunication | LD1 label: the ST-LINK activity LED |
| PWR | PoWeR | LD3 label: the power LED |
| OpenOCD | Open On-Chip Debugger | PC program that drives the ST-LINK to flash and debug |
| GDB | GNU DeBugger | `arm-none-eabi-gdb`, connects to OpenOCD on port 3333 |
| ELF | Executable and Linkable Format | `final.elf`: the program plus symbols and debug info |
| arm-none-eabi | Arm, no OS, Embedded ABI | Toolchain prefix for bare-metal Arm |
| ABI / EABI | (Embedded) Application Binary Interface | Calling and data-layout rules the compiler follows |
| newlib / nano.specs | | Small C library for embedded; `nano.specs` picks its smallest variant |
| semihosting / rdimon | | Lets the target use the PC's console through the debugger (`make semi`) |
| HAL | Hardware Abstraction Layer | ST's driver library; this project avoids it on purpose |

### ST document codes

| Prefix | Document type | Example |
|---|---|---|
| UM | User Manual | UM1724, the board manual |
| DS | DataSheet | DS11184, the STM32F410 datasheet |
| RM | Reference Manual | RM0401, all registers of the STM32F410 |
| PM | Programming Manual | PM0214, the Cortex-M4 core |
| ES | Errata Sheet | ES0325, known chip bugs |
| AN | Application Note | AN4488, hardware design guide |
| TN | Technical Note | TN1235, ST-LINK variants |
