#pragma once
#include <Arduino.h>

namespace Buttons {
    enum class Id : uint8_t {
        Btn1 = 0,
        Btn2 = 1,
        Btn3 = 2,
        Btn4 = 3,
        Count
    };

    void init();
    void tick();
    bool clicked(Id button);
    bool pressed(Id button);
    bool longPressed(Id button);
}
