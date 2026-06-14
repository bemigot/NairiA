# picotool cheatsheet

USB tool for inspecting/flashing/rebooting an RP2040 over its USB connection.

Separate project (`raspberrypi/picotool`), **not part of the SDK** — the SDK only
ships `Findpicotool.cmake` to locate it (newer SDKs can auto-fetch+build it at
`cmake` time). Installed here via `brew install picotool`.

Most commands need the board either in **BOOTSEL** mode **or** running an app
built with `pico_enable_stdio_usb` (exposes a USB reset interface); `-f` forces a
running app into BOOTSEL automatically.

```sh
picotool info -a                 # board + embedded app info
picotool load -x app.uf2         # load (into Flash/SRAM) and execute (-x); see below
picotool verify app.uf2          # check flash matches the image
picotool save -a flash.bin       # dump flash contents
picotool reboot                  # reboot into the app
picotool reboot -f -u            # force reboot into BOOTSEL (USB) — no button
picotool version
```

## Notes on `load`

- **Accepts `.uf2`, `.elf`, or `.bin`.** For raw `.bin` you must give the target
  address with `-o <addr>` (e.g. `-o 0x10000000`); `.uf2`/`.elf` carry their own.
- **Destination is Flash or SRAM, decided by the image's link address**, not a
  flag: a normal build links to Flash (`0x10000000`); a `no_flash` build links to
  SRAM (`0x20000000`) and runs from RAM without erasing Flash.
- **It replaces, it doesn't add.** Writing to Flash overwrites whatever app was
  there — the RP2040 runs a single image, so there's no "run in parallel" (that's
  what the two cores are for, within one binary). To get the old app back, reflash
  its `.uf2`.
- **`-x` / `--execute`** reboots into the image right after loading; omit it to
  load now and run later.

See also: [SDK.md](SDK.md) for the toolchain, [Debug.md](Debug.md) for SWD debugging.
