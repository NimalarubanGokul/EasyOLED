#include "EasyOLED.h"

EasyOLED::EasyOLED(int w, int h) : _display(w, h, &Wire, -1) {}

void EasyOLED::begin(uint8_t address) {
  _display.begin(SSD1306_SWITCHCAPVCC, address);
  _display.setTextColor(WHITE);
  _display.clearDisplay();
  _display.display();
}

void EasyOLED::write(String text, int x, int y, int size, bool autoClear) {
  if (autoClear) _display.clearDisplay();
  _display.setTextSize(size);
  _display.setCursor(x, y);
  _display.print(text);
  _display.display();
}

void EasyOLED::write(float number, int x, int y, int size, bool autoClear) {
  if (autoClear) _display.clearDisplay();
  _display.setTextSize(size);
  _display.setCursor(x, y);
  _display.print(number);
  _display.display();
}

void EasyOLED::drawBox(int x, int y, int w, int h) {
  _display.drawRect(x, y, w, h, WHITE);
  _display.display();
}

void EasyOLED::drawLine(int x1, int y1, int x2, int y2) {
  _display.drawLine(x1, y1, x2, y2, WHITE);
  _display.display();
}

void EasyOLED::clear() {
  _display.clearDisplay();
  _display.display();
}