# EasyOLED

**EasyOLED** is a lightweight wrapper around `Adafruit_SSD1306` and `Adafruit_GFX` that simplifies drawing text, numbers, shapes, progress bars, headers, and scrolling log panels on I2C SSD1306 OLED displays.

Version **2.0.0** is fully backward-compatible with **v1.0.3** while adding **batch rendering**, **refresh throttling**, **text alignment**, **UI widgets**, and a **compact log console**.

## What's New in v2.0.0

* **Batch rendering & frame pacing:** Defer I2C screen updates with batch mode, manual flushing, and minimum refresh intervals to avoid slowing down fast loops (such as Wi-Fi, ESP-NOW, or OTA tasks).

* **Text alignment & formatting:** Built-in left, center, and right alignment, integer and C-string overloads, fixed-decimal float printing, and `printf`-style formatting.

* **UI widgets:** Filled or unfilled boxes, horizontal progress bars, and inverted header bars with optional right-aligned status tags.

* **Mini scrolling log buffer:** A compact ring buffer for storing and displaying recent status messages inside a bordered panel.

* **Multi-bus support:** Initialize displays on custom I2C buses with an optional reset pin.

* **Direct escape hatch:** Access the underlying `Adafruit_SSD1306` instance whenever you need full Adafruit GFX control.

## Dependencies

Install these libraries from the Arduino Library Manager:

* **Adafruit GFX Library**

* **Adafruit SSD1306**

## API Overview

* **Initialization:** Create a display instance, start it on the default `Wire` bus, or initialize it on a specific `TwoWire` bus with an optional reset pin.

* **Frame Control & Batching:** Clear the buffer, toggle auto-display or batch mode, throttle refresh intervals, manually flush frames, or access the raw Adafruit driver.

* **Text & Numbers:** Print strings, C-strings, integers, floats, fixed-decimal floats, or `printf`-formatted text with optional alignment and auto-clear.

* **Shapes & Widgets:** Draw lines, outlined or filled rectangles, progress bars, and top header bars.

* **Mini Log Buffer:** Push plain or formatted log lines into a 6-line ring buffer, clear the buffer, and render it inside a bordered panel.

## Authors

* **Nimalaruban Gokul** (Maintainer)

* **Deevesh Venkatesh**

## License

This project is licensed under the MIT License — see the [LICENSE](https://github.com/NimalarubanGokul/EasyOLED/blob/main/LICENSE) file for details.
