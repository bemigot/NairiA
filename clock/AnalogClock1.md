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

> analog clock - hands minutes-hours - no digits on dial - running
> circle color painting - when reaches 12 - turn off and start anew

The code handles 2D trigonometry to draw moving hour and minute hands.
It includes a continuous rainbow-color ring around the perimeter
that completely clears the screen and restarts every time
the hands hit the 12 o'clock mark.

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

* **Simulated time**: the loop advances a counter (`minutes += 1` every ~0.1 s),
  so it runs fast for demonstration — it is *not* driven by a real-time clock.
* **Flicker-free overwrites**: rather than redrawing the whole face each tick
  (slow over SPI), the script caches the previous hand endpoints (`old_hx/hy`,
  `old_mx/my`) and erases just those two lines in black before drawing the new ones.
* **Continuous arc fill**: the ring is redrawn from 0° up to the current minute
  angle each tick, so it sweeps a full $360^\circ$ as the minutes approach 60.
* **Reset at 12**: when `hours == 12 and minutes == 0`, the screen is blanked, the
  hand-tracking variables are reset, and the ring restarts from 12 o'clock.
