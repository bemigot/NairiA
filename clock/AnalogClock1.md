## Hardware Wiring

Matches the [`display-GC9A01`](../display-GC9A01/Readme.md) project (hardware SPI1 bus).

| LCD | Pico Pin      | Function     |
| --- | ------------- | ------------ |
| RST | Pin 10 (GP7)  | Reset        |
| CS  | Pin 11 (GP8)  | Chip Select  |
| DC  | Pin 12 (GP9)  | Data/Command |
| SDA | Pin 15 (GP11) | SPI1 TX      |
| SCL | Pin 14 (GP10) | SPI1 SCK     |
| --- | --- | --- |
| GND | Pin 38 (GND)  | Ground       |
| VCC | Pin 36 (3V3)  | 3.3V Power   |
| n/a | Pin 36 (3V3) or Pin 20 (GP15) | BLK/LED (ON/PWM Dimming) |

## MicroPython and Thonny - getting started

The `gc9a01` driver these scripts import is Russ Hughes's C driver compiled
**into** a MicroPython firmware build (with the bitmap fonts frozen in) — it
is *not* something you install from Thonny's package manager.
Setup is: flash that firmware, then run the scripts.

> Flashing this replaces whatever is on the board

1. **Install Thonny**
   - **macOS** - `brew install --cask thonny`
   - **others** - see [thonny.org](https://thonny.org)
2. **Get the firmware** — run [`get_firmware.sh`](get_firmware.sh); it downloads
   `firmware/gc9a01-RPI_PICO.uf2` (MicroPython + the `gc9a01` driver and fonts).
3. **Flash it** — hold **BOOTSEL**, plug in USB-C (mounts as `RPI-RP2`), then
   `cp firmware/gc9a01-RPI_PICO.uf2 /Volumes/RPI-RP2`. The Pico reboots into
   MicroPython.
4. **Connect Thonny** — bottom-right interpreter menu → **MicroPython (Raspberry
   Pi Pico)**, select the Pico's serial port. You should get a `>>>` REPL.
5. **Check the driver is present** — at the REPL type `import gc9a01` (no error
   means it's baked in).
6. **Run a script** — open [`draw_demo.py`](draw_demo.py) or
   [`analog_clock.py`](analog_clock.py) and press **Run** (F5). To autorun on
   boot, save `analog_clock.py` onto the Pico as `main.py`
   (Thonny: *File ▸ Save copy… ▸ Raspberry Pi Pico*).

### Draw Text and Shapes sample

See [`draw_demo.py`](draw_demo.py).

## Tips for Round Screen UI Development
* **Clip Protection**: The pixel coordinates still range from (0,0) to (239,239).
  Remember that the corners are physically cut off.
  Use the circle equation (x-120)² + (y-120)² ≤ 115²
  to ensure your UI elements stay inside the viewing circle.
* **Double Buffering**: If you experience flickering when updating graphics rapidly,
  use the `gc9a01` library's line-buffer capabilities
  or switch to a framework like **LVGL** for complex UI architectures.

## Analog clock

> analog clock - hands minutes-hours - no digits on dial - real time
> seconds as color ring - when reaches 12 - turn off and start anew

The code uses 2D trigonometry to place the hour and minute hands at the current
time. A rainbow ring around the perimeter is the seconds indicator: it adds one
block per second and, on reaching 12 (each minute), blanks the screen and starts
anew. Time comes from the Pico's real-time clock.

### Mathematics and Coordinate System

The display uses a $240 \times 240$ bounding box.
The center point $(X_c, Y_c)$ of the circular watch face is set to $(120, 120)$.

To map angles $\theta$ (measured clockwise from the vertical 12 o'clock position)
into standard Cartesian coordinates $(X, Y)$ for the display, we use
the following parametric equations:

$$X = X_c + L \cdot \sin(\theta)$$
$$Y = Y_c - L \cdot \cos(\theta)$$

Where $L$ represents the length of the hand.
In standard Python/MicroPython math functions, angles must be converted
from degrees to radians using

$\text{radians} = \text{degrees} \cdot \frac{\pi}{180}$.

### MicroPython Analog Clock

See [`analog_clock.py`](analog_clock.py). Run it from *Thonny* (F5);
to autorun on boot, save it on the Pico as `main.py`.

Requires the `gc9a01` firmware flashed first — see the getting-started steps above.

### UI Execution Details

* **Real time**: the loop reads the Pico RTC (`time.localtime()`) and acts only
  when the second changes (polling every 50 ms) — not a fast simulation.
* **Seconds ring**: one rainbow block is added per second (6° each), so the ring
  completes a full $360^\circ$ over a minute.
* **Incremental draw**: only the new arc segment is drawn each second rather than
  repainting the whole ring — that is what keeps it flicker-free.
* **Per-minute reset**: when the second wraps to 0 the screen is blanked, the
  hands are redrawn for the new minute, and the ring restarts from 12.
