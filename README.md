# MazdaLink

ESP32-only open-source Wi-Fi diagnostics for legacy Mazda ECUs. Target: ESP32-WROOM-32 DevKit.

## Status
Bench-only experimental framework. No ECU compatibility validated; vehicle I/O disabled. Never connect raw vehicle signals to GPIO.

## Build
`pio run -e esp32dev`

## Goals
FEN decoding, passive capture, validated read-only serial probes, adaptive telemetry and offline dashboard. See docs/protocol-evidence.md and docs/hardware.md.
