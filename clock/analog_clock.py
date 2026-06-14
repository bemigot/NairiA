"""Analog clock for the GC9A01 round display.

Moving hour/minute hands on a digit-less dial, with a rainbow perimeter ring
that fills with the minutes and resets at 12 o'clock. Run from Thonny (F5); to
autorun on boot, save it on the Pico as main.py. Needs the `micropython-gc9a01`
package (by Russ Hughes). Wiring: see AnalogClock1.md (hardware SPI1, matches
display-GC9A01).
"""

import machine
import gc9a01
import math
import time

# --- 1. HARDWARE INITIALIZATION ---
# Pin configuration - matches the display-GC9A01 wiring (hardware SPI1)
SPI_ID   = 1
PIN_SCK  = 10   # GP10 -> LCD SCL
PIN_MOSI = 11   # GP11 -> LCD SDA
PIN_RST  = 7    # GP7  -> LCD RST
PIN_DC   = 9    # GP9  -> LCD DC
PIN_CS   = 8    # GP8  -> LCD CS

# Initialize SPI bus at 60MHz matching our hardware pins
spi = machine.SPI(SPI_ID, baudrate=60000000, sck=machine.Pin(PIN_SCK), mosi=machine.Pin(PIN_MOSI))

# Initialize GC9A01 driver
tft = gc9a01.GC9A01(
    spi,
    240, 240,
    reset=machine.Pin(PIN_RST, machine.Pin.OUT),
    dc=machine.Pin(PIN_DC, machine.Pin.OUT),
    cs=machine.Pin(PIN_CS, machine.Pin.OUT),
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

# --- 3. MAIN LOOP ---
while True:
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
