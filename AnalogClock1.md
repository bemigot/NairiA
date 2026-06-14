## Hardware Wiring (SPI0)

This wiring uses the primary hardware SPI0 bus on the Pico.
Ensure your display module has a 3.3V-compatible logic level.

| LCD | Pico Pin      | Function |
| --- | ------------- | -------- |
| GND | Pin 38 (GND)  | Ground   |
| VCC | Pin 36 (3V3)  | 3.3V Power     |
| SCL | Pin 24 (GP18) | SPI0 SCK       |
| SDA | Pin 25 (GP19) | SPI0 TX (MOSI) |
| RST | Pin 16 (GP12) | Reset          |
| DC  | Pin 17 (GP13) | Data/Command   |
| CS  | Pin 22 (GP17) | Chip Select    |
| BLK / LED | Pin 36 (3V3) or Pin 20 (GP15) | Backlight (ON/PWM Dimming) |

## MicroPython / Thonny

The standard MicroPython `framebuf` library does not natively include GC9A01 drivers,
so use a high-performance C-optimized driver.
1. Open Thonny IDE
2. Go to **Tools** > **Manage Packages...**
3. Search for and install `micropython-gc9a01` (by Russ Hughes)

### Draw Text and Shapes sample

```python
import machine
import gc9a01
import vga1_8x8 as font  # Standard font included with the gc9a01 library

# Initialize SPI0 with a high clock speed for fast rendering (60MHz max)
spi = machine.SPI(0, baudrate=60000000, sck=machine.Pin(18), mosi=machine.Pin(19))

# Initialize the display driver using matching wiring pins
tft = gc9a01.GC9A01(
    spi,
    240,                 # Width
    240,                 # Height
    reset=machine.Pin(12, machine.Pin.OUT),
    dc=machine.Pin(13, machine.Pin.OUT),
    cs=machine.Pin(17, machine.Pin.OUT),
    rotation=0           # Adjust (0-3) if your screen orientation is upside down
)

tft.init()

# Define 16-bit RGB565 colors
BLACK = gc9a01.BLACK
WHITE = gc9a01.WHITE
RED   = gc9a01.RED
BLUE  = gc9a01.BLUE

# Clear screen to black
tft.fill(BLACK)

# Draw layout elements
tft.circle(120, 120, 115, RED)       # Outer bounding circle of the round face
tft.fill_rect(80, 100, 80,0, BLUE) # Background box for text

# Write text inside the box (Centered at X: 92, Y: 116)
tft.text(font, "PICO", 92, 116, WHITE, BLUE)
```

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

Save the script below as main.py on your Raspberry Pi Pico using *Thonny*.

Ensure you have installed the `micropython-gc9a01` library package
via Thonny's Package Manager beforehand.

