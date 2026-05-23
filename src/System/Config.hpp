#pragma once
#include <Arduino.h>

namespace Config {
    static constexpr char FIRMWARE_VERSION[] = "0.1.0";

    static constexpr uint32_t BOOT_SPLASH_MS = 1500;
    static constexpr uint32_t BOOT_TASK_INTERVAL_MS = 50;

    static constexpr uint32_t BUTTON_SCAN_INTERVAL_MS = 5;
    static constexpr uint32_t UI_UPDATE_INTERVAL_MS = 16;
    static constexpr uint32_t UI_POLL_INTERVAL_MS = 100;
    static constexpr uint32_t CONNECTION_POLL_INTERVAL_MS = 500;

    static constexpr uint32_t OUTPUT_ENABLE_DELAY_MS = 2000;
    static constexpr uint32_t OUTPUT_TOGGLE_PERIOD_MS = 1000;

    static constexpr uint8_t BUTTON_PINS[4] = {10, 11, 12, 13};
    static constexpr uint8_t BUTTON_COUNT = 4;
    static constexpr uint32_t BUTTON_DEBOUNCE_MS = 30;
    static constexpr uint32_t BUTTON_LONGPRESS_MS = 1000;

    static constexpr uint8_t PCF8575_SDA_PIN = 4;
    static constexpr uint8_t PCF8575_SCL_PIN = 5;
    static constexpr uint8_t PCF8575_ADDRESS_START = 0x20;
    static constexpr uint8_t PCF8575_ADDRESS_END = 0x27;
    static constexpr uint8_t PCF8575_MAX_DEVICES = 8;

    static constexpr uint8_t TFT_DC_PIN = 22;
    static constexpr uint8_t TFT_CS_PIN = 17;
    static constexpr uint8_t TFT_SCK_PIN = 18;
    static constexpr uint8_t TFT_MOSI_PIN = 19;
    static constexpr uint8_t TFT_RST_PIN = 20;
    static constexpr uint8_t TFT_BL_PIN = 21;
    static constexpr uint8_t TFT_ROTATION = 2;

    static constexpr uint16_t COLOR_BACKGROUND = 0x07E0;
    static constexpr uint16_t COLOR_TEXT = 0x0000;
    static constexpr uint16_t COLOR_ACCENT = 0xFFFF;
    static constexpr uint16_t COLOR_ON = 0x07E0;
    static constexpr uint16_t COLOR_OFF = 0xF800;
    static constexpr uint16_t COLOR_WARNING = 0xFFE0;

    static constexpr uint8_t DISPLAY_WIDTH = 130;
    static constexpr uint8_t DISPLAY_HEIGHT = 130;
    static constexpr uint8_t DISPLAY_PADDING = 8;
    static constexpr uint8_t INPUT_OUTPUT_COUNT = 8;
}
