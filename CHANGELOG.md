# Changelog

All notable changes to **EasyOLED** are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [2.1.1] - 2026-12-30

### Fixed
- `flush()` now respects `_minRefreshMs` throttling during batch mode via an internal `commitFrame(force, ignoreBatch)` path.
- `drawStatusPill()` now clears the pill bounding box with `fillRect(..., SSD1306_BLACK)` before drawing un-inverted rounded pills to prevent corner artifacts on state transitions.
- `begin()` now returns `bool` matching `beginOnBus()`, remaining backward-compatible with callers that ignore the return value.
- `arduino-ci.yml` now enables `shopt -s nullglob` and fails explicitly if no `examples/*/*.ino` sketches are present.

## [2.1.0] - 2026-12-30

### Added
- Flicker-free partial field updates: `writeField()`, `writeField(int, ...)`, and `writeFieldFloat()` to redraw only the bounding box of a changing value.
- Dashboard UI widgets: `drawBattery()` (with optional percentage label) and `drawStatusPill()`.
- Rolling sparkline graph widget: `clearGraph()`, `pushGraphValue()`, and `drawGraph()` backed by a fixed 32-sample ring buffer (zero heap allocation).
- GitHub Actions Arduino CI workflow (`.github/workflows/arduino-ci.yml`) compiling examples across AVR (`uno`), Renesas (`unor4wifi`), and ESP32 (`esp32`).
- Expanded `keywords.txt` and code-first `README.md` with wiring tables and quick-start examples.

### Fixed
- Invalid Markdown link syntax in `library.properties` `url=` field.
- Explicit board architectures (`avr,esp32,esp8266,renesas_uno`) in `library.properties` for cleaner registry indexing.
- Background clearing inside `drawProgressBar()` and `drawLogPanel()` before redrawing.

## [2.0.0] - 2026-12-30

### Added
- Batch rendering (`setBatchMode()`, `flush()`), auto-display toggle (`setAutoDisplay()`), and minimum refresh throttling (`setMinRefreshMs()`).
- Text alignment (`ALIGN_LEFT`, `ALIGN_CENTER`, `ALIGN_RIGHT`), `writeFloat()`, and `printfAt()`.
- Shapes and widgets: `drawBox()` fill overload, `drawProgressBar()`, and `drawHeaderBar()`.
- 6-line scrolling log ring buffer (`clearLogs()`, `pushLog()`, `pushLogf()`, `drawLogPanel()`).
- Multi-bus initialization (`beginOnBus()`) and direct `raw()` access to `Adafruit_SSD1306`.

## [1.0.3] - Baseline

### Included
- Core SSD1306 wrapper with `begin()`, `clear()`, `write()`, `drawBox()`, and `drawLine()`.
