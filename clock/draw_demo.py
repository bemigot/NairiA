"""GC9A01 round-display draw demo - text and shapes.

MicroPython for Raspberry Pi Pico. Needs the `micropython-gc9a01` package
(by Russ Hughes) installed via Thonny's Package Manager. Wiring: see
AnalogClock1.md (hardware SPI1, matches the display-GC9A01 project).
"""

import machine
import gc9a01
import vga1_8x8 as font  # Standard font included with the gc9a01 library

# Pin configuration - matches the display-GC9A01 wiring (hardware SPI1)
SPI_ID   = 1
PIN_SCK  = 10   # GP10 -> LCD SCL
PIN_MOSI = 11   # GP11 -> LCD SDA
PIN_RST  = 7    # GP7  -> LCD RST
PIN_DC   = 9    # GP9  -> LCD DC
PIN_CS   = 8    # GP8  -> LCD CS

# Initialize SPI with a high clock speed for fast rendering (60MHz max)
spi = machine.SPI(SPI_ID, baudrate=60000000, sck=machine.Pin(PIN_SCK), mosi=machine.Pin(PIN_MOSI))

# Initialize the display driver using matching wiring pins
tft = gc9a01.GC9A01(
    spi,
    240,                 # Width
    240,                 # Height
    reset=machine.Pin(PIN_RST, machine.Pin.OUT),
    dc=machine.Pin(PIN_DC, machine.Pin.OUT),
    cs=machine.Pin(PIN_CS, machine.Pin.OUT),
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
