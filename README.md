# BLE Proximity Radar

A handheld Bluetooth proximity finder built with an **ESP32-C3 SuperMini** and a **128x64 I2C OLED** display. It scans nearby BLE devices, smooths RSSI readings with an exponential moving average (EMA), displays a radar UI with a peak marker, and saves locked targets in non-volatile storage (NVS) across reboots.

## Full Model Preview

![BLE Proximity Radar Full Assembly Preview](assets/full_model.png)

## Schematic & PCB Layout

### Schematic Block Diagram

![BLE Proximity Radar Schematic](assets/schematic.png)

### PCB Layout (60×60 mm)

![BLE Proximity Radar PCB Layout](assets/pcb_layout.png)

## Wiring Diagram

![BLE Proximity Radar Wiring Diagram](assets/wiring_diagram.png)

| From | Pin | To | Pin | Notes |
| --- | --- | --- | --- | --- |
| 3.7V LiPo | `+` | TP4056 | `B+` | Battery positive |
| 3.7V LiPo | `-` | TP4056 | `B-` | Battery negative |
| TP4056 | `OUT+` | SW2 (PWR) | Leg 1 | Switched power |
| SW2 (PWR) | Leg 2 | ESP32-C3 SuperMini | `5V` | Main power rail into onboard LDO |
| TP4056 | `OUT-` | ESP32-C3 SuperMini | `GND` | Common ground |
| ESP32-C3 SuperMini | `3V3` | OLED | `VCC` | Regulated 3.3V |
| ESP32-C3 SuperMini | `GND` | OLED | `GND` | Display ground |
| ESP32-C3 SuperMini | `GPIO 5` | OLED | `SDA` | I2C Data (U8g2) |
| ESP32-C3 SuperMini | `GPIO 6` | OLED | `SCL` | I2C Clock (U8g2) |
| ESP32-C3 SuperMini | `GPIO 9` | SW1 (NAV) | Leg 1 | Active LOW (`INPUT_PULLUP`) |
| SW1 (NAV) | Leg 2 | Common GND | `GND` | Navigation button ground |

## Controls

Use **SW1** (external 6×6 mm push button on **GPIO 9**) or the onboard `BOOT` button:

* **1x tap:** Next BLE device
* **2x tap:** Lock onto the current device (saved in NVS) or unlock back to scan mode
* **Hold (\~1 s):** Forget saved target and return to scan mode

Use **SW2** (power button/switch between `OUT+` and `5V`) to turn the device on and off.

## Bill of Materials (BOM)

* **1x** ESP32-C3 SuperMini
* **1x** 128×64 I2C OLED display (U8g2 compatible)
* **1x** 3.7V 500mAh LiPo battery
* **1x** TP4056 USB-C charging module
* **2x** 6×6 mm push buttons (`SW1` NAV on GPIO 9, `SW2` Power on/off)
* **4x** M2 standoffs/screws (for 60×60 mm PCB mounting)

## Repository Structure

```text
ble-radar-submission/
├── README.md
├── assets/
│   ├── full_model.png
│   ├── pcb_layout.png
│   ├── schematic.png
│   └── wiring_diagram.png
├── cad/
│   ├── ble_radar_assembly.scad
│   └── ble_radar_assembly.step
├── pcb/
│   ├── ble-radar-gerbers.zip
│   ├── ble-radar.kicad_pcb
│   ├── ble-radar.kicad_pro
│   └── ble-radar.kicad_sch
└── firmware/
    └── ble_radar_v3.ino
```

## Flashing the Firmware

1. Open **Arduino IDE** with **ESP32** board support and the **U8g2** library installed.
2. Open `firmware/ble_radar_v3.ino`.
3. Select your **ESP32-C3** board and serial port.
4. Upload the sketch.
