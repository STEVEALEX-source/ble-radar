# BLE Proximity Radar

A small handheld Bluetooth finder made with an ESP32 C3 SuperMini and a 128x64 OLED screen. It scans nearby BLE devices, smooths out jumpy signal numbers, shows a radar screen with a peak marker, and remembers a locked device even after you unplug it.

## How It Works

* Scans and ranks: Looks for nearby BLE broadcasts and sorts them by smoothed signal strength.
* Smoothing (EMA): Blends new and old RSSI values so the bar does not bounce around every second.
* Saved lock (NVS): Stores the locked MAC address and name in flash memory so reboots stay in LOCK mode.
* Button checks: Reads the BOOT button before and after scans so taps still register.
* Cleanup: Drops devices not seen for 15 seconds and marks a target as LOST after 6 seconds.

## Controls

Use the onboard BOOT button on GPIO 9:

* 1x tap: Switch to the next device.
* 2x tap: Lock onto the current device and save it, or unlock back to scanning.
* Hold (~1 second): Forget the saved device and go back to SCAN.

Do not hold BOOT while plugging in USB or flashing unless you need manual bootloader mode.

## Wiring

Built with direct jumper wires on a small prototype setup.

| OLED Pin | ESP32 C3 SuperMini | Role |
| --- | --- | --- |
| VCC | 3V3 | Power |
| GND | GND | Ground |
| SDA | GPIO 5 | I2C data |
| SCL | GPIO 6 | I2C clock |

The sketch uses software I2C (U8G2_SSD1306_128X64_NONAME_F_SW_I2C), so GPIO 5 and GPIO 6 are what this build uses.

## Parts

* ESP32 C3 SuperMini (1x): Board with BLE, flash storage, and BOOT button.
* 128x64 OLED display (1x): I2C screen supported by U8g2.
* Jumper wires or solder (1x): For connecting power, ground, and I2C lines.

## Screen Guide

* Top bar: Shows SCAN or LOCK, target index (like 1/5), and quick button hints.
* Left circle: Radar rings, moving sweep line, and a dot closer to the center as signal gets stronger.
* Right side: Device name or last MAC chunk, dBm and percent reading, rough meters, and a bar with a vertical peak tick.

## Flash Steps

1. Open Arduino IDE with ESP32 board support and the U8g2 library installed.
2. Open firmware/ble_radar_v3.ino.
3. Pick your ESP32 C3 board and port.
4. Double check 3V3, GND, GPIO 5, and GPIO 6.
5. Upload the sketch.

## Files

ble-radar/
  README.md
  bom.csv
  wiring.md
  hardware/
    pinout.txt
  firmware/
    ble_radar_v3.ino
  assets/

## Good to Know

* Distance is a guess: Walls, pockets, and your body change RSSI, so meters are only a rough hint.
* No direction arrow: One antenna tells you warmer or colder, not left or right.
* Rotating MACs: Phones and earbuds change addresses often, so locking works best on beacons or tags with steady IDs.
* Scan pause: Each scan still takes about a second, so quick taps right mid scan can feel slightly delayed.

## Quick Fixes

* Screen stays black: Recheck 3V3 and GND, swap SDA/SCL only if miswired, and confirm the display is I2C.
* Won't upload: Try a data capable USB cable and reconnect the board.
* Wrong target on boot: Hold BOOT for about a second to clear the saved target.
