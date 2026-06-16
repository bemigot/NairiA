# Analog clock (MicroPython)

Real-time analog clock on the 1.28" GC9A01 round display: hour/minute hands on a
digit-less dial, with a rainbow ring as the seconds indicator that resets each
minute. Runs under MicroPython via Thonny.

- [`AnalogClock1.md`](AnalogClock1.md) — wiring, firmware/Thonny setup, design notes
- [`Drift.md`](Drift.md) — measure RTC drift on the running clock (no reflash)
- [`analog_clock.py`](analog_clock.py) — the clock
- [`draw_demo.py`](draw_demo.py) — static text/shapes wiring test
- [`get_firmware.sh`](get_firmware.sh) — fetch the gc9a01 MicroPython firmware

Wiring matches [`display-GC9A01`](../display-GC9A01/Readme.md) (SPI1).

## Install Thonny
- macOS: `brew install --cask thonny`
- Linux:
  - `bash <(curl -s https://thonny.org/installer-for-linux)` - "official",
     not recommended, needs `sudo`
  - `install-Thonny.sh`

## Connect & run

**Select the interpreter**: bottom-right menu → **MicroPython (Raspberry Pi
  Pico)**, then pick the Pico's serial port (e.g. `/dev/ttyACM0` on Linux).
  You should get a `>>>` REPL.

### Linux: serial-port permission denied

If Thonny reports `[Errno 13] Permission denied: '/dev/ttyACM0'`,
your user is not in the `dialout` group. Add yourself once:

```bash
sudo usermod -aG dialout "$USER"
```

The group only applies to new sessions. Either log out and back in, or — without
logging out — launch Thonny from a shell that has the group:

```bash
newgrp dialout
thonny  # or the full path, e.g.
~/.local/share/thonny/.pixi/envs/default/bin/thonny
```

## TODO
- Measure RTC drift overnight (see [`Drift.md`](Drift.md)); expected within ±0.9s
  over 8h given the ±30 ppm XTAL spec.
