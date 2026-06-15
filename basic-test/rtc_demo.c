// RP2040 on-chip RTC set/get demo (datasheet section 4.8 "RTC").
//
// The RP2040 RTC is real hardware, but the Pico has no battery/backup and no
// 32.768 kHz crystal: it is clocked from the system clock domain, so it keeps
// real time only while powered and loses it on power-off. There is no time
// source on the board, so we seed it on boot, then read it back once a second.
//
// SDK: hardware_rtc (rtc_init / rtc_set_datetime / rtc_get_datetime /
// rtc_running, datetime_t). Output: USB CDC serial - see ../SDK.md.

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/rtc.h"
#include "pico/util/datetime.h"

int main(void) {
    stdio_init_all();
    sleep_ms(2000);             // let USB CDC enumerate before first print

    rtc_init();

    // Seed the clock (dotw: 0 = Sunday .. 6 = Saturday).
    datetime_t t = {
        .year  = 2026,
        .month = 6,
        .day   = 15,
        .dotw  = 1,             // Monday
        .hour  = 12,
        .min   = 0,
        .sec   = 0,
    };
    rtc_set_datetime(&t);
    sleep_us(100);              // RTC needs a couple of clocks before a read reflects the set

    char buf[64];
    while (true) {
        datetime_t now;
        rtc_get_datetime(&now);
        datetime_to_str(buf, sizeof(buf), &now);
        printf("%s  (running=%d)\n", buf, rtc_running());
        sleep_ms(1000);
    }
}
