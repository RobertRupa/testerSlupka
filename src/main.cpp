#include <Arduino.h>

#include "display.h"
#include "input.h"
#include "ui.h"

void setup()
{
    display_init();
    input_init();
    ui_init();
}

void loop()
{
    ui_update();
    delay(10); // stabilność + brak flicker
}