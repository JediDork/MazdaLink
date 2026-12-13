# MazdaLink

Open-source Wi-Fi diagnostics and telemetry for legacy Mazda ECUs, targeting ESP8266 and ESP32.

## Status
Experimental foundation; no ECU compatibility has been validated. Do not connect GPIO directly to vehicle wiring. Use protected automotive interfaces and conduct initial tests with engine stopped.

## Goals
- Decode legacy FEN fault pulses.
- Detect supported protocols using passive capture first, then explicitly enabled, documented read-only probes.
- Investigate MEN and proprietary K-Line live data.
- Serve an offline dashboard and export raw captures.

## Build
Install PlatformIO and run `pio run` from the repository root once the firmware foundation is present.

## Contributing
Submit anonymized captures with ECU part number, market, engine, pin labels and measurement setup. Never include VIN or credentials. Document sources and licenses for protocol implementations.

## Roadmap
Protected hardware, pulse capture, validated protocol drivers, telemetry dashboard, hardware testing and public release.
