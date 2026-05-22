#include "ui.h"
#include "display.h"
#include "input.h"

extern Arduino_GFX *gfx;

Screen current = SCREEN_HOME;

bool static_drawn = false;
int last_value = -1;
int fake_value = 0;

// --------- SCREENS ---------

void draw_home()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(10,10);
    gfx->println("MIOKEY TESTER");
    gfx->setCursor(10,30);
    gfx->println("Inputs:");

    
}

void draw_menu()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(10,10);
    gfx->println("MENU");
}

void draw_info()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(10,10);
    gfx->println("INFO");
}

// --------- UPDATE DYNAMIC ---------

void update_home_dynamic()
{
    fake_value++;

    if (fake_value != last_value)
    {
        gfx->fillRect(10, 50, 120, 20, 0x0000);
        gfx->setCursor(10, 50);
        gfx->print("Val: ");
        gfx->println(fake_value);

        last_value = fake_value;
    }
}

// --------- INIT ---------

void ui_init()
{
    static_drawn = false;
    current = SCREEN_HOME;
}

// --------- MAIN LOOP ---------

void ui_update()
{
    // -------- INPUT (screen switching) --------

    if (button_clicked(BTN1)) {
        current = SCREEN_HOME;
        static_drawn = false;
    }

    if (button_clicked(BTN2)) {
        current = SCREEN_MENU;
        static_drawn = false;
    }

    if (button_clicked(BTN3)) {
        current = SCREEN_INFO;
        static_drawn = false;
    }

    if (button_clicked(BTN4)) {
        digitalWrite(21, !digitalRead(21)); // toggle backlight
    }

    // -------- STATIC DRAW (only on change) --------

    if (!static_drawn)
    {
        switch(current)
        {
            case SCREEN_HOME: draw_home(); break;
            case SCREEN_MENU: draw_menu(); break;
            case SCREEN_INFO: draw_info(); break;
        }

        static_drawn = true;
    }

    // -------- DYNAMIC UPDATE --------

    if (current == SCREEN_HOME)
    {
        update_home_dynamic();
    }
}