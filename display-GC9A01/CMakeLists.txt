cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(display_gc9a01 C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(display_gc9a01 main.c gc9a01.c)

target_link_libraries(display_gc9a01
    pico_stdlib
    hardware_spi
)

# stdio over USB CDC (not UART) — see SDK.md
pico_enable_stdio_usb(display_gc9a01 1)
pico_enable_stdio_uart(display_gc9a01 0)

pico_add_extra_outputs(display_gc9a01)
