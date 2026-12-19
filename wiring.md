# Wiring

Hand-wired prototype with no custom PCB.

| Signal | ESP32-C3 SuperMini | OLED |
| --- | --- | --- |
| Power | 3V3 | VCC |
| Ground | GND | GND |
| Data | GPIO 5 | SDA |
| Clock | GPIO 6 | SCL |

## Controls
- GPIO 9 (BOOT): 1x next target, 2x lock/save to flash, hold ~950 ms forget and return to SCAN.
- Keep GPIO 9 unpressed during power up and flashing.
