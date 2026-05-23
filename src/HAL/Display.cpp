#include "HAL/Display.h"
#include "System/Config.hpp"

#include <SPI.h>

namespace Display {

    namespace {
        Arduino_DataBus *s_bus = nullptr;
        Arduino_GFX *s_gfx = nullptr;

        void clearScreen(uint16_t color)
        {
            s_gfx->fillScreen(color);
        }

        void drawTextCenter(const char *text, int16_t y, uint8_t size, uint16_t color)
        {
            s_gfx->setTextSize(size);
            s_gfx->setTextColor(color);
            int16_t width = strlen(text) * 6 * size;
            int16_t x = (Config::DISPLAY_WIDTH - width) / 2;
            if (x < 0) {
                x = 0;
            }
            s_gfx->setCursor(x, y);
            s_gfx->print(text);
        }
    }

    void init()
    {
        pinMode(Config::TFT_BL_PIN, OUTPUT);
        digitalWrite(Config::TFT_BL_PIN, HIGH);

        SPI.begin();
        delay(20);

        s_bus = new Arduino_SWSPI(Config::TFT_DC_PIN,
                                  Config::TFT_CS_PIN,
                                  Config::TFT_SCK_PIN,
                                  Config::TFT_MOSI_PIN,
                                  GFX_NOT_DEFINED);

        s_gfx = new Arduino_SSD1283A(s_bus, Config::TFT_RST_PIN, 0);
        s_gfx->begin();
        s_gfx->setRotation(Config::TFT_ROTATION);
        clearScreen(Config::COLOR_BACKGROUND);
    }

    Arduino_GFX &gfx()
    {
        return *s_gfx;
    }

    void showBootSplash()
    {
        clearScreen(Config::COLOR_BACKGROUND);

        s_gfx->setTextColor(Config::COLOR_TEXT);
        drawTextCenter("Konatsu.pl", 32, 2, Config::COLOR_TEXT);
        drawTextCenter("MIOKEY Tester", 68, 2, Config::COLOR_TEXT);
    }

    void showScanProgress(uint8_t scanned, uint8_t total, uint8_t found)
    {
        clearScreen(Config::COLOR_BACKGROUND);
        s_gfx->setTextColor(Config::COLOR_TEXT);
        s_gfx->setCursor(8, 20);
        s_gfx->setTextSize(1);
        s_gfx->print("Scanning PCF8575...");

        char line[24];
        snprintf(line, sizeof(line), "Step %u/%u", scanned, total);
        s_gfx->setCursor(8, 44);
        s_gfx->print(line);

        snprintf(line, sizeof(line), "Found: %u", found);
        s_gfx->setCursor(8, 60);
        s_gfx->print(line);

        uint8_t barWidth = Config::DISPLAY_WIDTH - 2 * Config::DISPLAY_PADDING;
        uint8_t progress = total > 0 ? (scanned * barWidth) / total : 0;
        s_gfx->drawRect(Config::DISPLAY_PADDING, 90, barWidth, 12, Config::COLOR_ACCENT);
        s_gfx->fillRect(Config::DISPLAY_PADDING + 1,
                        91,
                        progress > 2 ? progress - 2 : 0,
                        10,
                        Config::COLOR_ON);
    }

    void showScanComplete(uint8_t found)
    {
        clearScreen(Config::COLOR_BACKGROUND);
        s_gfx->setTextSize(1);
        s_gfx->setTextColor(Config::COLOR_TEXT);
        s_gfx->setCursor(8, 30);
        s_gfx->print("Scan complete");

        char line[24];
        snprintf(line, sizeof(line), "Devices found: %u", found);
        s_gfx->setCursor(8, 50);
        s_gfx->print(line);
    }

    void drawHeader(const char *title)
    {
        clearScreen(0x0000);
        s_gfx->setTextSize(1);
        s_gfx->setTextColor(Config::COLOR_ACCENT);
        s_gfx->setCursor(8, 4);
        s_gfx->print(title);
        s_gfx->drawFastHLine(0, 18, Config::DISPLAY_WIDTH, Config::COLOR_ACCENT);
    }
}
