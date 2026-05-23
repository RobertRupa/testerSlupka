#include "ui.h"
#include "display.h"
#include "input.h"

extern Arduino_GFX *gfx;

Screen current = SCREEN_HOME;
int current_output = 0;
int current_adr = 1;

bool static_drawn = false;
int last_i2cAdr_value, last_current_output_value = 0;
int fake_value = 0;
// 16 input boolean states (demo). True -> green, False -> red
bool inputs_state[16] = { true, false, true, false, true, false, true, false,
                           true, false, true, false, true, false, true, false };
const uint8_t i2cAdr[3] = { 0x20, 0x21, 0x22 };

// Color constants
const uint16_t COLOR_ON = 0x07E0;   // green
const uint16_t COLOR_OFF = 0xF800;  // red
const uint16_t COLOR_BORDER = 0xFFFF; // white
const uint16_t COLOR_TEXT = 0x0000; // black

// --------- SCREENS ---------

void draw_screen_home()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER: i2c");
}

void draw_screen_inputs()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER: Inputs");

    // Grid layout: 4 columns x 4 rows
    const int cols = 4;
    const int rows = 4;
    const int cellW = 24;
    const int cellH = 24;
    const int spacingX = 4;
    const int spacingY = 4;
    const int startX = 10;
    const int startY = 20;
    int baseY = startY;

    for (int i = 0; i < 16; i++) {
        int col = i % cols;
        int row = i / cols;
        int x = startX + col * (cellW + spacingX);
        int y = baseY + row * (cellH + spacingY);

        uint16_t fillColor = inputs_state[i] ? COLOR_ON : COLOR_OFF;
        gfx->fillRect(x, y, cellW, cellH, fillColor);
        gfx->drawRect(x, y, cellW, cellH, COLOR_BORDER);

        // Draw number centered-ish
        gfx->setTextSize(1);
        int tx = x + (cellW / 2) - 4;
        int ty = y + (cellH / 2) - 4;
        gfx->setCursor(tx, ty);
        gfx->setTextColor(COLOR_TEXT);
        gfx->print(String(i + 1));

        // Highlight selected output
        if (i == current_output) {
            gfx->drawRect(x + 2, y + 2, cellW - 4, cellH - 4, COLOR_BORDER);
        }
    }
    
}

void draw_screen_outputs()
{
    gfx->fillScreen(0x0000);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER: Outputs");
    gfx->setCursor(0,30);
    gfx->println("Testing output " + String(current_output));
    gfx->setCursor(0,50);
    gfx->println("Blinking colour every 1s with toggling output pin");
}

// --------- UPDATE DYNAMIC ---------

void update_home_dynamic()
{
    if (current_adr != last_i2cAdr_value)
    {
        gfx->fillRect(10, 50, 120, 20, 0x0000);
        gfx->setCursor(10, 50);
        gfx->print("i2c adr: ");
        gfx->print(i2cAdr[current_adr], HEX);
        gfx->setCursor(0, 80);
        gfx->println("HEX: " + String(i2cAdr[current_adr], HEX));

        last_i2cAdr_value = current_adr;
    }
}

void update_outputs_dynamic()
{
    if (current_output != last_current_output_value)
    {
        gfx->fillRect(10, 50, 120, 20, 0x0000);
        gfx->setCursor(10, 50);
        gfx->print("Testing output: ");
        gfx->println(String(current_output));

        last_current_output_value = current_output;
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
        if (current == SCREEN_HOME) {
            current_adr++;
            if (current_adr <= 0) current_adr = 2;
        }
        if (current == SCREEN_INPUTS) {
            current_output++;
            if (current_output >= 2) current_output = 0;
        }
        static_drawn = true;
    }

    if (button_clicked(BTN2)) {
        if (current == SCREEN_HOME) {
            current_adr--;
            if (current_adr <= 0) current_adr = 16;
        }
        if (current == SCREEN_INPUTS) {
            current_output--;
            if (current_output <= 0) current_output = 16;
        }
        static_drawn = false;
    }

    if (button_clicked(BTN3)) {
        current = SCREEN_INPUTS;
        static_drawn = false;
        static_drawn = true;
    }

    if (button_clicked(BTN4)) {
        current = SCREEN_OUTPUTS;
        static_drawn = false;
        static_drawn = true;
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
    if (current == SCREEN_OUTPUTS)
    {
        update_outputs_dynamic();
    }
}