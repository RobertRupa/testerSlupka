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
    for (uint8_t address = 0x00; address <= 0x7f; ++address) {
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
    int wait_for_serial = 5000;
    Serial.begin(115200);
    if (wait_for_serial > 0) {
        Serial.println("Waiting for serial connection...");
        uint32_t start = millis();
        while (!Serial && (millis() - start < wait_for_serial)) {
            delay(100);
        }
    }
    Serial.println("Setup start");

    display_init();
    input_init();
    pcf8575_init();
    scanI2CDevices();
    // Temporary: loop and read states from any responding PCF8575 devices
    // Continue until something is sent via Serial
    Serial.println("Reading PCF8575 states from found devices (temporary)...");
    Serial.println("Send any character via Serial to exit this loop.");
    // while (!Serial.available()) {
    //     for (uint8_t address = 0x00; address <= 0x7f; ++address) {
    //         Wire.beginTransmission(address);
    //         if (Wire.endTransmission() == 0) {
    //             uint16_t state = 0;
    //             bool ok = pcf8575_read(address, state);
    //             Serial.print("Addr 0x");
    //             if (address < 16) Serial.print('0');
    //             Serial.print(address, HEX);
    //             Serial.print(" -> ");
    //             if (ok) {
    //                 Serial.print("PCF8575 state: 0x");
    //                 Serial.println(state, HEX);
    //             } else {
    //                 Serial.println("PCF8575 read failed");
    //             }
    //         }
    //     }
    //     delay(200);
    // }
    // Flush any pending serial data
    // while (Serial.available()) {
    //     Serial.read();
    // }
    Serial.println("Exiting PCF8575 read loop.");
    ui_init();

    Serial.println("Setup complete");
}

void loop()
{
    ui_update();
    ui_tick();
    delay(10); // stabilność + brak flicker
}