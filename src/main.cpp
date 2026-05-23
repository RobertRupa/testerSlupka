#include <Arduino.h>

#include "display.h"
#include "input.h"
#include "pcf8575.h"
#include "ui.h"

void setup()
{
    display_init();
    input_init();
    pcf8575_init();
    ui_init();
}

void loop()
{
    ui_update();
    ui_tick();
    delay(10); // stabilność + brak flicker
}