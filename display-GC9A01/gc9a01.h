// Minimal GC9A01 driver — 1.28" 240x240 round IPS LCD over 4-wire SPI.
//
// Display-only (no MISO/read-back). Edit the pin/SPI defines below to match
// your wiring; defaults follow the common Waveshare 1.28" LCD module mapping
// on SPI1.

#ifndef GC9A01_H
#define GC9A01_H

#include <stdint.h>
#include "hardware/spi.h"

// ---- Wiring (edit to taste) ----------------------------------------------
// Control block (RST/CS/DC) on GP7/8/9 — contiguous, just above the SPI1 pair,
// matching the module's pin order. See Readme.md wiring table.
#define GC9A01_SPI_PORT spi1
#define GC9A01_PIN_RST   7   // reset
#define GC9A01_PIN_CS    8   // chip select
#define GC9A01_PIN_DC    9   // data/command
#define GC9A01_PIN_SCK  10   // SPI1 SCK  (module: SCL/CLK)
#define GC9A01_PIN_MOSI 11   // SPI1 TX   (module: SDA/DIN/MOSI)
#define GC9A01_PIN_BL   13   // backlight (drive high = on; unused on 7-pin modules)

// SPI clock. Peripheral max is clk_sys/2 (62.5 MHz @125 MHz). 40 MHz is a safe
// default for jumper-wire setups; bump toward 62500000 once stable.
#define GC9A01_SPI_HZ   (40 * 1000 * 1000)

#define GC9A01_WIDTH   240
#define GC9A01_HEIGHT  240

// RGB565 helper.
#define GC9A01_RGB(r, g, b) \
    ((uint16_t)(((r) & 0xF8) << 8 | ((g) & 0xFC) << 3 | ((b) & 0xF8) >> 3))

// A few common colors.
#define GC9A01_BLACK 0x0000
#define GC9A01_WHITE 0xFFFF
#define GC9A01_RED   0xF800
#define GC9A01_GREEN 0x07E0
#define GC9A01_BLUE  0x001F

// Bring up SPI, pins, reset the panel and run the init sequence. Backlight on.
void gc9a01_init(void);

// Set the active draw window (inclusive coords) and leave the panel ready to
// receive pixel data via gc9a01_write_pixels().
void gc9a01_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

// Stream `count` RGB565 pixels into the current window.
void gc9a01_write_pixels(const uint16_t *pixels, uint32_t count);

// Fill the whole screen with one color.
void gc9a01_fill(uint16_t color);

#endif // GC9A01_H
