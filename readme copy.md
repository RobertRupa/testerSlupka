## Functional + Technical Specification for AI Coding Agent

### Project Goal

Develop a professional, modular, flicker-free firmware project for:

* Raspberry Pi Pico W
* PCF8575 I²C expander
* SSD1283A TFT LCD

The firmware acts as a graphical PCF8575 tester with:

* boot diagnostics,
* automatic I²C scan,
* input visualization,
* output testing,
* button-driven UI navigation.

The implementation must prioritize:

* clean architecture,
* maintainability,
* deterministic behavior,
* non-blocking execution,
* smooth GUI rendering,
* zero flicker,
* minimal CPU waste.

---

# 1. Hardware Configuration

## MCU

* Board: Raspberry Pi Pico W (RP2040)

## PlatformIO

Platform:

```ini
platform = https://github.com/maxgerhardt/platform-raspberrypi.git
```

Framework:

```ini
framework = arduino
```

---

# 2. Peripherals

## PCF8575

### Interface

* I²C

### Pins

| Function | GPIO  |
| -------- | ----- |
| SDA      | GPIO4 |
| SCL      | GPIO5 |

### Requirements

* Scan all valid PCF8575 addresses during boot.
* Store detected addresses in memory.
* Allow runtime switching between addresses.
* Validate communication after every address switch.
* Detect connection loss dynamically.

---

## TFT LCD

### Display

* Controller: SSD1283A
* Resolution: 130x130
* Library:

  * `moononournation/GFX Library for Arduino`

### Interface

Software SPI:

```cpp
Arduino_SWSPI(
    22 /* DC */,
    17 /* CS */,
    18 /* SCK */,
    19 /* MOSI */,
    GFX_NOT_DEFINED /* MISO */
);
```

### Display Pins

| Function | GPIO |
| -------- | ---- |
| TFT_DC   | 22   |
| TFT_CS   | 17   |
| TFT_SCK  | 18   |
| TFT_MOSI | 19   |
| TFT_RST  | 20   |
| TFT_BL   | 21   |

### Display Settings

```cpp
Rotation = 2
```

---

# 3. Buttons

Define 4 buttons:

* BTN1
* BTN2
* BTN3
* BTN4

Requirements:

* Proper software debounce.
* Edge detection.
* Long-press detection.
* Non-blocking implementation.
* Event-driven handling.

BTN4:

* Long press (>1000ms) always returns to Home/Status screen.

---

# 4. Boot Sequence

## Splash Screen

At startup:

* Enable TFT backlight.
* Draw centered logo text:

```text
Konatsu.pl
```

* Draw centered product name:

```text
MIOKEY Tester
```

* Light green background.
* Proper typography scaling.
* No flicker.
* Delay before continuing.

---

## I²C Scan

After splash:

* Scan all valid PCF8575 addresses.
* Show scan progress on LCD.
* Print detailed scan results to Serial.
* Store valid addresses.

Display:

* currently scanned address,
* detected devices,
* total device count.

---

# 5. UI Architecture

The project MUST NOT use:

* spaghetti code,
* blocking delays,
* monolithic loop logic,
* repeated full-screen redraws.

Use:

* layered architecture,
* screen manager,
* component-based UI,
* event queue/state machine,
* partial redraws,
* buffered rendering.

Recommended architecture:

```text
Core/
  App.cpp
  Scheduler.cpp
  EventBus.cpp

HAL/
  Display.cpp
  Buttons.cpp
  PCF8575.cpp

UI/
  ScreenManager.cpp
  BaseScreen.cpp
  HomeScreen.cpp
  InputScreen.cpp
  OutputScreen.cpp
  Widgets/

System/
  Logger.cpp
  Config.hpp
```

---

# 6. Graphics Requirements

## Rendering Requirements

GUI must:

* be flicker-free,
* use double buffering or triple buffering,
* avoid full-screen redraws,
* redraw only changed regions,
* use cached/static UI layers,
* support smooth updates.

Preferred techniques:

* sprite/canvas buffering,
* dirty rectangle redraw,
* retained-mode UI.

---

# 7. Screens

---

# 7.1 Home / Status Screen

Default screen.

Also automatically shown if:

* active PCF8575 communication fails.

## Displayed Information

* currently selected I²C address,
* connection status,
* detected device count,
* current screen name,
* basic device info.

## Navigation

BTN1:

* previous detected address

BTN2:

* next detected address

After switching:

* immediately test communication,
* update status.

BTN4 long press:

* return here from any screen.

---

# 7.2 Input Test Screen

## Purpose

Visualize first 8 PCF8575 pins as inputs.

## UI

Display:

* 8 equal squares,
* arranged in grid,
* centered labels:

```text
IN1 ... IN8
```

## Behavior

* background color reflects input state:

  * OFF
  * ON

* update every:

```text
100ms
```

Requirements:

* only redraw changed squares,
* smooth updates,
* no visible flicker.

---

# 7.3 Output Test Screen

## Purpose

Control last 8 PCF8575 pins as outputs.

## UI

Display:

* 8 equal squares,
* labels:

```text
OUT1 ... OUT8
```

Background color:

* reflects output state.

---

## Output Selection Logic

BTN1 / BTN2:

* select output:

```text
disabled
OUT1
OUT2
...
OUT8
```

Initial state after entering screen:

```text
disabled
```

Requirements:

* no outputs enabled immediately after screen entry,
* prevent accidental activation.

---

## Output Timing Logic

When output selected:

* wait 2 seconds,
* then toggle selected output every 1 second.

Outputs must:

* only be active on Output Screen,
* immediately disable when leaving screen.

Implementation must be:

* timer-based,
* fully non-blocking.

---

# 8. Timing Rules

Avoid:

```cpp
delay()
```

Use:

* millis()-based scheduler,
* timers,
* cooperative multitasking.

Suggested tasks:

| Task               | Interval |
| ------------------ | -------- |
| Buttons            | 5ms      |
| UI updates         | 16ms     |
| Input refresh      | 100ms    |
| Output toggle      | 1000ms   |
| Connection monitor | 500ms    |

---

# 9. Serial Debugging

Provide structured logging:

```text
[INFO]
[WARN]
[ERROR]
[I2C]
[UI]
```

Boot logs should include:

* firmware version,
* detected displays,
* detected PCF8575 devices,
* active address,
* memory usage if possible.

---

# 10. Coding Standards

Requirements:

* C++17 compatible,
* const-correctness,
* RAII where useful,
* no global mutable state unless justified,
* enums instead of magic numbers,
* centralized configuration,
* descriptive naming.

Avoid:

* duplicated logic,
* hardcoded delays,
* blocking rendering,
* large loop() bodies.

---

# 11. Recommended Libraries / Techniques

## Recommended

* state machine architecture,
* task scheduler,
* retained UI rendering,
* sprite buffering,
* dirty-region rendering.

## Acceptable UI Helpers

Can use lightweight UI abstraction layer if beneficial.

---

# 12. Deliverables

The AI agent should generate:

* all source/header files,
* modular architecture,
* clean build configuration,
* comments where important,
* stable runtime behavior.

The result should resemble production-quality embedded firmware rather than a quick prototype.
