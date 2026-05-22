#include "ui.h"
#include "display.h"
#include "input.h"

extern Arduino_GFX *gfx;

Screen current = SCREEN_HOME;
int current_output = 0;

bool static_drawn = false;
int last_value = -1;
int fake_value = 0;

// --------- SCREENS ---------

void draw_screen_home()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER");
    gfx->setCursor(10,30);
    gfx->println("i2c status:");


}

void draw_screen_inputs()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER");
    gfx->setCursor(10,30);
    gfx->println("Inputs:");
}

void draw_screen_outputs()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER");
    gfx->setCursor(10,30);
    gfx->println("Output" + String(current_output));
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
        current_output++;
        if (current_output >= 16) current_output = 0;
        static_drawn = false;
    }

    if (button_clicked(BTN2)) {
        current_output--;
        if (current_output <= 0) current_output = 16;
        static_drawn = false;
    }

    if (button_clicked(BTN3)) {
        current = SCREEN_INPUTS;
        static_drawn = false;
    }

    if (button_clicked(BTN4)) {
        current = SCREEN_OUTPUTS;
        static_drawn = false;
    }

    // -------- STATIC DRAW (only on change) --------

    if (!static_drawn)
    {
        switch(current)
        {
            case SCREEN_HOME: draw_screen_home(); break;
            case SCREEN_INPUTS: draw_screen_inputs(); break;
            case SCREEN_OUTPUTS: draw_screen_outputs(); break;
        }

        static_drawn = true;
    }

    // -------- DYNAMIC UPDATE --------

    if (current == SCREEN_HOME)
    {
        update_home_dynamic();
    }
}