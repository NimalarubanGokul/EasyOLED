#ifndef EASYOLED_H
#define EASYOLED_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <stdarg.h>

class EasyOLED {
  public:
    static const uint8_t LOG_CAPACITY = 6;
    static const uint8_t LOG_LINE_LEN = 22;

    enum Align {
      ALIGN_LEFT = 0,
      ALIGN_CENTER = 1,
      ALIGN_RIGHT = 2
    };

    EasyOLED(int w, int h);

    // v1.0.3-compatible initialization + optional TwoWire bus support
    void begin(uint8_t address = 0x3C);
    bool beginOnBus(uint8_t address = 0x3C, TwoWire* wire = &Wire, int8_t rstPin = -1);

    // Frame pacing & batching
    void setAutoDisplay(bool enabled);
    void setBatchMode(bool enabled);
    void setMinRefreshMs(uint16_t intervalMs);
    bool canUpdate(uint32_t nowMs = millis()) const;
    void flush(bool force = false);

    // v1.0.3-compatible text & number methods + v2.0.0 overloads
    void write(String text, int x, int y, int size = 1, bool autoClear = false);
    void write(const char* text, int x, int y, int size = 1, bool autoClear = false, Align align = ALIGN_LEFT);
    void write(float number, int x, int y, int size = 1, bool autoClear = false);
    void write(int number, int x, int y, int size = 1, bool autoClear = false, Align align = ALIGN_LEFT);
    void writeFloat(float number, uint8_t decimals, int x, int y, int size = 1, bool autoClear = false, Align align = ALIGN_LEFT);
    void printfAt(int x, int y, int size, bool autoClear, const char* fmt, ...);

    // v1.0.3-compatible shapes + v2.0.0 widgets
    void drawBox(int x, int y, int w, int h);
    void drawBox(int x, int y, int w, int h, bool fill);
    void drawLine(int x1, int y1, int x2, int y2);
    void drawProgressBar(int x, int y, int w, int h, float ratio, bool border = true);
    void drawHeaderBar(const char* title, const char* rightTag = nullptr);

    // Mini scrolling log buffer
    void clearLogs();
    void pushLog(const char* line);
    void pushLogf(const char* fmt, ...);
    void drawLogPanel(int x, int y, int w, int h, int size = 1);

    // v1.0.3-compatible clear + escape hatch
    void clear();
    Adafruit_SSD1306& raw();

  private:
    int _width;
    int _height;
    TwoWire* _wire;
    int8_t _rstPin;
    Adafruit_SSD1306 _display;

    bool _autoDisplay = true;
    bool _batchMode = false;
    uint16_t _minRefreshMs = 0;
    uint32_t _lastDisplayMs = 0;

    char _logs[LOG_CAPACITY][LOG_LINE_LEN];
    uint8_t _logHead = 0;
    uint8_t _logCount = 0;

    int computeAlignedX(int x, const char* text, int size, Align align);
    void commitFrame(bool force = false);
};

#endif
