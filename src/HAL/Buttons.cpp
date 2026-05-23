#include "HAL/Buttons.h"
#include "System/Config.hpp"

namespace Buttons {

    namespace {
        struct ButtonState {
            uint32_t lastChangeMs = 0;
            bool stableState = true;
            bool lastReadState = true;
            bool clicked = false;
            bool longPressed = false;
            uint32_t pressedMs = 0;
        };

        static ButtonState s_states[static_cast<size_t>(Id::Count)];
    }

    void init()
    {
        for (uint8_t index = 0; index < static_cast<uint8_t>(Id::Count); ++index) {
            pinMode(Config::BUTTON_PINS[index], INPUT_PULLUP);
            s_states[index].stableState = digitalRead(Config::BUTTON_PINS[index]);
            s_states[index].lastReadState = s_states[index].stableState;
            s_states[index].lastChangeMs = millis();
            s_states[index].clicked = false;
            s_states[index].longPressed = false;
            s_states[index].pressedMs = 0;
        }
    }

    void tick()
    {
        uint32_t now = millis();
        for (uint8_t index = 0; index < static_cast<uint8_t>(Id::Count); ++index) {
            bool read = digitalRead(Config::BUTTON_PINS[index]);
            ButtonState &state = s_states[index];

            if (read != state.lastReadState) {
                state.lastChangeMs = now;
                state.lastReadState = read;
            }

            if ((now - state.lastChangeMs) >= Config::BUTTON_DEBOUNCE_MS) {
                if (state.stableState != state.lastReadState) {
                    state.stableState = state.lastReadState;
                    if (state.stableState == LOW) {
                        state.clicked = true;
                        state.pressedMs = now;
                        state.longPressed = false;
                    } else {
                        state.pressedMs = 0;
                        state.longPressed = false;
                    }
                }
            }

            if (state.stableState == LOW && state.pressedMs != 0 && !state.longPressed) {
                if ((now - state.pressedMs) >= Config::BUTTON_LONGPRESS_MS) {
                    state.longPressed = true;
                }
            }
        }
    }

    bool clicked(Id button)
    {
        uint8_t index = static_cast<uint8_t>(button);
        if (index >= static_cast<uint8_t>(Id::Count)) {
            return false;
        }
        bool result = s_states[index].clicked;
        s_states[index].clicked = false;
        return result;
    }

    bool pressed(Id button)
    {
        uint8_t index = static_cast<uint8_t>(button);
        if (index >= static_cast<uint8_t>(Id::Count)) {
            return false;
        }
        return s_states[index].stableState == LOW;
    }

    bool longPressed(Id button)
    {
        uint8_t index = static_cast<uint8_t>(button);
        if (index >= static_cast<uint8_t>(Id::Count)) {
            return false;
        }
        bool result = s_states[index].longPressed;
        if (result) {
            s_states[index].longPressed = false;
        }
        return result;
    }
}
