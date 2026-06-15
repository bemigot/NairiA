# RPi Pico exploration
- [ ] use ST-Link V2 to hook DEBUG port (SWD path) — **postponed**, see [Debug.md](Debug.md)
- [x] answer datasheet/README Q's
- [x] basic test — `basic-test/` blinks LED + prints measured clocks over USB serial
- [x] basic test board-2 — OK
- [x] hook 1.28" 240x240 GC9A01-based round display via SPI
- [x] MicroPython analog clock on the display — [clock/](clock/Readme.md)

## USB-Serial

This board's USB port handles power, BOOTSEL flashing, and USB CDC serial —
all over one **data-capable** cable.

After flashing:
1. `ls /dev/cu.usbmodem*`
2. `screen /dev/cu.usbmodem<Tab> 115200`.

See [SDK.md](SDK.md). Flash/inspect over USB with picotool — [picotool.md](picotool.md).

