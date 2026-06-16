# Analog clock (MicroPython)

Real-time analog clock on the 1.28" GC9A01 round display: hour/minute hands on a
digit-less dial, with a rainbow ring as the seconds indicator that resets each
minute. Runs under MicroPython via Thonny.

- [`AnalogClock1.md`](AnalogClock1.md) — wiring, firmware/Thonny setup, design notes
- [`analog_clock.py`](analog_clock.py) — the clock
- [`draw_demo.py`](draw_demo.py) — static text/shapes wiring test
- [`get_firmware.sh`](get_firmware.sh) — fetch the gc9a01 MicroPython firmware

Wiring matches [`display-GC9A01`](../display-GC9A01/Readme.md) (SPI1).

## Install Thonny
- macOS: `brew install --cask thonny`
- Linux:
  - `bash <(curl -s https://thonny.org/installer-for-linux)` - "official",
     not recommended, needs `sudo`
  - TODO `install-Thonny.sh`

## TODO

- Measure RTC drift overnight; expected within ±0.9s over 8h given the ±30 ppm XTAL spec.
