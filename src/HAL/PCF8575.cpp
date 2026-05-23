#include "HAL/PCF8575.h"
#include "System/Config.hpp"
#include "System/Logger.h"
#include <Wire.h>

namespace PCF8575 {

    bool init()
    {
        Wire.setSDA(Config::PCF8575_SDA_PIN);
        Wire.setSCL(Config::PCF8575_SCL_PIN);
        Wire.begin();
        return true;
    }

    bool validate(uint8_t address)
    {
        Wire.beginTransmission(address);
        bool success = Wire.endTransmission() == 0;
        if (!success) {
            Logger::i2c("Validation failed");
            Logger::infof("- address 0x%02X not responding", address);
        }
        return success;
    }

    bool readState(uint8_t address, uint16_t &value)
    {
        Wire.requestFrom(static_cast<int>(address), 2);
        if (Wire.available() < 2) {
            return false;
        }

        uint8_t low = Wire.read();
        uint8_t high = Wire.read();
        value = static_cast<uint16_t>(low) | (static_cast<uint16_t>(high) << 8);
        return true;
    }

    bool writeState(uint8_t address, uint16_t value)
    {
        Wire.beginTransmission(address);
        Wire.write(static_cast<uint8_t>(value & 0xFF));
        Wire.write(static_cast<uint8_t>((value >> 8) & 0xFF));
        return Wire.endTransmission() == 0;
    }
}
