#!/usr/bin/env bash
set -euo pipefail
command -v arduino-cli >/dev/null || { echo "Install Arduino CLI first: https://arduino.github.io/arduino-cli/latest/installation/" >&2; exit 1; }
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli lib install 'Servo@1.3.0' 'VL53L0X@1.3.1' 'U8g2@2.36.19'
