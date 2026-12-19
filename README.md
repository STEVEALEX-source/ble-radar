# BLE Proximity Radar

Hand-wired Bluetooth LE signal finder built on an ESP32-C3 SuperMini and a U8g2 OLED display.

## Features
- Scans nearby BLE advertisements and ranks them by smoothed RSSI (EMA filter).
- Renders a live radar scope, proximity bar, peak RSSI marker, and rough distance estimate.
- Saves a locked target MAC address to NVS flash so reboots stay in LOCK mode.
- Responsive non-blocking BOOT button (GPIO 9) handling during scans: 1x next, 2x lock/unlock, hold (~950 ms) forget.

## Limitations
- Single antenna cannot give true compass direction, only hot/cold proximity.
- Phones and earbuds often rotate BLE MAC addresses, so locking works best on static beacons.
- Distance in meters is a rough RSSI estimate.

## Repository Layout
- `firmware/ble_radar_v3.ino`
- `wiring.md`
- `bom.csv`
- `hardware/pinout.txt`
- `assets/` (add `oled-radar.jpg` and `wiring.jpg`)
