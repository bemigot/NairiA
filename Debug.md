# SWD debug via ST-Link V2

The RP2040 exposes ARM Serial Wire Debug (SWD) on the 3-pin **DEBUG** header
(SWCLK, GND, SWDIO). Use it to flash without the BOOTSEL dance and to do live
debugging (breakpoints, `gdb`).

## Probe choice

- **ST-Link V2** - Genuine ST-Link firmware is target-locked to STM32/STM8,
  so drive it through **OpenOCD**, which treats it as a generic SWD adapter;
  3.3 V clones match the RP2040 3.3 V DEBUG pins
- **another Pico** - flash it with `debugprobe`/`picoprobe` firmware -
  a CMSIS-DAP probe OpenOCD supports natively, no firmware-lock games

## Wiring (ST-Link V2 → Pico DEBUG header)

| ST-Link | Pico DEBUG |
|---------|------------|
| SWCLK   | SWCLK      |
| SWDIO   | SWDIO      |
| GND     | GND        |

Leave ST-Link 3.3 V **disconnected**; power the Pico over USB and share only GND.  
RP2040 has no SWD reset line — reset is the separate RUN pin, not needed for basic SWD.

## Software (macOS)

```sh
brew install open-ocd       # mainline OpenOCD has RP2040 + ST-Link support
brew install arm-none-eabi-gdb   # for interactive debugging (optional)
```

Connect / flash:

```sh
# RP2040 is dual-core; rp2040.cfg sets up both cores
openocd -f interface/stlink.cfg -f target/rp2040.cfg

# flash an ELF (separate terminal, or via the openocd command line)
openocd -f interface/stlink.cfg -f target/rp2040.cfg \
  -c "program path/to/app.elf verify reset exit"
```

Live debug: leave the first `openocd` running, then in another terminal:

```sh
arm-none-eabi-gdb path/to/app.elf
(gdb) target extended-remote localhost:3333
(gdb) load
(gdb) monitor reset init
(gdb) break main
(gdb) continue
```

## Gotchas

- ST-Link clones may need `transport select hla_swd` (ST-Link's HLA path).
- Very old clone firmware can choke — update it with ST's firmware tool.
- Build with debug symbols for useful `gdb`: `cmake -DCMAKE_BUILD_TYPE=Debug ..`.
