#pragma once
#include <Arduino.h>
#include "System/AppState.h"

namespace ScreenManager {
    void initialize();
    void onBootComplete();
    void update();            // called frequently to redraw UI
    void poll();              // called frequently to handle events
    void refreshConnection(); // check I2C device
}
