# GC9A01 round display

Bring-up for a 1.28" 240×240 round IPS LCD (GC9A01 driver) over 4-wire SPI.
Cycles full-screen colors (RED→GREEN→BLUE→WHITE→BLACK, 1 s each) with an
on-board-LED + USB-serial heartbeat so a dead board is distinguishable from a
blank panel.

## Wiring (defaults in `gc9a01.h`, SPI1)

| Module pin | Pico GPIO | Pico pin # | Note            |
|------------|-----------|------------|-----------------|
| VCC        | 3V3 OUT   | 36         | 3.3 V           |
| GND        | GND       | 38         | any GND         |
| SCL / CLK  | **GP10**  | 14         | SPI1 SCK        |
| SDA / DIN  | **GP11**  | 15         | SPI1 TX (MOSI)  |
| CS         | **GP9**   | 12         | chip select     |
| DC         | **GP8**   | 11         | data/command    |
| RST        | **GP12**  | 16         | reset           |
| BLK / BL   | **GP13**  | 17         | backlight (high = on) |

Different module pinout? Edit the `#define`s at the top of `gc9a01.h` and rebuild.

## Build

Requires the Pico SDK toolchain — see [../SDK.md](../SDK.md).

```sh
mkdir -p build && cd build
cmake .. -DPICO_BOARD=pico
make -j
# -> build/display_gc9a01.uf2
```

## Flash

1. Hold **BOOTSEL**, plug in USB-C → mounts as `RPI-RP2`.
2. `cp build/display_gc9a01.uf2 /Volumes/RPI-RP2` — reboots and runs.

## Verify

- Panel cycles solid colors once per second; on-board LED blinks in step.
- Serial: `ls /dev/cu.usbmodem*` then `screen /dev/cu.usbmodem* 115200` →
  prints `fill RED (0xF800)`, etc.

## Troubleshooting

| Symptom | Likely cause / fix |
|---------|--------------------|
| Blank screen, LED + serial alive | Wiring (esp. DC/CS/RST), or backlight pin not high |
| Red ↔ Blue swapped | Flip BGR bit: in `gc9a01.c` change MADCTL (`0x36`) arg `0x08` → `0x00` |
| Glitchy / garbled | Lower `GC9A01_SPI_HZ` in `gc9a01.h` (e.g. 20 MHz) for long jumper wires |
| Nothing on serial | Charge-only USB cable — use a data cable |
