# EasyOLED

**EasyOLED** is a lightweight Arduino library for driving I2C SSD1306 OLED displays with simplified text rendering, optional auto-clearing, and basic drawing primitives.

---

## Key Features
* **Simple Initialization:** Configure display dimensions and I2C address (defaults to `0x3C`) with a single `begin()` call.
* **Text & Number Output:** Overloaded `write()` methods for `String` and `float` values with adjustable text size and optional `autoClear`.
* **Basic Graphics:** Built-in helpers for drawing rectangles (`drawBox()`), lines (`drawLine()`), and clearing the screen (`clear()`).
* **Adafruit Wrapper:** Wraps `Adafruit_GFX` and `Adafruit_SSD1306` over `Wire` for straightforward sketches.

---

## Quick Example

```cpp
#include <EasyOLED.h>

EasyOLED oled(128, 64);

void setup() {
  oled.begin(0x3C);
  oled.write("Ready", 0, 0, 2, true);
  oled.drawBox(0, 24, 127, 39);
  oled.write(3.14f, 8, 32, 1, false);
}

void loop() {
}