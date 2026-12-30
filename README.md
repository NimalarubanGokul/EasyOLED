[![Arduino CI](https://github.com/NimalarubanGokul/EasyOLED/actions/workflows/arduino-ci.yml/badge.svg)](https://github.com/NimalarubanGokul/EasyOLED/actions/workflows/arduino-ci.yml)

# EasyOLED

Flicker-free C++ UI wrapper around `Adafruit_SSD1306` and `Adafruit_GFX` for **0.96" / 0.91" I2C SSD1306 OLED displays** on **Arduino Uno/Nano (AVR)**, **ESP32**, **ESP8266**, and **Arduino UNO R4 WiFi**.

Unlike raw `Adafruit_SSD1306`, **EasyOLED** handles partial dirty-box text updates (`writeField()`), rolling sparkline graphs, battery indicators, status pills, batch frame pacing, and scrolling log panels in one line per widget—with **zero heap fragmentation** on AVR.

## Quick Start

```cpp
#include <EasyOLED.h>

EasyOLED oled(128, 64);

void setup() {
  if (!oled.begin(0x3C)) return;
  oled.setBatchMode(true);        // defer I2C pushes until flush()
  oled.setMinRefreshMs(50);       // cap at 20 FPS for fast loops
}

void loop() {
  static float voltage = 7.8f;
  oled.drawHeaderBar("ROVER HUD", "ONLINE");
  oled.writeFieldFloat(voltage, 1, 0, 18, 42, 2);  // flicker-free update
  oled.drawBattery(82, 18, 22, 10, 78, true);
  oled.pushGraphValue(voltage);
  oled.drawGraph(0, 36, 128, 26, 6.0f, 8.4f, true);
  oled.flush();
}
```

## Wiring (I2C SSD1306)

| OLED Pin | Uno / Nano | UNO R4 WiFi | ESP32 | ESP8266 |
|---|---|---|---|---|
| VCC | 5V or 3.3V | 5V or 3.3V | 3.3V | 3.3V |
| GND | GND | GND | GND | GND |
| SDA | A4 | SDA (D14) | GPIO 21 | D2 (GPIO 4) |
| SCL | A5 | SCL (D15) | GPIO 22 | D1 (GPIO 5) |

## Key Features (v2.1.1)

* **Flicker-Free Field Updates:** `writeField()`, `writeFieldFloat()` clear only the exact bounding box of the field before redrawing—no full-screen `clear()` flash.
* **Live Rolling Sparkline Graphs:** `pushGraphValue()`, `drawGraph()`, `clearGraph()` using a fixed 32-point ring buffer (AVR-safe).
* **Dashboard Widgets:** `drawBattery()`, `drawStatusPill()`, `drawProgressBar()`, `drawHeaderBar()`, outlined/filled `drawBox()`.
* **Frame Pacing & Batching:** `setBatchMode()`, `setMinRefreshMs()`, `flush()`, `setAutoDisplay()`.
* **Mini Scrolling Log Console:** `pushLog()`, `pushLogf()`, `drawLogPanel()`, `clearLogs()`.
* **Multi-Bus & Escape Hatch:** `beginOnBus(addr, &Wire1, rstPin)` and `raw()` for direct `Adafruit_SSD1306` access.

## Dependencies

Install from the Arduino Library Manager:
* **Adafruit GFX Library**
* **Adafruit SSD1306**

## Authors

* **Nimalaruban Gokul** (Maintainer)
* **Deevesh Venkatesh**

## License

[MIT](LICENSE)
