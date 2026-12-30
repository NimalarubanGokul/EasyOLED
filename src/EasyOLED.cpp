#include "EasyOLED.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

EasyOLED::EasyOLED(int w, int h)
    : _width(w), _height(h), _wire(&Wire), _rstPin(-1), _display(w, h, &Wire, -1) {
  clearLogs();
  clearGraph();
}

bool EasyOLED::begin(uint8_t address) {
  return beginOnBus(address, _wire, _rstPin);
}

bool EasyOLED::beginOnBus(uint8_t address, TwoWire* wire, int8_t rstPin) {
  if (wire != nullptr) _wire = wire;
  _rstPin = rstPin;
  _display = Adafruit_SSD1306(_width, _height, _wire, _rstPin);

  if (!_display.begin(SSD1306_SWITCHCAPVCC, address)) {
    return false;
  }
  _display.setTextWrap(false);
  _display.setTextColor(SSD1306_WHITE);
  _display.clearDisplay();
  _display.display();
  _lastDisplayMs = millis();
  return true;
}

void EasyOLED::setAutoDisplay(bool enabled) {
  _autoDisplay = enabled;
}

void EasyOLED::setBatchMode(bool enabled) {
  _batchMode = enabled;
  if (!_batchMode) {
    commitFrame(true, true);
  }
}

void EasyOLED::setMinRefreshMs(uint16_t intervalMs) {
  _minRefreshMs = intervalMs;
}

bool EasyOLED::canUpdate(uint32_t nowMs) const {
  if (_minRefreshMs == 0) return true;
  return (uint32_t)(nowMs - _lastDisplayMs) >= _minRefreshMs;
}

void EasyOLED::commitFrame(bool force, bool ignoreBatch) {
  if (!_autoDisplay && !force) return;
  if (_batchMode && !ignoreBatch && !force) return;

  uint32_t now = millis();
  if (!force && !canUpdate(now)) return;

  _display.display();
  _lastDisplayMs = now;
}

void EasyOLED::flush(bool force) {
  commitFrame(force, true);
}

int EasyOLED::computeAlignedX(int x, const char* text, int size, Align align) {
  if (align == ALIGN_LEFT || text == nullptr) return x;
  int16_t x1 = 0, y1 = 0;
  uint16_t w = 0, h = 0;
  _display.setTextSize(size);
  _display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  if (align == ALIGN_CENTER) return x - (int)(w / 2);
  if (align == ALIGN_RIGHT)  return x - (int)w;
  return x;
}

void EasyOLED::write(String text, int x, int y, int size, bool autoClear) {
  write(text.c_str(), x, y, size, autoClear, ALIGN_LEFT);
}

void EasyOLED::write(const char* text, int x, int y, int size, bool autoClear, Align align) {
  if (text == nullptr) return;
  if (autoClear) _display.clearDisplay();
  int drawX = computeAlignedX(x, text, size, align);
  _display.setTextSize(size);
  _display.setTextColor(SSD1306_WHITE);
  _display.setCursor(drawX, y);
  _display.print(text);
  commitFrame(false);
}

void EasyOLED::write(float number, int x, int y, int size, bool autoClear) {
  if (autoClear) _display.clearDisplay();
  _display.setTextSize(size);
  _display.setTextColor(SSD1306_WHITE);
  _display.setCursor(x, y);
  _display.print(number);
  commitFrame(false);
}

void EasyOLED::write(int number, int x, int y, int size, bool autoClear, Align align) {
  char buf[24];
  snprintf(buf, sizeof(buf), "%d", number);
  write(buf, x, y, size, autoClear, align);
}

void EasyOLED::writeFloat(float number, uint8_t decimals, int x, int y, int size, bool autoClear, Align align) {
  if (decimals > 6) decimals = 6;
  char fmt[12];
  char buf[24];
  snprintf(fmt, sizeof(fmt), "%%.%uf", (unsigned)decimals);
  snprintf(buf, sizeof(buf), fmt, number);
  write(buf, x, y, size, autoClear, align);
}

void EasyOLED::printfAt(int x, int y, int size, bool autoClear, const char* fmt, ...) {
  char buf[64];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);
  write(buf, x, y, size, autoClear, ALIGN_LEFT);
}

// ---------------- v2.1.x: Flicker-Free Partial Field Updates ----------------

void EasyOLED::writeField(const char* text, int x, int y, int fieldWidthPx, int size, Align align) {
  if (text == nullptr || fieldWidthPx <= 0 || size <= 0) return;
  int h = 8 * size;
  int clearX = x;
  if (align == ALIGN_CENTER) clearX = x - (fieldWidthPx / 2);
  else if (align == ALIGN_RIGHT) clearX = x - fieldWidthPx;

  _display.fillRect(clearX, y, fieldWidthPx, h, SSD1306_BLACK);
  int drawX = computeAlignedX(x, text, size, align);
  _display.setTextSize(size);
  _display.setTextColor(SSD1306_WHITE);
  _display.setCursor(drawX, y);
  _display.print(text);
  commitFrame(false);
}

