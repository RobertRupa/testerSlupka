#include <Arduino.h>
#include <Wire.h>

#include "display.h"
#include "input.h"
#include "pcf8575.h"
#include "ui.h"

static void scanI2CDevices()
{
    Serial.println("I2C scan start...");
    bool found = false;
    for (uint8_t address = 0x00; address <= 0xfe; ++address) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Serial.print("I2C device found at 0x");
            if (address < 16) {
                Serial.print('0');
            }
            Serial.println(address, HEX);
            found = true;
        }
    }
    if (!found) {
        Serial.println("No I2C devices found.");
    }
    Serial.println("I2C scan done.");
}

void setup()
{
    Serial.begin(115200);
    while (!Serial) {
        delay(10);
    }
    Serial.println("Setup start");

    display_init();
    input_init();
    pcf8575_init();
    scanI2CDevices();
    ui_init();

    Serial.println("Setup complete");
}

void loop()
{
    ui_update();
    ui_tick();
    delay(10); // stabilność + brak flicker
}