"""Analog clock for the GC9A01 round display.

Moving hour/minute hands on a digit-less dial. A rainbow perimeter ring is the
seconds indicator: it fills one block per second and restarts each minute (so no
separate second hand). Runs in real time off the Pico RTC. Run from Thonny (F5);
to autorun on boot, save it on the Pico as main.py. Needs the `gc9a01` firmware
flashed first (see AnalogClock1.md). Wiring: SPI1, matches display-GC9A01.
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

# --- 3. MAIN LOOP (real time; ring = seconds) ---
# The rainbow ring IS the seconds indicator: one block per second, a full turn
# per minute, blanked and restarted each minute -- so no separate second hand,
# and the minute hand isn't duplicated. Hands are redrawn only on the per-minute
# blank, so they never flicker.
#
# Time comes from the Pico RTC via time.localtime(). With no battery/WiFi it
# starts from a default epoch on power-up; let Thonny set it (Tools > Options >
# Interpreter > "Synchronize device's real-time clock") for correct wall time.

def polar(length, deg):
    rad = math.radians(deg)
    return int(CX + length * math.sin(rad)), int(CY - length * math.cos(rad))

def draw_hands(h, m):
    mx, my = polar(LEN_MIN, m * 6)                    # minute hand: 6 deg/min
    hx, hy = polar(LEN_HOUR, (h % 12) * 30 + m * 0.5) # hour hand + smooth drift
    tft.line(CX, CY, mx, my, gc9a01.CYAN)
    tft.line(CX, CY, hx, hy, gc9a01.WHITE)
    tft.fill_circle(CX, CY, 4, gc9a01.WHITE)

prev_sec = -1
prev_min = -1
ring_to = -1            # last second-degree drawn on the ring

while True:
    h, m, s = time.localtime()[3:6]

    if s == prev_sec:
        time.sleep_ms(50)               # poll until the second ticks over
        continue
    prev_sec = s

    # New minute (or first run): turn off, redraw hands, start the ring anew.
    if m != prev_min:
        tft.fill(gc9a01.BLACK)
        draw_hands(h, m)
        prev_min = m
        ring_to = -1

    # Grow the ring up to the current second (incremental -> no repaint flicker).
    for deg in range(ring_to + 1, s * 6 + 1):
        rx, ry = polar(RADIUS, deg)
        tft.fill_rect(rx - 1, ry - 1, 2, 2, get_rainbow_color(deg))
    ring_to = s * 6
