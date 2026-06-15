# Raspberry Pi Pico
- [Doc page](https://www.raspberrypi.com/documentation/microcontrollers/pico-series.html)
- [Raspberry Pi Pico Datasheet: An RP2040-based microcontroller board](RP-008307-DS-1-pico-datasheet.pdf) - source [3]
- [Hardware design guide](RP-008279-DS-1-hardware-design-with-rp2040.pdf) - source [2]
- [C/C++ development - Getting started](RP-008276-DS-1-getting-started-with-pico.pdf) - source [C]
- BOM - no parts table found; only the schematic ([source [3]] Appendix B, p.25-26)
- 12.000 MHz **crystal** - reference design:  **Abracon ABM8-272-T3**, fundamental-AT, ±30 ppm tol & stability, ESR ≤50 Ω, C0 ≤3.0 pF, -40…+85℃ - source [1] §2.16.1.1 / Table 257
- Actual MCU frequency - **clk_sys = 125 MHz** (measured, FC0). xosc 12 MHz, clk_peri 125 MHz, clk_usb 48 MHz. = SDK default; rated max 133 MHz.
- Actual QSPI frequency - **62.5 MHz** (measured): SSI SCKDV=**2** → clk_sys/2 = HW max. NB: not the /4 (31.25 MHz) that the SDK `boot2_w25q080` docs cite as default.

## MCU
[**RP2040** - RP2-B2 top marking](RP-008371-DS-1-rp2040-datasheet.pdf) - source [1]
- Dual ARM Cortex-M0+ up to 133 MHz
- 264 kB on-chip SRAM - independent banks 0:5 (64kB x4 + 4kB x2)
- QSPI Flash interface
- 30 GPIO pins, 4 of which can be used as analogue inputs
- Peripherals
  + I2C controllers - 2
  + PIO state machines - 8
  + PWM channels - 16
  + RTC - 1, on-chip Real-time Clock (no battery backup; loses time when unpowered) - source [1] §4.8
  + SPI controller - 2
  + UART - 2
  + USB 1.1 controller and PHY, with host and device support

## Flash EEPROM

[BYTe Semiconductor - Standard Flash](https://byte-semi.com/standard-flash/) "3V" 8-Pad USON8 2X3mm (0.55mm thick)

[**BY25FQ16ES**](BY25FQ16ES.pdf) - mass-produced SPI NOR Flash 16M bit (2 MB)
- Process: 50nm ETOX
- Frequency (MHz): 133 (x1, x2, x4) / 104 (x4, DTR)
- Features: WP#, Unique ID, QPI, XIP, DTR, Secured OTP, S/W & H/W RESET, Suspend
- Temperature: -40℃  to +85℃

See also [W25Q16JV Data Sheet](W25Q16JV.pdf) (downloaded as `W25Q16JV_DTR RevI 05252026 Plus.pdf`) - source [W]

## GC9A01 display

- [LCD Wiki](https://www.lcdwiki.com/1.28inch_IPS_Module)
- [Rev.1.0 Preliminary 2019-07-02 Data Sheet](GC9A01A.pdf)
-----------

[1] [MCU](https://pip.raspberrypi.com/documents/RP-008371-DS)  
[2] [HW Design](https://pip.raspberrypi.com/documents/RP-008279-DS)  
[3] [Pico](https://pip.raspberrypi.com/documents/RP-008307-DS)  
[C] [C/C++](https://pip.raspberrypi.com/documents/RP-008276-DS)
[W] [Winbond](https://www.winbond.com/hq/new-online-purchasing-guide/index.html?__locale=en&pLine=/product/code-storage-flash/qspi-nor/&pNo=W25Q16JV)
