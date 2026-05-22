#pragma once
#include <Arduino.h>

enum Button {
    BTN1 = 10,
    BTN2 = 11,
    BTN3 = 12,
    BTN4 = 13
};

void input_init();
bool button_pressed(Button b);
bool button_clicked(Button b);