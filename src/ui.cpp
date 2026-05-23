#include "ui.h"
#include "display.h"
#include "input.h"
#include "pcf8575.h"

extern Arduino_GFX *gfx;

Screen current = SCREEN_HOME;
int current_output = 0;
int current_adr = 0;

bool static_drawn = false;
int last_i2cAdr_value = -1;
int last_i2c_status = -1;
int last_current_output_value = -1;
int fake_value = 0;
bool i2c_connected = false;
uint16_t pcf_outputs = 0xFFFF;
bool pcf_outputs_initialized = false;
// 16 input boolean states (demo). True -> green, False -> red
bool inputs_state[16] = { true, false, true, false, true, false, true, false,
                           true, false, true, false, true, false, true, false };
bool last_inputs_state[16] = { false };
const uint8_t i2cAdr[16] = { 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
                              0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7 };

// Color constants
const uint16_t COLOR_ON = 0x07E0;   // green
const uint16_t COLOR_OFF = 0xF800;  // red
const uint16_t COLOR_BORDER = 0xFFFF; // white
const uint16_t COLOR_TEXT = 0x0000; // black

// --------- SCREENS ---------

void draw_screen_home()
{
    gfx->fillScreen(0x0000);
    gfx->setTextColor(COLOR_BORDER);
    gfx->setTextSize(1);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER: i2c");
}

void draw_screen_inputs()
{
    gfx->fillScreen(0x0000);
    gfx->setTextColor(COLOR_BORDER);
    gfx->setTextSize(1);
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

        if (i == current_output) {
            gfx->drawRect(x + 2, y + 2, cellW - 4, cellH - 4, COLOR_BORDER);
        }
    }
    
    for (int i = 0; i < 16; i++) {
        last_inputs_state[i] = inputs_state[i];
    }
}

static void update_inputs_dynamic()
{
    const int cols = 4;
    const int cellW = 24;
    const int cellH = 24;
    const int spacingX = 4;
    const int spacingY = 4;
    const int startX = 10;
    const int startY = 20;

    for (int i = 0; i < 16; i++) {
        if (inputs_state[i] == last_inputs_state[i]) {
            continue;
        }

        int col = i % cols;
        int row = i / cols;
        int x = startX + col * (cellW + spacingX);
        int y = startY + row * (cellH + spacingY);

        uint16_t fillColor = inputs_state[i] ? COLOR_ON : COLOR_OFF;
        gfx->fillRect(x, y, cellW, cellH, fillColor);
        gfx->drawRect(x, y, cellW, cellH, COLOR_BORDER);

        gfx->setTextSize(1);
        int tx = x + (cellW / 2) - 4;
        int ty = y + (cellH / 2) - 4;
        gfx->setCursor(tx, ty);
        gfx->setTextColor(COLOR_TEXT);
        gfx->print(String(i + 1));

        if (i == current_output) {
            gfx->drawRect(x + 2, y + 2, cellW - 4, cellH - 4, COLOR_BORDER);
        }

        last_inputs_state[i] = inputs_state[i];
    }
}

void draw_screen_outputs()
{
    gfx->fillScreen(0x0000);
    gfx->setTextColor(COLOR_BORDER);
    gfx->setTextSize(1);
    gfx->setCursor(0,10);
    gfx->println("MIOKEY TESTER: Output");
    gfx->fillRect(0, 20, 130, 20, 0x0000);
    gfx->setCursor(0, 20);
    gfx->print("Testing output: ");
}

// --------- UPDATE DYNAMIC ---------

void update_home_dynamic()
{
    int status = i2c_connected ? 1 : 0;

    if (current_adr != last_i2cAdr_value || status != last_i2c_status)
    {
        gfx->fillRect(0, 20, 240, 40, 0x0000);
        gfx->setTextColor(COLOR_BORDER);
        gfx->setCursor(0, 20);
        gfx->print("i2c adr: ");
        gfx->println(String(i2cAdr[current_adr], HEX));

        gfx->setCursor(0, 35);
        if (i2c_connected) {
            gfx->println("I2C: OK");
        } else {
            gfx->println("I2C: ERROR");
        }

        last_i2cAdr_value = current_adr;
        last_i2c_status = status;
    }
}

