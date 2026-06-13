#include "gc9a01.h"
#include "pico/stdlib.h"

// DC low = command, DC high = data. CS is held by us around each transfer.
static inline void cs_low(void)  { gpio_put(GC9A01_PIN_CS, 0); }
static inline void cs_high(void) { gpio_put(GC9A01_PIN_CS, 1); }

static void write_cmd(uint8_t cmd) {
    gpio_put(GC9A01_PIN_DC, 0);
    cs_low();
    spi_write_blocking(GC9A01_SPI_PORT, &cmd, 1);
    cs_high();
}

static void write_data(const uint8_t *data, size_t len) {
    gpio_put(GC9A01_PIN_DC, 1);
    cs_low();
    spi_write_blocking(GC9A01_SPI_PORT, data, len);
    cs_high();
}

// Init table: {cmd, arg_count, args...}. arg_count == 0xFF marks end.
// Canonical GC9A01 power-on sequence (vendor "secret" registers + gamma).
static const uint8_t INIT_SEQ[] = {
    0xEF, 0,
    0xEB, 1, 0x14,
    0xFE, 0,
    0xEF, 0,
    0xEB, 1, 0x14,
    0x84, 1, 0x40,
    0x85, 1, 0xFF,
    0x86, 1, 0xFF,
    0x87, 1, 0xFF,
    0x88, 1, 0x0A,
    0x89, 1, 0x21,
    0x8A, 1, 0x00,
    0x8B, 1, 0x80,
    0x8C, 1, 0x01,
    0x8D, 1, 0x01,
    0x8E, 1, 0xFF,
    0x8F, 1, 0xFF,
    0xB6, 2, 0x00, 0x20,
    0x36, 1, 0x08,             // MADCTL: BGR
    0x3A, 1, 0x05,             // COLMOD: 16 bits/pixel (RGB565)
    0x90, 4, 0x08, 0x08, 0x08, 0x08,
    0xBD, 1, 0x06,
    0xBC, 1, 0x00,
    0xFF, 3, 0x60, 0x01, 0x04,
    0xC3, 1, 0x13,
    0xC4, 1, 0x13,
    0xC9, 1, 0x22,
    0xBE, 1, 0x11,
    0xE1, 2, 0x10, 0x0E,
    0xDF, 3, 0x21, 0x0C, 0x02,
    0xF0, 6, 0x45, 0x09, 0x08, 0x08, 0x26, 0x2A,   // gamma 1
    0xF1, 6, 0x43, 0x70, 0x72, 0x36, 0x37, 0x6F,   // gamma 2
    0xF2, 6, 0x45, 0x09, 0x08, 0x08, 0x26, 0x2A,   // gamma 3
    0xF3, 6, 0x43, 0x70, 0x72, 0x36, 0x37, 0x6F,   // gamma 4
    0xED, 2, 0x1B, 0x0B,
    0xAE, 1, 0x77,
    0xCD, 1, 0x63,
    0x70, 9, 0x07, 0x07, 0x04, 0x0E, 0x0F, 0x09, 0x07, 0x08, 0x03,
    0xE8, 1, 0x34,             // frame rate
    0x62, 12, 0x18, 0x0D, 0x71, 0xED, 0x70, 0x70, 0x18, 0x0F, 0x71, 0xEF, 0x70, 0x70,
    0x63, 12, 0x18, 0x11, 0x71, 0xF1, 0x70, 0x70, 0x18, 0x13, 0x71, 0xF3, 0x70, 0x70,
    0x64, 7, 0x28, 0x29, 0xF1, 0x01, 0xF1, 0x00, 0x07,
    0x66, 10, 0x3C, 0x00, 0xCD, 0x67, 0x45, 0x45, 0x10, 0x00, 0x00, 0x00,
    0x67, 10, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x01, 0x54, 0x10, 0x32, 0x98,
    0x74, 7, 0x10, 0x85, 0x80, 0x00, 0x00, 0x4E, 0x00,
    0x98, 2, 0x3E, 0x07,
    0x35, 0,                   // tearing effect line on
    0x21, 0,                   // display inversion on (IPS panel)
    0xFF, 0xFF                 // end marker
};

static void run_init_seq(void) {
    const uint8_t *p = INIT_SEQ;
    while (!(p[0] == 0xFF && p[1] == 0xFF)) {
        uint8_t cmd = *p++;
        uint8_t n   = *p++;
        write_cmd(cmd);
        if (n) {
            write_data(p, n);
            p += n;
        }
    }
}

void gc9a01_init(void) {
    spi_init(GC9A01_SPI_PORT, GC9A01_SPI_HZ);
    gpio_set_function(GC9A01_PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(GC9A01_PIN_MOSI, GPIO_FUNC_SPI);

    gpio_init(GC9A01_PIN_CS);  gpio_set_dir(GC9A01_PIN_CS, GPIO_OUT);  gpio_put(GC9A01_PIN_CS, 1);
    gpio_init(GC9A01_PIN_DC);  gpio_set_dir(GC9A01_PIN_DC, GPIO_OUT);
    gpio_init(GC9A01_PIN_RST); gpio_set_dir(GC9A01_PIN_RST, GPIO_OUT);
    gpio_init(GC9A01_PIN_BL);  gpio_set_dir(GC9A01_PIN_BL, GPIO_OUT);

    // Hardware reset pulse.
    gpio_put(GC9A01_PIN_RST, 1); sleep_ms(50);
    gpio_put(GC9A01_PIN_RST, 0); sleep_ms(50);
    gpio_put(GC9A01_PIN_RST, 1); sleep_ms(120);

    run_init_seq();

    write_cmd(0x11);            // sleep out
    sleep_ms(120);
    write_cmd(0x29);            // display on
    sleep_ms(20);

    gpio_put(GC9A01_PIN_BL, 1); // backlight on
}

void gc9a01_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    uint8_t buf[4];

    write_cmd(0x2A);                       // column address set
    buf[0] = x0 >> 8; buf[1] = x0 & 0xFF;
    buf[2] = x1 >> 8; buf[3] = x1 & 0xFF;
    write_data(buf, 4);

    write_cmd(0x2B);                       // row address set
    buf[0] = y0 >> 8; buf[1] = y0 & 0xFF;
    buf[2] = y1 >> 8; buf[3] = y1 & 0xFF;
    write_data(buf, 4);

    write_cmd(0x2C);                       // memory write
}

void gc9a01_write_pixels(const uint16_t *pixels, uint32_t count) {
    // GC9A01 expects big-endian RGB565; the SPI bus is byte-oriented and the
    // RP2040 is little-endian, so send each pixel high byte first.
    gpio_put(GC9A01_PIN_DC, 1);
    cs_low();
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t hl[2] = { (uint8_t)(pixels[i] >> 8), (uint8_t)(pixels[i] & 0xFF) };
        spi_write_blocking(GC9A01_SPI_PORT, hl, 2);
    }
    cs_high();
}

void gc9a01_fill(uint16_t color) {
    // One row buffer, blasted HEIGHT times — avoids a full 113 KB framebuffer.
    static uint16_t row[GC9A01_WIDTH];
    for (int x = 0; x < GC9A01_WIDTH; ++x) row[x] = color;

    gc9a01_set_window(0, 0, GC9A01_WIDTH - 1, GC9A01_HEIGHT - 1);
    for (int y = 0; y < GC9A01_HEIGHT; ++y) gc9a01_write_pixels(row, GC9A01_WIDTH);
}
