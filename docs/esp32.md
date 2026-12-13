# ESP32 prototype

Use classic ESP32-WROOM-32 DevKit, preferably 38-pin. Build with `pio run -e esp32dev`; upload with `pio run -e esp32dev -t upload`; monitor at 115200 baud. USB bench power only until vehicle interface is verified. Connect to MazdaLink Wi-Fi using the password printed on serial, then visit http://192.168.4.1. All data is simulated and vehicle I/O disabled.

See [hardware design](hardware.md) for provisional pin allocation and electrical validation gates. GPIO inputs are 3.3V only. UART2 uses RX16/TX17 on WROOM modules; never connect directly to vehicle signals. Keep TX physically disabled at reset. No ESP8266 or Uno targets.
