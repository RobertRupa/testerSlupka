#include "UI/ScreenManager.h"
#include "HAL/Display.h"
#include "HAL/Buttons.h"
#include "HAL/PCF8575.h"
#include "System/Config.hpp"
#include "System/AppState.h"
#include "System/Logger.h"

namespace ScreenManager {

    using AppData = AppState::Data;

    static AppData &state = AppState::instance();

    static uint16_t s_lastInputState = 0xFFFF;
    static uint16_t s_lastOutputState = 0xFFFF;
    static bool s_staticDrawn = false;

    static void drawHome()
    {
        Display::drawHeader("Home");
        Arduino_GFX &gfx = Display::gfx();
        gfx.setTextSize(1);
        gfx.setTextColor(Config::COLOR_TEXT);
        char buf[32];
        uint8_t addr = 0;
        if (state.detectedCount > 0 && state.activeAddressIndex < state.detectedCount) {
            addr = state.detectedAddresses[state.activeAddressIndex];
        }
        snprintf(buf, sizeof(buf), "I2C addr: 0x%02X", addr);
        gfx.setCursor(8, 26);
        gfx.print(buf);

        gfx.setCursor(8, 40);
        gfx.print(state.connectionOk ? "I2C: OK" : "I2C: ERROR");

        snprintf(buf, sizeof(buf), "Devices: %u", state.detectedCount);
        gfx.setCursor(8, 54);
        gfx.print(buf);
    }

    static void drawInputsStatic()
    {
        Display::drawHeader("Inputs");
        Arduino_GFX &gfx = Display::gfx();
        const int cols = 4;
        const int cellW = 24;
        const int cellH = 24;
        const int spacingX = 4;
        const int spacingY = 4;
        const int startX = 8;
        const int startY = 28;

        for (int i = 0; i < Config::INPUT_OUTPUT_COUNT * 2; ++i) {
            int col = i % cols;
            int row = i / cols;
            int x = startX + col * (cellW + spacingX);
            int y = startY + row * (cellH + spacingY);
            gfx.drawRect(x, y, cellW, cellH, Config::COLOR_ACCENT);
        }
    }

    static void updateInputsDynamic()
    {
        Arduino_GFX &gfx = Display::gfx();
        const int cols = 4;
        const int cellW = 24;
        const int cellH = 24;
        const int spacingX = 4;
        const int spacingY = 4;
        const int startX = 8;
        const int startY = 28;

        uint16_t inputs = state.inputState & 0xFF; // first 8 pins
        for (int i = 0; i < 8; ++i) {
            bool v = (inputs >> i) & 1;
            bool last = (s_lastInputState >> i) & 1;
            if (v == last) continue;
            int col = i % cols;
            int row = i / cols;
            int x = startX + col * (cellW + spacingX);
            int y = startY + row * (cellH + spacingY);
            gfx.fillRect(x+1, y+1, cellW-2, cellH-2, v ? Config::COLOR_ON : Config::COLOR_OFF);
            gfx.setTextSize(1);
            gfx.setCursor(x+6, y+6);
            gfx.setTextColor(Config::COLOR_TEXT);
            gfx.print(i+1);
            // update cache
            if (v) s_lastInputState |= (1u<<i); else s_lastInputState &= ~(1u<<i);
        }
    }

    static void drawOutputsStatic()
    {
        Display::drawHeader("Outputs");
        Arduino_GFX &gfx = Display::gfx();
        gfx.setTextSize(1);
        gfx.setCursor(8, 26);
        gfx.print("Select output with BTN1/BTN2");
    }

    static void updateOutputsDynamic()
    {
        Arduino_GFX &gfx = Display::gfx();
        uint16_t outputs = state.outputState >> 8; // last 8 pins
        // draw selection box and big state box
        const int BOX_SIZE = 70;
        int box_x = (Config::DISPLAY_WIDTH - BOX_SIZE) / 2;
        int box_y = 36;
        bool bit = false;
        if (state.selectedOutput > 0 && state.selectedOutput <= 8) {
            bit = ((state.outputState >> (8 + (state.selectedOutput-1))) & 1) != 0;
        }

        // only update when changed
        if (state.outputState != s_lastOutputState || state.selectedOutput != 0) {
            gfx.fillRect(box_x, box_y, BOX_SIZE, BOX_SIZE, bit ? Config::COLOR_ON : Config::COLOR_OFF);
            gfx.drawRect(box_x, box_y, BOX_SIZE, BOX_SIZE, Config::COLOR_ACCENT);
            gfx.setTextSize(6);
            gfx.setTextColor(Config::COLOR_TEXT);
            if (state.selectedOutput == 0) {
                gfx.setCursor(box_x+6, box_y+18);
                gfx.print("--");
            } else {
                char label[4];
                snprintf(label, sizeof(label), "%u", state.selectedOutput);
                gfx.setCursor(box_x+20, box_y+18);
                gfx.print(label);
            }
            s_lastOutputState = state.outputState;
        }
    }

