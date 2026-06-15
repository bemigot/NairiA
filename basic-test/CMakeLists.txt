cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(basic_test C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(basic_test main.c)

target_link_libraries(basic_test
    pico_stdlib
    hardware_clocks
)

# stdio over USB CDC (not UART) — see SDK.md
pico_enable_stdio_usb(basic_test 1)
pico_enable_stdio_uart(basic_test 0)

# .uf2 + .bin + .hex + .map
pico_add_extra_outputs(basic_test)

# RTC set/get sample (datasheet 4.8) - separate firmware
add_executable(rtc_demo rtc_demo.c)
target_link_libraries(rtc_demo
    pico_stdlib
    hardware_rtc
)
pico_enable_stdio_usb(rtc_demo 1)
pico_enable_stdio_uart(rtc_demo 0)
pico_add_extra_outputs(rtc_demo)
