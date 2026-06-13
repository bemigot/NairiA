// Basic bring-up + clock verification for the RP2040 board.
//
// Prints the *measured* system/peripheral clocks (RP2040 frequency counter FC0,
// gated against the 12 MHz crystal) and derives the QSPI flash SCK from the live
// SSI baud divider. Answers the MCU/QSPI-frequency TODOs in datasheet/Readme.md.
//
// Output: USB CDC serial. See SDK.md for build/flash/monitor steps.

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "hardware/structs/ssi.h"
#include "hardware/structs/xosc.h"

int main(void) {
    stdio_init_all();

    // On-board LED: visible "it's alive" even before the serial monitor attaches.
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);

    // Give the USB CDC link a moment to enumerate so we don't lose the first lines.
    sleep_ms(3000);

    while (true) {
        gpio_put(PICO_DEFAULT_LED_PIN, 1);

        uint xosc_khz = frequency_count_khz(CLOCKS_FC0_SRC_VALUE_XOSC_CLKSRC);
        uint sys_khz  = frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_SYS);
        uint peri_khz = frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_PERI);
        uint usb_khz  = frequency_count_khz(CLOCKS_FC0_SRC_VALUE_CLK_USB);

        // QSPI/XIP flash clock = clk_sys / SSI baud divider (SCKDV); no FC0 tap.
        uint ssi_div  = ssi_hw->baudr;
        uint qspi_khz = ssi_div ? sys_khz / ssi_div : 0;

        printf("\n--- RP2040 clocks (measured) ---\n");
        printf("xosc      = %u kHz  (crystal, expect ~12000)\n", xosc_khz);
        printf("clk_sys   = %u kHz  (MCU)\n", sys_khz);
        printf("clk_peri  = %u kHz\n", peri_khz);
        printf("clk_usb   = %u kHz  (expect 48000)\n", usb_khz);
        printf("qspi flash= %u kHz  (clk_sys / SCKDV=%u)\n", qspi_khz, ssi_div);

        gpio_put(PICO_DEFAULT_LED_PIN, 0);
        sleep_ms(1000);
    }
}