void EasyOLED::writeField(int number, int x, int y, int fieldWidthPx, int size, Align align) {
  char buf[24];
  snprintf(buf, sizeof(buf), "%d", number);
  writeField(buf, x, y, fieldWidthPx, size, align);
}

void EasyOLED::writeFieldFloat(float number, uint8_t decimals, int x, int y, int fieldWidthPx, int size, Align align) {
  if (decimals > 6) decimals = 6;
  char fmt[12];
  char buf[24];
  snprintf(fmt, sizeof(fmt), "%%.%uf", (unsigned)decimals);
  snprintf(buf, sizeof(buf), fmt, number);
  writeField(buf, x, y, fieldWidthPx, size, align);
}

// ---------------- Shapes & Widgets ----------------

void EasyOLED::drawBox(int x, int y, int w, int h) {
  drawBox(x, y, w, h, false);
}

void EasyOLED::drawBox(int x, int y, int w, int h, bool fill) {
  if (fill) _display.fillRect(x, y, w, h, SSD1306_WHITE);
  else _display.drawRect(x, y, w, h, SSD1306_WHITE);
  commitFrame(false);
}

void EasyOLED::drawLine(int x1, int y1, int x2, int y2) {
  _display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  commitFrame(false);
}

void EasyOLED::drawProgressBar(int x, int y, int w, int h, float ratio, bool border) {
  if (ratio < 0.0f) ratio = 0.0f;
  if (ratio > 1.0f) ratio = 1.0f;
  if (border) {
    _display.drawRect(x, y, w, h, SSD1306_WHITE);
  }
  int innerX = border ? x + 2 : x;
  int innerY = border ? y + 2 : y;
  int innerW = border ? w - 4 : w;
  int innerH = border ? h - 4 : h;
  if (innerW > 0 && innerH > 0) {
    _display.fillRect(innerX, innerY, innerW, innerH, SSD1306_BLACK);
    int fillW = (int)lroundf(innerW * ratio);
    if (fillW > 0) {
      _display.fillRect(innerX, innerY, fillW, innerH, SSD1306_WHITE);
    }
  }
  commitFrame(false);
}

void EasyOLED::drawHeaderBar(const char* title, const char* rightTag) {
  const int barH = 12;
  _display.fillRect(0, 0, _width, barH, SSD1306_WHITE);
  _display.setTextSize(1);
  _display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
  _display.setCursor(3, 2);
  if (title != nullptr) _display.print(title);

  if (rightTag != nullptr && rightTag[0] != '\0') {
    int16_t x1 = 0, y1 = 0;
    uint16_t tw = 0, th = 0;
    _display.getTextBounds(rightTag, 0, 0, &x1, &y1, &tw, &th);
    int rx = _width - (int)tw - 3;
    if (rx > 0) {
      _display.setCursor(rx, 2);
      _display.print(rightTag);
    }
  }
  _display.setTextColor(SSD1306_WHITE);
  commitFrame(false);
}

// ---------------- v2.1.x: Dashboard Widgets ----------------

void EasyOLED::drawBattery(int x, int y, int w, int h, uint8_t percent, bool showPercentText) {
  if (percent > 100) percent = 100;
  if (w < 8) w = 8;
  if (h < 6) h = 6;

  int capW = 2;
  int bodyW = w - capW;
  int capH = (h > 6) ? (h - 4) : 2;
  int capY = y + (h - capH) / 2;

  _display.fillRect(x, y, w, h, SSD1306_BLACK);
  _display.drawRect(x, y, bodyW, h, SSD1306_WHITE);
  _display.fillRect(x + bodyW, capY, capW, capH, SSD1306_WHITE);

  int innerW = bodyW - 4;
  int innerH = h - 4;
  if (innerW > 0 && innerH > 0) {
    int fillW = (int)lroundf((innerW * percent) / 100.0f);
    if (fillW > 0) {
      _display.fillRect(x + 2, y + 2, fillW, innerH, SSD1306_WHITE);
    }
  }

  if (showPercentText) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%u%%", (unsigned)percent);
    _display.fillRect(x + w + 3, y, 26, 8, SSD1306_BLACK);
    _display.setTextSize(1);
    _display.setTextColor(SSD1306_WHITE);
    _display.setCursor(x + w + 3, y + (h - 8) / 2);
    _display.print(buf);
  }
  commitFrame(false);
}

