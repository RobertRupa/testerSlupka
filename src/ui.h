#pragma once

enum Screen {
    SCREEN_HOME,
    SCREEN_MENU,
    SCREEN_INFO
};

void ui_init();
void ui_update();

void drawStaticUI();
void updateValuesOnly();