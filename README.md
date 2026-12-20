# BLE Proximity Radar

A small handheld Bluetooth finder made with an ESP32 C3 SuperMini and a 128x64 OLED screen. It scans nearby BLE devices, smooths out jumpy signal numbers, shows a radar screen with a peak marker, and remembers a locked device even after you unplug it.

## Build Photos

![Build Photo 1](assets/17976838734756738482770325167236.jpg) ![Build Photo 2](assets/17976838912697527294359299157464.jpg)

## CAD & PCB Layout

* **3D Assembly (STEP):** [cad/ble_radar_assembly.step](cad/ble_radar_assembly.step)
* **Source CAD (OpenSCAD):** [cad/ble_radar_assembly.scad](cad/ble_radar_assembly.scad)
* **PCB Layout (KiCad):** [pcb/ble-radar.kicad_pcb](pcb/ble-radar.kicad_pcb)
* **Schematic (KiCad):** [pcb/ble-radar.kicad_sch](pcb/ble-radar.kicad_sch)
* **KiCad Project:** [pcb/ble-radar.kicad_pro](pcb/ble-radar.kicad_pro)
* **Gerbers (ZIP):** [pcb/ble-radar-gerbers.zip](pcb/ble-radar-gerbers.zip)

## Full Model Preview

![Full Assembly Preview](assets/full_model.png)

## Schematic & PCB

![Schematic Diagram](assets/schematic.png) ![PCB Layout](assets/pcb_layout.png)

## Wiring Diagram

![Wiring Diagram](assets/wiring_diagram.png)

## How It Works

* Scans and ranks: Looks for nearby BLE broadcasts and sorts them by smoothed signal strength.
* Smoothing (EMA): Blends new and old RSSI values so the bar does not bounce around every second.
* Saved lock (NVS): Stores the locked MAC address and name in flash memory so reboots stay in LOCK mode.
* Button checks: Reads the BOOT button before and after scans so taps still register.
* Cleanup: Drops devices not seen for 15 seconds and marks a target as LOST after 6 seconds.

## Controls

Use the onboard BOOT button or external SW1 navigation button on GPIO 9:

* 1x tap: Switch to the next device.
* 2x tap: Lock onto the current device and save it, or unlock back to scanning.
* Hold (\~1 second): Forget the saved device and go back to SCAN.

Use SW2 (power button/switch) between battery OUT+ and ESP32-C3 5V to turn the device on and off.

Do not hold BOOT while plugging in USB or flashing unless you need manual bootloader mode.

## Wiring

| Signal | From | To | Role |
| --- | --- | --- | --- |
| VCC | ESP32-C3 3V3 | OLED VCC | Power |
| GND | ESP32-C3 GND | OLED GND | Ground |
| SDA | ESP32-C3 GPIO 5 | OLED SDA | I2C data |
| SCL | ESP32-C3 GPIO 6 | OLED SCL | I2C clock |
| NAV | ESP32-C3 GPIO 9 | SW1 Leg 1 (Leg 2 to GND) | Navigation button |
| BAT+ / BAT- | 3.7V LiPo | TP4056 B+ / B- | Battery charging |
| PWR | TP4056 OUT+ | SW2 -> ESP32-C3 5V | On/off power switch |
| GND | TP4056 OUT- | ESP32-C3 GND | Common ground |

## Parts

* ESP32 C3 SuperMini (1x)
* 128x64 OLED display (1x, U8g2 I2C)
* 3.7V 500mAh LiPo battery (1x)
* TP4056 USB-C charging module (1x)
* 2x momentary/latching buttons (SW1 NAV, SW2 PWR)
* Jumper wires or solder

## Flash Steps

1. Open Arduino IDE with ESP32 board support and the U8g2 library installed.
2. Open `firmware/ble_radar_v3.ino`.
3. Pick your ESP32 C3 board and port.
4. Double check 3V3, GND, GPIO 5, and GPIO 6.
5. Upload the sketch.

## Repository Files

* `README.md`
* `bom.csv`
* `wiring.md`
* `firmware/ble_radar_v3.ino`
* `hardware/pinout.txt`
* [`cad/ble_radar_assembly.step`](cad/ble_radar_assembly.step)
* [`cad/ble_radar_assembly.scad`](cad/ble_radar_assembly.scad)
* [`pcb/ble-radar-gerbers.zip`](pcb/ble-radar-gerbers.zip)
* [`pcb/ble-radar.kicad_pro`](pcb/ble-radar.kicad_pro), [`pcb/ble-radar.kicad_sch`](pcb/ble-radar.kicad_sch), [`pcb/ble-radar.kicad_pcb`](pcb/ble-radar.kicad_pcb)
* `assets/full_model.png`, `assets/schematic.png`, `assets/pcb_layout.png`, `assets/wiri
