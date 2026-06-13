// GC9A01 round-display bring-up: cycle full-screen colors so we can confirm
// wiring, init sequence, and color order at a glance. LED + USB serial give a
// heartbeat independent of the panel (so a black screen vs. dead board is
// distinguishable). See SDK.md for build/flash/monitor steps.

#include <stdio.h>
#include "pico/stdlib.h"
#include "gc9a01.h"

int main(void) {
    stdio_init_all();

    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    gc9a01_init();

    const uint16_t colors[] = {
        GC9A01_RED, GC9A01_GREEN, GC9A01_BLUE, GC9A01_WHITE, GC9A01_BLACK,
    };
    const char *names[] = { "RED", "GREEN", "BLUE", "WHITE", "BLACK" };
    const int n = sizeof(colors) / sizeof(colors[0]);

    int i = 0;
    while (true) {
        gpio_put(PICO_DEFAULT_LED_PIN, 1);
        gc9a01_fill(colors[i]);
        printf("fill %s (0x%04X)\n", names[i], colors[i]);
        gpio_put(PICO_DEFAULT_LED_PIN, 0);

        i = (i + 1) % n;
        sleep_ms(1000);
    }
}