void update_outputs_dynamic()
{
    if (current_output != last_current_output_value)
    {
        gfx->fillRect(85, 20, 12, 8, RGB565_BLACK);
        gfx->setCursor(85, 20);
        bool output_state = ((pcf_outputs >> current_output) & 1) != 0;
        if (output_state) {
            gfx->fillRect(85, 20, 12, 8, RGB565_LIGHTGREEN);
            gfx->setTextColor(RGB565_BLACK);
        } else {
            gfx->setTextColor(RGB565_WHITE);
        }
        gfx->println(String(current_output));

        last_current_output_value = current_output;
    }
}

static void refresh_i2c_connection()
{
    uint16_t pcf_state = 0;
    i2c_connected = pcf8575_read(i2cAdr[current_adr], pcf_state);
    if (i2c_connected) {
        for (int i = 0; i < 16; i++) {
            inputs_state[i] = (pcf_state >> i) & 0x01;
        }
        pcf_outputs = pcf_state;
        pcf_outputs_initialized = true;
    } else {
        pcf_outputs_initialized = false;
    }
}

void ui_tick()
{
    static uint32_t last_tick = 0;
    uint32_t now = millis();

    if (now - last_tick >= 1000)
    {
        last_tick = now;
        uint16_t pcf_state = 0;

        i2c_connected = pcf8575_read(i2cAdr[current_adr], pcf_state);
        if (i2c_connected) {
            for (int i = 0; i < 16; i++) {
                inputs_state[i] = (pcf_state >> i) & 0x01;
            }

            if (!pcf_outputs_initialized) {
                pcf_outputs = pcf_state;
                pcf_outputs_initialized = true;
            }
        } else {
            pcf_outputs_initialized = false;
        }

        if (current == SCREEN_OUTPUTS && i2c_connected) {
            if (!pcf_outputs_initialized) {
                pcf_outputs = pcf_state;
                pcf_outputs_initialized = true;
            }
        }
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
    Screen previous_screen = current;
    static bool btn3_was_pressed = false;
    static bool btn3_had_long_action = false;
    static uint32_t btn3_press_time = 0;
    const uint32_t BTN3_LONG_MS = 1000;

    // -------- INPUT (screen switching) --------

    if (button_clicked(BTN1)) {
        if (current == SCREEN_HOME) {
            current_adr++;
            if (current_adr >= 3) current_adr = 0;
            static_drawn = false;
            refresh_i2c_connection();
        }
        if (current == SCREEN_OUTPUTS) {
            current_output++;
            if (current_output >= 16) current_output = 0;
            static_drawn = false;
        }
        if (current == SCREEN_INPUTS) {
            current_output=0;
        }
    }

    if (button_clicked(BTN2)) {
        if (current == SCREEN_HOME) {
            current_adr--;
            if (current_adr < 0) current_adr = 2;
            static_drawn = false;
            refresh_i2c_connection();
        }
        if (current == SCREEN_OUTPUTS) {
            current_output--;
            if (current_output < 0) current_output = 15;
            static_drawn = false;
        }
        if (current == SCREEN_INPUTS) {
            current_output=0;
        }
    }

    bool btn3_pressed = button_pressed(BTN3);
    if (btn3_pressed) {
        if (!btn3_was_pressed) {
            btn3_was_pressed = true;
            btn3_press_time = millis();
            btn3_had_long_action = false;
        } else if (!btn3_had_long_action && (millis() - btn3_press_time) >= BTN3_LONG_MS) {
            current = SCREEN_HOME;
            btn3_had_long_action = true;
            static_drawn = false;
        }
    } else if (btn3_was_pressed) {
        uint32_t held = millis() - btn3_press_time;
        if (!btn3_had_long_action && held < BTN3_LONG_MS) {
            current = SCREEN_INPUTS;
            static_drawn = false;
        }
        btn3_was_pressed = false;
        btn3_had_long_action = false;
    }

    if (button_clicked(BTN4)) {
        current = SCREEN_OUTPUTS;
        static_drawn = false;
    }

    if (current != previous_screen) {
        static_drawn = false;
    }

    // -------- STATIC DRAW (only on change) --------

    if (!static_drawn)
    {
        if (current == SCREEN_INPUTS) {
            refresh_i2c_connection();
        }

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
    if (current == SCREEN_INPUTS)
    {
        update_inputs_dynamic();
    }
    if (current == SCREEN_OUTPUTS)
    {
        update_outputs_dynamic();
    }
}