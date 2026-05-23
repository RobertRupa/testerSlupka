#pragma once
#include <Arduino.h>
#include <Arduino_GFX_Library.h>

namespace Display {
    void init();
    Arduino_GFX &gfx();
    void showBootSplash();
    void showScanProgress(uint8_t scanned, uint8_t total, uint8_t found);
    void showScanComplete(uint8_t found);
    void drawHeader(const char *title);
}
