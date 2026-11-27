#!/usr/bin/env bash
set -euo pipefail
repo_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
arduino-cli compile --fqbn arduino:avr:mega "$repo_dir/firmware/card_lift_reference"
arduino-cli compile --fqbn arduino:avr:uno "$repo_dir/firmware/scotty_animated"