    void initialize()
    {
        s_staticDrawn = false;
        s_lastInputState = 0xFFFF;
        s_lastOutputState = 0xFFFF;
    }

    void onBootComplete()
    {
        Display::showScanComplete(state.detectedCount);
        state.screenDirty = true;
    }

    void refreshConnection()
    {
        if (state.detectedCount == 0) {
            state.connectionOk = false;
            return;
        }
        uint8_t addr = state.detectedAddresses[state.activeAddressIndex];
        uint16_t v = 0;
        bool ok = PCF8575::readState(addr, v);
        state.connectionOk = ok;
        if (ok) {
            state.inputState = v;
            state.outputState = v;
        }
        state.connectionDirty = true;
    }

    void poll()
    {
        // navigation and actions
        if (Buttons::clicked(Buttons::Id::Btn1)) {
            if (state.activeScreen == AppState::Screen::Home) {
                if (state.detectedCount > 0) {
                    if (state.activeAddressIndex == 0) state.activeAddressIndex = state.detectedCount - 1;
                    else --state.activeAddressIndex;
                    refreshConnection();
                    state.screenDirty = true;
                }
            } else if (state.activeScreen == AppState::Screen::Outputs) {
                // previous output selection
                if (state.selectedOutput == 0) state.selectedOutput = 8;
                else state.selectedOutput = (state.selectedOutput - 1) % 9; // keep in 0..8
                state.outputModeActive = false;
                state.outputStageStartMs = millis();
                state.screenDirty = true;
            }
        }

        if (Buttons::clicked(Buttons::Id::Btn2)) {
            if (state.activeScreen == AppState::Screen::Home) {
                if (state.detectedCount > 0) {
                    state.activeAddressIndex = (state.activeAddressIndex + 1) % state.detectedCount;
                    refreshConnection();
                    state.screenDirty = true;
                }
            } else if (state.activeScreen == AppState::Screen::Outputs) {
                // next output selection
                state.selectedOutput = (state.selectedOutput + 1) % 9; // cycles 0..8
                state.outputModeActive = false;
                state.outputStageStartMs = millis();
                state.screenDirty = true;
            }
        }

        if (Buttons::longPressed(Buttons::Id::Btn4)) {
            state.activeScreen = AppState::Screen::Home;
            state.screenDirty = true;
        }

        if (Buttons::clicked(Buttons::Id::Btn3)) {
            // short press toggles Inputs screen
            state.activeScreen = AppState::Screen::Inputs;
            state.screenDirty = true;
        }

        if (Buttons::clicked(Buttons::Id::Btn4)) {
            // enter Outputs screen
            state.activeScreen = AppState::Screen::Outputs;
            state.selectedOutput = 0;
            state.outputModeActive = false;
            state.outputStageStartMs = millis();
            state.screenDirty = true;
        }

        // Output state control
        if (state.activeScreen == AppState::Screen::Outputs && state.connectionOk) {
            if (state.selectedOutput > 0) {
                uint32_t now = millis();
                if (!state.outputModeActive) {
                    if ((now - state.outputStageStartMs) >= Config::OUTPUT_ENABLE_DELAY_MS) {
                        state.outputModeActive = true;
                        state.outputLastToggleMs = now;
                    }
                } else {
                    if ((now - state.outputLastToggleMs) >= Config::OUTPUT_TOGGLE_PERIOD_MS) {
                        // toggle selected output bit
                        uint16_t mask = 1u << (8 + (state.selectedOutput - 1));
                        state.outputToggleValue = !state.outputToggleValue;
                        if (state.outputToggleValue) state.outputState |= mask; else state.outputState &= ~mask;
                        uint8_t addr = state.detectedAddresses[state.activeAddressIndex];
                        bool ok = PCF8575::writeState(addr, state.outputState);
                        Logger::infof("Toggled output %u -> ok=%d", state.selectedOutput, ok ? 1 : 0);
                        state.outputLastToggleMs = now;
                        state.screenDirty = true;
                    }
                }
            }
        } else {
            // Ensure outputs disabled when leaving screen
            if (state.outputModeActive) {
                state.outputModeActive = false;
                state.selectedOutput = 0;
                state.screenDirty = true;
            }
        }
    }

    void update()
    {
        if (state.screenDirty) {
            switch (state.activeScreen) {
                case AppState::Screen::Home:
                    drawHome();
                    break;
                case AppState::Screen::Inputs:
                    drawInputsStatic();
                    break;
                case AppState::Screen::Outputs:
                    drawOutputsStatic();
                    break;
            }
            state.screenDirty = false;
            s_staticDrawn = true;
            // reset caches so dynamic draws will run
            s_lastInputState = 0xFFFF;
            s_lastOutputState = 0xFFFF;
        }

        // dynamic updates
        switch (state.activeScreen) {
            case AppState::Screen::Home:
                // small dynamic fields: connection and addr
                drawHome();
                break;
            case AppState::Screen::Inputs:
                updateInputsDynamic();
                break;
            case AppState::Screen::Outputs:
                updateOutputsDynamic();
                break;
        }
    }
}
