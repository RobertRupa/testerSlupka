#pragma once

#include <Arduino.h>

namespace PCF8575 {
    bool init();
    bool validate(uint8_t address);
    bool readState(uint8_t address, uint16_t &value);
    bool writeState(uint8_t address, uint16_t value);
}
