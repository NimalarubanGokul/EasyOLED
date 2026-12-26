#include <Arduino.h>
#include <EasyOLED.h>

EasyOLED oled(128, 64);

void setup() {
  Serial.begin(115200);
  oled.begin(0x3C);
  oled.setMinRefreshMs(100);
  oled.pushLog("EasyOLED v2.0.0");
  oled.pushLog("Display ready");
}

void loop() {
  static uint32_t lastTick = 0;
  static int level = 80;
  static int count = 0;
  uint32_t now = millis();

  if (now - lastTick >= 1000) {
    lastTick = now;
    count++;
    level = (level <= 10) ? 100 : level - 5;
    if (level % 20 == 0) {
      oled.pushLogf("Level %d%%", level);
    }
  }

  if (oled.canUpdate(now)) {
    oled.setBatchMode(true);
    oled.clear();
    oled.drawHeaderBar("DASHBOARD", "OK");
    oled.write("LEVEL", 0, 16, 1, false);
    oled.writeFloat(level / 100.0f, 2, 127, 16, 1, false, EasyOLED::ALIGN_RIGHT);
    oled.drawProgressBar(0, 27, 128, 9, level / 100.0f, true);
    oled.drawLogPanel(0, 38, 128, 26, 1);
    oled.setBatchMode(false);
  }
}
