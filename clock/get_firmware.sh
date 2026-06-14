#!/usr/bin/env bash
# Fetch the MicroPython firmware that has Russ Hughes's GC9A01 C driver + fonts
# baked in (russhughes/gc9a01_mpy). Flash the resulting .uf2 to run the
# MicroPython display/clock scripts in this folder.
#
# Usage: ./get_firmware.sh [BOARD]   (BOARD defaults to RPI_PICO)
set -euo pipefail

BOARD="${1:-RPI_PICO}"
REPO="russhughes/gc9a01_mpy"
URL="https://raw.githubusercontent.com/${REPO}/main/firmware/${BOARD}/firmware.uf2"
OUT_DIR="$(cd "$(dirname "$0")" && pwd)/firmware"
OUT="${OUT_DIR}/gc9a01-${BOARD}.uf2"

mkdir -p "$OUT_DIR"
echo "Downloading ${BOARD} firmware..."
echo "  $URL"
curl -fSL "$URL" -o "$OUT"

# Sanity check: a UF2 file begins with the magic bytes "UF2\n" (0x55 46 32 0A).
magic=$(head -c 4 "$OUT" | xxd -p)
if [ "$magic" != "5546320a" ]; then
    echo "ERROR: '$OUT' is not a valid UF2 (magic=$magic). Check the board name." >&2
    exit 1
fi

size=$(wc -c < "$OUT" | tr -d ' ')
echo "OK: saved $OUT (${size} bytes)"
echo
echo "Next: hold BOOTSEL, plug in USB-C (mounts as RPI-RP2), then:"
echo "  cp \"$OUT\" /Volumes/RPI-RP2"
echo "The Pico reboots into MicroPython with the gc9a01 driver available."
