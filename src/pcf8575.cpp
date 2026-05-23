#include "pcf8575.h"

bool pcf8575_init()
{
    Wire.setSDA(4);
    Wire.setSCL(5);
    Wire.begin();
    return true;
}

bool pcf8575_read(uint8_t address, uint16_t &value)
{
    Wire.requestFrom((int)address, 2);
    if (Wire.available() < 2) {
        return false;
    }

    uint8_t low = Wire.read();
    uint8_t high = Wire.read();
    value = (uint16_t)low | ((uint16_t)high << 8);
    return true;
}

bool pcf8575_write(uint8_t address, uint16_t value)
{
    Wire.beginTransmission(address);
    Wire.write((uint8_t)(value & 0xFF));
    Wire.write((uint8_t)((value >> 8) & 0xFF));
    return Wire.endTransmission() == 0;
}
