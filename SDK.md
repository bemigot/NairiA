# Pico SDK setup (macOS)

Toolchain to build C/C++ for the RP2040 and produce a `.uf2` you drag onto the Pico.

## 1. Install build tools (Homebrew)

```sh
brew install cmake
brew install --cask gcc-arm-embedded   # arm-none-eabi-gcc + newlib
# optional but handy: load/inspect over USB/SWD without BOOTSEL dance
brew install picotool
```

Verify:

```sh
cmake --version
arm-none-eabi-gcc --version
```

## 2. Get the SDK

```sh
mkdir -p ~/p && cd ~/p
git clone --branch master --recurse-submodules https://github.com/raspberrypi/pico-sdk.git
```

(`--recurse-submodules` pulls in TinyUSB etc. — needed for USB stdio.)

## 3. Point the environment at it

Add to `~/.zshrc` (then `source ~/.zshrc` or open a new shell):

```sh
export PICO_SDK_PATH="$HOME/p/pico-sdk"
```

Confirm:

```sh
echo "$PICO_SDK_PATH"        # -> /Users/<you>/p/pico-sdk
ls "$PICO_SDK_PATH/pico_sdk_init.cmake"   # must exist
```

## 4. Build a project

From a project dir that has `CMakeLists.txt`:

```sh
mkdir build && cd build
cmake ..          # -DPICO_BOARD=pico  (default; this board is a plain Pico, not W)
make -j           # produces <project>.uf2
```

## 5. Flash

1. Hold **BOOTSEL**, plug in USB → mounts as `RPI-RP2` mass storage.
2. Copy the `.uf2` onto it (`cp build/<project>.uf2 /Volumes/RPI-RP2`) — it reboots and runs.

Or, with picotool (no button): `picotool load -x build/<project>.uf2`

## 6. See `printf` output

USB CDC serial (enabled via `pico_enable_stdio_usb`)
over the Pico's single USB port — no extra hardware.
Use a USB data cable.

```sh
brew install screen  # if needed
ls /dev/cu.usbmodem*                 # appears after the app boots
screen /dev/cu.usbmodem<TAB> 115200  # Ctrl-A-K to quit screen
```

Actual output (repeats every second)
```
--- RP2040 clocks (measured) ---
xosc      = 12000 kHz  (crystal, expect ~12000)
clk_sys   = 125000 kHz  (MCU)
clk_peri  = 125000 kHz
clk_usb   = 48000 kHz  (expect 48000)
qspi flash= 62500 kHz  (clk_sys / SCKDV=2)
```

## Notes

- `pico_sdk_import.cmake` is copied from `$PICO_SDK_PATH/external/` into each project (see project CMakeLists).
- Board flash on this unit is BYTe BY25FQ16ES (2 MB), pin-compatible with the W25Q16 the SDK's default `boot2_w25q080` stage assumes — no config change needed.
