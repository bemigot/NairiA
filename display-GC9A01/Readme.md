# GC9A01 round display

Bring-up for a 1.28" 240×240 round IPS LCD (GC9A01 driver) over 4-wire SPI.
Cycles full-screen colors (RED→GREEN→BLUE→WHITE→BLACK, 1 s each) with an
on-board-LED + USB-serial heartbeat so a dead board is distinguishable from a
blank panel.

## Wiring

Defaults in [`gc9a01.h`](gc9a01.h), SPI1:

| LCD  | pin | Pico GPIO | Note          |
|------|-----|-----------|---------------|
| RST  | 10  | **GP7**   | Reset         |
| CS   | 11  | **GP8**   | Chip Select   |
| DC   | 12  | **GP9**   | Data/Command  |
| SDA  | 15  | **GP11**  | SPI1 TX       |
| SCL  | 14  | **GP10**  | SPI1 SCK      |
| ---  | --- | ---       | ---           |
| GND  | 38  | GND       |               |
| VCC  | 36  | 3V3 OUT   |               |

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

## Run & debug over USB

Everything here works over the single USB-C cable — no SWD probe. You get
flash + run + observe, **but not breakpoints/stepping** (that needs SWD; see
[../Debug.md](../Debug.md)).

**Flash** — BOOTSEL drag-drop (above), or via picotool. This app is built with
`pico_enable_stdio_usb`, which exposes a USB reset interface, so picotool can
reset a *running* board into BOOTSEL with no button press:

```sh
picotool load -x build/display_gc9a01.uf2   # load + execute
picotool reboot -f -u                       # reboot running board into BOOTSEL
```

(See [../picotool.md](../picotool.md) for a fuller picotool cheatsheet.)

**Serial I/O** — `printf` out, `getchar`/`scanf` in:

```sh
screen /dev/cu.usbmodem* 115200              # Ctrl-A then K to quit
```

### printf debugging

With `pico_enable_stdio_usb(target 1)` in CMakeLists, all of stdout (`printf`,
`puts`, …) is routed over USB CDC serial — this is the primary debugging tool
when you have no probe.

- **Don't lose the first lines.** USB only enumerates a second or two *after* the
  app starts. Either `sleep_ms(2000)` before the first print (what `main.c` does),
  or block until the host attaches:
  ```c
  #include "pico/stdio_usb.h"
  while (!stdio_usb_connected()) sleep_ms(100);
  ```
- **Crashes talk too.** The SDK's `panic()`, failed `assert()`, and the default
  hard-fault handler all print a message over this same serial before halting —
  often the fastest way to localize a fault.
- **Flush if needed:** `stdio_flush()` forces buffered output out immediately
  (useful right before a `sleep`, a tight loop, or a suspected crash point).
- **Limit:** if the firmware faults *before* USB init completes (e.g. a crash
  loop in early boot), nothing enumerates and you see nothing — that blind spot
  is exactly where SWD earns its keep.

## Troubleshooting

| Symptom | Likely cause / fix |
|---------|--------------------|
| Blank screen, LED + serial alive | Wiring (esp. DC/CS/RST), or backlight pin not high |
| Red ↔ Blue swapped | Flip BGR bit: in `gc9a01.c` change MADCTL (`0x36`) arg `0x08` → `0x00` |
| Glitchy / garbled | Lower `GC9A01_SPI_HZ` in `gc9a01.h` (e.g. 20 MHz) for long jumper wires |
| Nothing on serial | Charge-only USB cable — use a data cable |
