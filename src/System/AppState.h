#pragma once
#include <Arduino.h>
#include "System/Config.hpp"

namespace AppState {

    enum class Screen {
        Home,
        Inputs,
        Outputs
    };

    struct Data {
        bool bootComplete = false;
        Screen activeScreen = Screen::Home;

        uint8_t detectedAddresses[Config::PCF8575_MAX_DEVICES] = {0};
        uint8_t detectedCount = 0;
        uint8_t activeAddressIndex = 0;
        bool connectionOk = false;
        uint16_t inputState = 0xFFFF;
        uint16_t outputState = 0xFFFF;

        uint8_t selectedOutput = 0; // 0 means disabled, 1..8 means selected output
        bool outputModeActive = false;
        bool outputToggleValue = false;
        uint32_t outputStageStartMs = 0;
        uint32_t outputLastToggleMs = 0;

        bool screenDirty = true;
        bool connectionDirty = true;
    };

    Data &instance();
    void reset();
}
