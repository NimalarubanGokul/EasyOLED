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