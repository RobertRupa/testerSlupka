#pragma once

enum Screen {
    SCREEN_HOME,
    SCREEN_INPUTS,
    SCREEN_OUTPUTS
};

void ui_init();
void ui_update();

void drawStaticUI();
void updateValuesOnly();