void EasyOLED::drawStatusPill(int x, int y, const char* label, bool inverted) {
  if (label == nullptr) return;
  int16_t x1 = 0, y1 = 0;
  uint16_t tw = 0, th = 0;
  _display.setTextSize(1);
  _display.getTextBounds(label, 0, 0, &x1, &y1, &tw, &th);

  int pw = (int)tw + 6;
  int ph = 11;
  if (inverted) {
    _display.fillRoundRect(x, y, pw, ph, 3, SSD1306_WHITE);
    _display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
  } else {
    _display.fillRect(x, y, pw, ph, SSD1306_BLACK);
    _display.drawRoundRect(x, y, pw, ph, 3, SSD1306_WHITE);
    _display.setTextColor(SSD1306_WHITE);
  }
  _display.setCursor(x + 3, y + 2);
  _display.print(label);
  _display.setTextColor(SSD1306_WHITE);
  commitFrame(false);
}

// ---------------- v2.1.0: Rolling Sparkline Graph ----------------

void EasyOLED::clearGraph() {
  _graphHead = 0;
  _graphCount = 0;
  for (uint8_t i = 0; i < GRAPH_CAPACITY; i++) {
    _graphBuf[i] = 0.0f;
  }
}

void EasyOLED::pushGraphValue(float value) {
  _graphBuf[_graphHead] = value;
  _graphHead = (_graphHead + 1) % GRAPH_CAPACITY;
  if (_graphCount < GRAPH_CAPACITY) _graphCount++;
}

void EasyOLED::drawGraph(int x, int y, int w, int h, float minVal, float maxVal, bool border) {
  if (w < 4 || h < 4 || maxVal <= minVal) return;

  _display.fillRect(x, y, w, h, SSD1306_BLACK);
  if (border) {
    _display.drawRect(x, y, w, h, SSD1306_WHITE);
  }

  if (_graphCount < 2) {
    commitFrame(false);
    return;
  }

  int innerX = border ? x + 2 : x;
  int innerY = border ? y + 2 : y;
  int innerW = border ? w - 4 : w;
  int innerH = border ? h - 4 : h;
  if (innerW < 2 || innerH < 2) {
    commitFrame(false);
    return;
  }

  uint8_t start = (uint8_t)((_graphHead + GRAPH_CAPACITY - _graphCount) % GRAPH_CAPACITY);
  float span = maxVal - minVal;

  int prevX = -1, prevY = -1;
  for (uint8_t i = 0; i < _graphCount; i++) {
    uint8_t idx = (start + i) % GRAPH_CAPACITY;
    float v = _graphBuf[idx];
    if (v < minVal) v = minVal;
    if (v > maxVal) v = maxVal;

    float norm = (v - minVal) / span;
    int px = innerX + (int)lroundf((float)i * (float)(innerW - 1) / (float)(GRAPH_CAPACITY - 1));
    int py = innerY + (innerH - 1) - (int)lroundf(norm * (float)(innerH - 1));

    if (prevX >= 0) {
      _display.drawLine(prevX, prevY, px, py, SSD1306_WHITE);
    } else {
      _display.drawPixel(px, py, SSD1306_WHITE);
    }
    prevX = px;
    prevY = py;
  }
  commitFrame(false);
}

// ---------------- Mini Scrolling Log Buffer ----------------

void EasyOLED::clearLogs() {
  _logHead = 0;
  _logCount = 0;
  memset(_logs, 0, sizeof(_logs));
}

void EasyOLED::pushLog(const char* line) {
  if (line == nullptr) return;
  strncpy(_logs[_logHead], line, LOG_LINE_LEN - 1);
  _logs[_logHead][LOG_LINE_LEN - 1] = '\0';
  _logHead = (_logHead + 1) % LOG_CAPACITY;
  if (_logCount < LOG_CAPACITY) _logCount++;
}

void EasyOLED::pushLogf(const char* fmt, ...) {
  char buf[LOG_LINE_LEN];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);
  pushLog(buf);
}

void EasyOLED::drawLogPanel(int x, int y, int w, int h, int size) {
  _display.fillRect(x, y, w, h, SSD1306_BLACK);
  _display.drawRect(x, y, w, h, SSD1306_WHITE);
  const int lineH = 8 * size;
  int maxVisible = (h - 4) / lineH;
  if (maxVisible < 1) maxVisible = 1;
  uint8_t toShow = _logCount < (uint8_t)maxVisible ? _logCount : (uint8_t)maxVisible;
  uint8_t start = (uint8_t)((_logHead + LOG_CAPACITY - toShow) % LOG_CAPACITY);

  _display.setTextSize(size);
  _display.setTextColor(SSD1306_WHITE);
  for (uint8_t i = 0; i < toShow; i++) {
    uint8_t idx = (start + i) % LOG_CAPACITY;
    _display.setCursor(x + 3, y + 2 + i * lineH);
    _display.print(_logs[idx]);
  }
  commitFrame(false);
}

void EasyOLED::clear() {
  _display.clearDisplay();
  commitFrame(false);
}

Adafruit_SSD1306& EasyOLED::raw() {
  return _display;
}
