#ifndef EASYOLED_H
#define EASYOLED_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

class EasyOLED {
  public:
    EasyOLED(int w, int h);
    void begin(uint8_t address = 0x3C);
    
    // Parameters now include optional autoClear
    void write(String text, int x, int y, int size = 1, bool autoClear = false);
    void write(float number, int x, int y, int size = 1, bool autoClear = false);
    
    void drawBox(int x, int y, int w, int h);
    void drawLine(int x1, int y1, int x2, int y2);
    void clear();
    
  private:
    Adafruit_SSD1306 _display;
};

#endif