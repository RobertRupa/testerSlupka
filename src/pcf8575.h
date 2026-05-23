#pragma once

#include <Arduino.h>
#include <Wire.h>

bool pcf8575_init();
bool pcf8575_read(uint8_t address, uint16_t &value);
bool pcf8575_write(uint8_t address, uint16_t value);
