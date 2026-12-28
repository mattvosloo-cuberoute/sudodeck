#!/usr/bin/env bash
# Builds the Bluetooth firmware with the weather screen. On Windows, run it in Git Bash.
# Output: firmware/build/sudodeck-weather-app.bin (flash at 0x10000, keeps your layout)
set -euo pipefail
DIR="$(cd "$(dirname "$0")" && pwd)"
CLI="${ARDUINO_CLI:-arduino-cli}"
SK="$DIR/firmware/build/weather"

# firmware/ holds two sketches, and Arduino would merge them, so build from a copy
rm -rf "$SK"
mkdir -p "$SK"
cp "$DIR/firmware/firmware.ino" "$SK/weather.ino"
cp "$DIR/firmware/logo_img.h" "$DIR/firmware/weather.h" "$DIR/firmware/build_opt.h" "$SK/"

"$CLI" compile -b esp32:esp32:jczn_2432s028r:PartitionScheme=no_ota --output-dir "$SK/out" "$SK"
cp "$SK/out/weather.ino.bin" "$DIR/firmware/build/sudodeck-weather-app.bin"
echo "Built firmware/build/sudodeck-weather-app.bin"