```python
import machine
import gc9a01
import math
import time

# --- 1. HARDWARE INITIALIZATION ---
# Initialize SPI0 bus at 60MHz matching our hardware pins
spi = machine.SPI(0, baudrate=60000000, sck=machine.Pin(18), mosi=machine.Pin(19))

# Initialize GC9A01 driver
tft = gc9a01.GC9A01(
    spi,
    240, 240,
    reset=machine.Pin(12, machine.Pin.OUT),
    dc=machine.Pin(13, machine.Pin.OUT),
    cs=machine.Pin(17, machine.Pin.OUT),
    rotation=0
)
tft.init()

# --- 2. CONFIGURATION & CONSTANTS ---
CX, CY = 120, 120       # Center coordinates of the round screen
DIAMETER = 240
RADIUS = 115            # Perimeter ring radius
LEN_HOUR = 50           # Length of Hour Hand
LEN_MIN = 85            # Length of Minute Hand

# Color definition helper (converts 0-255 RGB to 16-bit RGB565)
def rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

# Generate a basic color wheel cycle for the running ring
def get_rainbow_color(angle_deg):
    pos = int((angle_deg / 360) * 255) & 255
    if pos < 85:
        return rgb565(pos * 3, 255 - pos * 3, 0)
    elif pos < 170:
        pos -= 85
        return rgb565(255 - pos * 3, 0, pos * 3)
    else:
        pos -= 170
        return rgb565(0, pos * 3, 255 - pos * 3)

# Clear screen initialization
tft.fill(gc9a01.BLACK)

# Mock standard start time variables (Starting just before 12:00 for verification)
hours = 11
minutes = 58

# Global tracking variables for overwriting old hands
old_hx, old_hy = CX, CY
old_mx, old_my = CX, CY

# --- 3. MAIN LOOP ---while True:
    # A. Check for midnight/noon reset condition
    if hours == 12 and minutes == 0:
        tft.fill(gc9a01.BLACK) # Turn off all screen elements instantly
        time.sleep(1.0)        # Short pause while blank
        hours = 0              # Reset to 0 (will render as 12 o'clock position)
        old_hx, old_hy = CX, CY
        old_mx, old_my = CX, CY

    # B. Calculate angles in degrees (0 degrees = 12 o'clock)
    # Minute hand: 6 degrees per minute
    min_deg = minutes * 6
    # Hour hand: 30 degrees per hour + 0.5 degrees per minute for smooth drift
    hour_deg = (hours % 12) * 30 + (minutes * 0.5)

    # C. Convert polar angles to XY coordinate endpoints
    min_rad = math.radians(min_deg)
    mx = int(CX + LEN_MIN * math.sin(min_rad))
    my = int(CY - LEN_MIN * math.cos(min_rad))

    hour_rad = math.radians(hour_deg)
    hx = int(CX + LEN_HOUR * math.sin(hour_rad))
    hy = int(CY - LEN_HOUR * math.cos(hour_rad))

    # D. Erase previous hands (Draw over old coordinates in BLACK)
    if (old_mx, old_my) != (CX, CY):
        tft.line(CX, CY, old_mx, old_my, gc9a01.BLACK)
    if (old_hx, old_hy) != (CX, CY):
        tft.line(CX, CY, old_hx, old_hy, gc9a01.BLACK)

    # E. Draw running perimeter ring arc mapped to current minute progress
    # Redraws the circle segments up to the current point with dynamic coloring
    for deg in range(0, min_deg + 1):
        rad = math.radians(deg)
        rx = int(CX + RADIUS * math.sin(rad))
        ry = int(CY - RADIUS * math.cos(rad))
        # Draw small 2x2 blocks to make the ring thicker and highly visible
        ring_color = get_rainbow_color(deg)
        tft.fill_rect(rx - 1, ry - 1, 2, 2, ring_color)

    # F. Draw new hands (Minutes = Cyan, Hours = White)
    tft.line(CX, CY, mx, my, gc9a01.CYAN)
    tft.line(CX, CY, hx, hy, gc9a01.WHITE)
    
    # Draw a center pin hub to hide line convergence artifacts
    tft.fill_circle(CX, CY, 4, gc9a01.WHITE)

    # G. Cache current coordinates to erase them cleanly on the next frame loop
    old_hx, old_hy = hx, hy
    old_mx, old_my = mx, my

    # H. Advance clock simulation time tracking
    time.sleep(0.1) # Fast simulation tick rate
    minutes += 1
    if minutes >= 60:
        minutes = 0
        hours += 1
        if hours > 12:
            hours = 1
```

### UI Execution Details

* Flicker-Free Overwrites: Instead of rewriting the entire display area every tick (which introduces significant pixel lag over SPI buses), the script tracks old_hx/y positions and specifically targets the previous coordinate configurations with fine BLACK line erasures before rendering the updated positions.
* Continuous Arc Fill: The ring painting mechanism increments its angle boundary linked with the minutes. As the minutes creep closer to 60, the colored arc completes a full $360^\circ$ circle sweep.
* Automatic Recycle Mechanism: The absolute block checking clause if hours == 12 and minutes == 0: catches the 12 o'clock cross-over point, purges all local pixel buffers back to zero, and instantly spins up the color painting engine back from the 12 o'clock zenith.
